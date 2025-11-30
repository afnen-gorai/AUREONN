#include "pannemanager.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QRegularExpression>
#include <QSqlRecord>
#include <QRandomGenerator>
#include <QFile>
#include <QDataStream>
#include <algorithm>

PanneManager::PanneManager(QObject *parent)
    : QObject(parent), prochainIdAlerte(1)
{
    chargerPannesDepuisBDD();
    chargerAlertes();
}

// ==================== MÉTHODES CRUD ====================

bool PanneManager::ajouterPanne(const Panne &panne)
{
    QStringList erreurs;
    if (!validerPanne(panne, erreurs)) {
        qDebug() << "❌ Validation échouée:" << erreurs;
        return false;
    }

    if (panneExists(panne.description)) {
        qDebug() << "❌ Panne existe déjà avec cette description";
        return false;
    }

    Panne nouvellePanne = panne;
    pannes.append(nouvellePanne);

    if (sauvegarderPanneDansBDD(nouvellePanne)) {
        qDebug() << "✅ Panne ajoutée avec succès - ID:" << nouvellePanne.id;
        emit panneAjoutee(nouvellePanne);
        return true;
    } else {
        pannes.removeLast();
        qDebug() << "❌ Échec sauvegarde BDD";
        return false;
    }
}

bool PanneManager::modifierPanne(int id, const Panne &nouvellePanne)
{
    QStringList erreurs;
    if (!validerPanne(nouvellePanne, erreurs)) {
        qDebug() << "❌ Validation échouée:" << erreurs;
        return false;
    }

    int index = -1;
    for (int i = 0; i < pannes.size(); ++i) {
        if (pannes[i].id == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        qDebug() << "❌ Panne non trouvée ID:" << id;
        return false;
    }

    if (panneExistsExcludingId(id, nouvellePanne.description)) {
        qDebug() << "❌ Doublon détecté avec une autre panne";
        return false;
    }

    Panne anciennePanne = pannes[index];
    pannes[index] = nouvellePanne;
    pannes[index].id = id;

    if (mettreAJourPanneDansBDD(id, nouvellePanne)) {
        qDebug() << "✅ Panne modifiée avec succès - ID:" << id;
        emit panneModifiee(nouvellePanne);
        return true;
    } else {
        pannes[index] = anciennePanne;
        qDebug() << "❌ Échec modification BDD";
        return false;
    }
}

bool PanneManager::supprimerPanne(int id)
{
    int index = -1;
    Panne panneASupprimer;

    for (int i = 0; i < pannes.size(); ++i) {
        if (pannes[i].id == id) {
            index = i;
            panneASupprimer = pannes[i];
            break;
        }
    }

    if (index == -1) {
        qDebug() << "❌ Panne non trouvée ID:" << id;
        return false;
    }

    if (supprimerPanneDeBDD(id)) {
        pannes.removeAt(index);
        supprimerAlertesParPanne(id);
        qDebug() << "✅ Panne supprimée avec succès - ID:" << id;
        emit panneSupprimee(panneASupprimer);
        return true;
    } else {
        qDebug() << "❌ Échec suppression BDD";
        return false;
    }
}

Panne PanneManager::rechercherPanne(int panneId)  // ← SANS const
{
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");

    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ BDD non disponible pour recherche panne";
        return Panne();
    }

    QSqlQuery query(db);

    // NE PAS inclure DATE_FIN
    query.prepare("SELECT ID, DESCRIPTION, ID_OBJET, ID_EMPLOYEE, STATUT, DATE_PANNE FROM PANNES WHERE ID = :id");
    query.bindValue(":id", panneId);

    if (query.exec() && query.next()) {
        Panne p;
        p.id            = query.value(0).toInt();
        p.description   = query.value(1).toString();
        p.id_objet      = query.value(2).toInt();
        p.id_employee   = query.value(3).toInt();
        p.statut        = query.value(4).toString();

        // CORRECTION: Utiliser toDateTime()
        p.date_panne = query.value(5).toDateTime();

        if (p.statut == "En cours" && p.date_panne.isValid()) {
            p.date_estimation = p.date_panne.addDays(7);
        }

        qDebug() << "✅ Panne trouvée - ID:" << panneId;
        return p;
    }

    qDebug() << "❌ Panne non trouvée - ID:" << panneId;
    return Panne();
}

Panne PanneManager::rechercherPanneParDescription(const QString &description)
{
    for (const Panne &panne : pannes) {
        if (panne.description.compare(description, Qt::CaseInsensitive) == 0) {
            return panne;
        }
    }
    return Panne();
}

QList<Panne> PanneManager::rechercherPannes(const QString &critere)
{
    QList<Panne> resultats;
    QString critereLower = critere.toLower();

    for (const Panne &panne : pannes) {
        if (panne.description.toLower().contains(critereLower) ||
            panne.statut.toLower().contains(critereLower) ||
            QString::number(panne.id).contains(critere) ||
            QString::number(panne.id_objet).contains(critere) ||
            QString::number(panne.id_employee).contains(critere)) {
            resultats.append(panne);
        }
    }

    return resultats;
}

QList<Panne> PanneManager::getToutesLesPannes() const
{
    QList<Panne> result;

    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");

    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ Connexion BDD non disponible dans getToutesLesPannes";
        return result;
    }

    QSqlQuery query(db);

    // NE PAS inclure DATE_FIN
    if (!query.prepare("SELECT ID, DESCRIPTION, ID_OBJET, ID_EMPLOYEE, STATUT, DATE_PANNE FROM PANNES ORDER BY ID")) {
        qDebug() << "❌ Erreur préparation requête pannes:" << query.lastError().text();
        return result;
    }

    if (query.exec()) {
        while (query.next()) {
            if (!query.isValid()) continue;

            Panne p;
            p.id            = query.value(0).isValid() ? query.value(0).toInt() : 0;
            p.description   = query.value(1).isValid() ? query.value(1).toString() : QString();
            p.id_objet      = query.value(2).isValid() ? query.value(2).toInt() : 0;
            p.id_employee   = query.value(3).isValid() ? query.value(3).toInt() : 0;
            p.statut        = query.value(4).isValid() ? query.value(4).toString() : QString();

            // CORRECTION: Utiliser toDateTime()
            p.date_panne = query.value(5).isValid() ? query.value(5).toDateTime() : QDateTime();

            // Calcul estimation si en cours
            if (p.statut == "En cours" && p.date_panne.isValid()) {
                p.date_estimation = p.date_panne.addDays(7);
            }

            if (!p.description.isEmpty() || p.id > 0) {
                result.append(p);
            }
        }
        qDebug() << "✅" << result.size() << "pannes chargées (sécurisé)";
    } else {
        qDebug() << "❌ Erreur exécution requête pannes:" << query.lastError().text();
    }

    return result;
}

// ==================== VALIDATION ====================

bool PanneManager::validerPanne(const Panne &panne, QStringList &erreurs)
{
    erreurs.clear();

    if (panne.description.isEmpty()) {
        erreurs << "La description est obligatoire";
    } else if (panne.description.length() < 10) {
        erreurs << "La description doit contenir au moins 10 caractères";
    } else if (!validerDescription(panne.description)) {
        erreurs << "La description contient des caractères invalides";
    }

    if (panne.id_objet <= 0) {
        erreurs << "L'ID objet doit être positif";
    }

    if (panne.id_employee <= 0) {
        erreurs << "L'ID employé doit être positif";
    }

    return erreurs.isEmpty();
}

bool PanneManager::validerDescription(const QString &description)
{
    if (description.isEmpty()) return false;
    if (description.length() < 10) return false;
    if (description.length() > 500) return false;

    // Vérifier qu'il y a au moins une lettre
    QRegularExpression regex(".*[A-Za-zÀ-ÿ].*");
    return regex.match(description).hasMatch();
}

// ==================== VÉRIFICATIONS ====================

bool PanneManager::panneExists(const QString &description)
{
    for (const Panne &panne : pannes) {
        if (panne.description.compare(description, Qt::CaseInsensitive) == 0) {
            return true;
        }
    }
    return false;
}

bool PanneManager::panneIdExists(int id)
{
    for (const Panne &panne : pannes) {
        if (panne.id == id) {
            return true;
        }
    }
    return false;
}

bool PanneManager::panneExistsExcludingId(int id, const QString &description)
{
    for (const Panne &panne : pannes) {
        if (panne.id != id &&
            panne.description.compare(description, Qt::CaseInsensitive) == 0) {
            return true;
        }
    }
    return false;
}

// ==================== STATISTIQUES ====================


int PanneManager::getNombrePannes() const
{
    return pannes.size();
}

int PanneManager::getNombrePannesParStatut(const QString &statut) const
{
    int count = 0;
    for (const Panne &panne : pannes) {
        if (panne.statut.compare(statut, Qt::CaseInsensitive) == 0) {
            count++;
        }
    }
    return count;
}

QList<QString> PanneManager::getStatutsUniques() const
{
    QList<QString> statuts;
    statuts << "En attente" << "En cours" << "Terminé";
    return statuts;
}

double PanneManager::getTauxCompletion() const
{
    if (pannes.isEmpty()) return 0.0;

    int terminees = getNombrePannesParStatut("Terminé");
    return (terminees * 100.0) / pannes.size();
}

// ==================== GESTION DU STATUT ====================

bool PanneManager::changerStatutPanne(int panneId, const QString &nouveauStatut)
{
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");  // ← CORRIGER ICI

    if (!db.isOpen()) {
        qDebug() << "❌ Base de données non ouverte";
        return false;
    }

    QSqlQuery query(db);

    // Si le statut devient "Terminé", mettre à jour DATE_FIN
    if (nouveauStatut == "Terminé") {
        query.prepare("UPDATE PANNES SET STATUT = :statut, DATE_FIN = :date_fin WHERE ID = :id");
        query.bindValue(":statut", nouveauStatut);
        query.bindValue(":date_fin", QDate::currentDate());
        query.bindValue(":id", panneId);
    } else {
        query.prepare("UPDATE PANNES SET STATUT = :statut WHERE ID = :id");
        query.bindValue(":statut", nouveauStatut);
        query.bindValue(":id", panneId);
    }

    if (query.exec()) {
        qDebug() << "✅ Statut panne" << panneId << "changé en:" << nouveauStatut;

        // Recharger les pannes
        chargerPannesDepuisBDD();

        // Émettre le signal
        emit statutChange(panneId, nouveauStatut);

        return true;
    } else {
        qDebug() << "❌ Erreur changement statut:" << query.lastError().text();
        return false;
    }
}

bool PanneManager::demarrerChronoPourPanne(int panneId)
{
    qDebug() << "=== DÉMARRAGE CHRONO PANNE ===" << panneId;

    for (Panne &panne : pannes) {
        if (panne.id == panneId) {

            // Vérifier le statut
            if (panne.statut != "En cours") {
                qDebug() << "❌ Chrono impossible - Panne pas en cours";
                return false;
            }

            // Définir une estimation de 7 jours si elle n'existe pas
            if (!panne.date_estimation.isValid()) {
                if (panne.date_panne.isValid()) {
                    panne.date_estimation = panne.date_panne.addDays(7);
                } else {
                    panne.date_estimation = QDateTime::currentDateTime().addDays(7);
                }

                qDebug() << "⏱️ Chrono démarré pour panne" << panneId;
                qDebug() << "   Date début:" << panne.date_panne.toString("dd/MM/yyyy HH:mm");
                qDebug() << "   Date estimation:" << panne.date_estimation.toString("dd/MM/yyyy HH:mm");

                return true;
            } else {
                qDebug() << "⚠️ Chrono déjà actif pour cette panne";
                return true;
            }
        }
    }

    qDebug() << "❌ Panne non trouvée - ID:" << panneId;
    return false;
}

QString PanneManager::formaterTempsRestant(const QDateTime &estimation) const
{
    if (!estimation.isValid()) {
        return "Non estimé";
    }

    QDateTime maintenant = QDateTime::currentDateTime();

    if (estimation <= maintenant) {
        return "Terminé";
    }

    qint64 secondesRestantes = maintenant.secsTo(estimation);

    if (secondesRestantes < 60) {
        return QString("%1 sec").arg(secondesRestantes);
    } else {
        qint64 minutes = secondesRestantes / 60;
        qint64 secondes = secondesRestantes % 60;
        return QString("%1 min %2 sec").arg(minutes).arg(secondes);
    }
}

void PanneManager::mettreAJourChronometres()
{
    QDateTime maintenant = QDateTime::currentDateTime();

    for (Panne &panne : pannes) {
        // Vérifier uniquement: statut "En cours" + estimation valide
        if (panne.statut == "En cours" && panne.date_estimation.isValid()) {

            // Vérifier si le délai est dépassé
            if (maintenant >= panne.date_estimation) {

                qDebug() << "⏰ CHRONO TERMINÉ - Panne" << panne.id;

                // Créer le message d'alerte
                QString message = QString("⏰ Délai dépassé pour la panne #%1\n"
                                          "Description: %2\n"
                                          "Estimation: %3")
                                      .arg(panne.id)
                                      .arg(panne.description)
                                      .arg(panne.date_estimation.toString("dd/MM/yyyy HH:mm"));

                // Créer et ajouter l'alerte
                Alerte alerte(message, "Chrono Terminé", panne.id);
                alertes.append(alerte);

                // Émettre les signaux
                emit chronoTermine(panne.id);
                emit alerteAjoutee(alerte);

                qDebug() << "   📢 Alerte émise";

                // Réinitialiser l'estimation pour éviter les alertes répétées
                panne.date_estimation = QDateTime();
            }
        }
    }
}

QDateTime PanneManager::genererTempsEstimation() const
{
    int secondes = 10; // 10 secondes pour les tests
    return QDateTime::currentDateTime().addSecs(secondes);
}

// ==================== GESTION DES ALERTES ====================

void PanneManager::ajouterAlerte(const Alerte &alerte)
{
    alertes.append(alerte);
    emit alerteAjoutee(alerte);
    sauvegarderAlertes();
}

void PanneManager::supprimerAlertesParPanne(int idPanne)
{
    for (int i = alertes.size() - 1; i >= 0; i--) {
        if (alertes[i].id_panne == idPanne) {
            alertes.removeAt(i);
        }
    }
    sauvegarderAlertes();
}

void PanneManager::chargerAlertes()
{
    qDebug() << "=== CHARGEMENT ALERTES ===";

    alertes.clear();

    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");

    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ BDD non disponible pour chargement alertes";
        return;
    }

    QSqlQuery query(db);

    // Vérifier si la table ALERTES existe
    QString sql = "SELECT ID, MESSAGE, TYPE, DATE_ALERTE, LUE, ID_PANNE FROM ALERTES ORDER BY DATE_ALERTE DESC";

    if (query.exec(sql)) {
        int count = 0;
        while (query.next()) {
            int id = query.value(0).toInt();
            QString message = query.value(1).toString();
            QString type = query.value(2).toString();
            QDateTime date = query.value(3).toDateTime();
            bool lue = query.value(4).toBool();
            int id_panne = query.value(5).toInt();

            // Utiliser le constructeur complet
            Alerte alerte(id, message, type, date, lue, id_panne);
            alertes.append(alerte);
            count++;
        }
        qDebug() << "✅" << count << "alertes chargées";
    } else {
        qDebug() << "⚠️ Table ALERTES non trouvée ou vide:" << query.lastError().text();
        // Ce n'est pas grave si la table n'existe pas encore
    }
}

void PanneManager::sauvegarderAlertes()
{
    qDebug() << "=== SAUVEGARDE ALERTES ===";

    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");

    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ BDD non disponible pour sauvegarde alertes";
        return;
    }

    // ⚠️ Oracle ne supporte pas IF NOT EXISTS → utiliser une séquence + trigger
    // Exemple (à créer une fois dans ton schéma Oracle) :
    // CREATE SEQUENCE seq_alertes START WITH 1 INCREMENT BY 1;
    // CREATE OR REPLACE TRIGGER trg_alertes_id
    // BEFORE INSERT ON ALERTES
    // FOR EACH ROW
    // BEGIN
    //   SELECT seq_alertes.NEXTVAL INTO :NEW.ID FROM dual;
    // END;
    // /

    // Sauvegarder chaque alerte
    for (const Alerte &alerte : alertes) {
        QSqlQuery query(db);
        query.prepare("INSERT INTO ALERTES (MESSAGE, TYPE, DATE_ALERTE, LUE, ID_PANNE) "
                      "VALUES (:message, :type, :date, :lue, :id_panne)");

        query.bindValue(":message", alerte.message);
        query.bindValue(":type", alerte.type);
        query.bindValue(":date", alerte.date);   // QVariant(QDateTime) → Oracle DATE
        query.bindValue(":lue", alerte.lue ? 1 : 0);
        query.bindValue(":id_panne", alerte.id_panne);

        if (!query.exec()) {
            qDebug() << "❌ Erreur sauvegarde alerte:" << query.lastError().text();
            qDebug() << "   Requête:" << query.executedQuery();
        } else {
            qDebug() << "✅ Alerte sauvegardée:" << alerte.message;
        }
    }

    qDebug() << "=== FIN SAUVEGARDE ALERTES ===";
}

void PanneManager::genererNotificationPourPanne(const Panne &panne)
{
    qDebug() << "=== GÉNÉRATION NOTIFICATION PANNE ===" << panne.id;

    QString message;
    QString type;

    if (panne.statut == "En cours") {
        message = QString("🔧 Panne #%1 en cours de réparation\n%2")
                      .arg(panne.id)
                      .arg(panne.description);
        type = "En cours";
    }
    else if (panne.statut == "Terminé") {
        message = QString("✅ Panne #%1 terminée\n%2")
                      .arg(panne.id)
                      .arg(panne.description);
        type = "Terminé";
    }
    else {
        message = QString("⏳ Panne #%1 en attente\n%2")
                      .arg(panne.id)
                      .arg(panne.description);
        type = "En attente";
    }

    // Utiliser le constructeur simple (3 paramètres)
    Alerte alerte(message, type, panne.id);
    alertes.append(alerte);

    emit alerteAjoutee(alerte);

    qDebug() << "✅ Notification générée pour panne" << panne.id;
}

// ==================== TRI ====================

QList<Panne> PanneManager::trierParId(bool croissant)
{
    QList<Panne> pannesTriees = pannes;

    std::sort(pannesTriees.begin(), pannesTriees.end(),
              [croissant](const Panne &a, const Panne &b) {
                  return croissant ? (a.id < b.id) : (a.id > b.id);
              });

    return pannesTriees;
}

QList<Panne> PanneManager::trierParDescription(bool croissant)
{
    QList<Panne> pannesTriees = pannes;

    std::sort(pannesTriees.begin(), pannesTriees.end(),
              [croissant](const Panne &a, const Panne &b) {
                  if (croissant) {
                      return a.description.toLower() < b.description.toLower();
                  } else {
                      return a.description.toLower() > b.description.toLower();
                  }
              });

    return pannesTriees;
}

QList<Panne> PanneManager::trierParStatut(bool croissant)
{
    QList<Panne> pannesTriees = pannes;

    std::sort(pannesTriees.begin(), pannesTriees.end(),
              [croissant](const Panne &a, const Panne &b) {
                  if (croissant) {
                      return a.statut < b.statut;
                  } else {
                      return a.statut > b.statut;
                  }
              });

    return pannesTriees;
}

// ==================== EXPORT ====================

QString PanneManager::genererRapportHTML() const
{
    QString html;

    html += "<html><head><title>Rapport Pannes</title>";
    html += "<style>";
    html += "body { font-family: Arial, sans-serif; margin: 20px; }";
    html += "h1 { color: #2c3e50; }";
    html += "table { width: 100%; border-collapse: collapse; margin: 20px 0; }";
    html += "th, td { border: 1px solid #ddd; padding: 12px; text-align: left; }";
    html += "th { background-color: #3498db; color: white; }";
    html += "tr:nth-child(even) { background-color: #f2f2f2; }";
    html += ".stats { background-color: #ecf0f1; padding: 15px; border-radius: 5px; }";
    html += "</style></head><body>";

    html += "<h1>📊 Rapport des Pannes</h1>";
    html += QString("<p>Généré le: %1</p>").arg(QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"));

    // Statistiques
    QMap<QString, int> stats = calculerStatsParStatut();
    html += "<div class='stats'>";
    html += "<h3>📈 Statistiques</h3>";
    html += QString("<p><strong>Total pannes:</strong> %1</p>").arg(pannes.size());
    html += QString("<p><strong>En attente:</strong> %1</p>").arg(stats["En attente"]);
    html += QString("<p><strong>En cours:</strong> %1</p>").arg(stats["En cours"]);
    html += QString("<p><strong>Terminées:</strong> %1</p>").arg(stats["Terminé"]);
    html += QString("<p><strong>Taux de complétion:</strong> %1%</p>").arg(getTauxCompletion(), 0, 'f', 1);
    html += "</div>";

    // Tableau des pannes
    html += "<h3>📋 Liste des Pannes</h3>";
    html += "<table>";
    html += "<tr><th>ID</th><th>Description</th><th>Statut</th><th>ID Objet</th><th>ID Employé</th></tr>";

    for (const Panne &panne : pannes) {
        html += QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td></tr>")
        .arg(panne.id)
            .arg(panne.description)
            .arg(panne.statut)
            .arg(panne.id_objet)
            .arg(panne.id_employee);
    }

    html += "</table>";
    html += "</body></html>";

    return html;
}

QString PanneManager::genererRapportTexte() const
{
    QString rapport;

    rapport += "📊 RAPPORT DES PANNES\n";
    rapport += "=====================\n\n";
    rapport += QString("Généré le: %1\n\n").arg(QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"));

    // Statistiques
    QMap<QString, int> stats = calculerStatsParStatut();
    rapport += "📈 STATISTIQUES\n";
    rapport += QString("Total pannes: %1\n").arg(pannes.size());
    rapport += QString("En attente: %1\n").arg(stats["En attente"]);
    rapport += QString("En cours: %1\n").arg(stats["En cours"]);
    rapport += QString("Terminées: %1\n").arg(stats["Terminé"]);
    rapport += QString("Taux de complétion: %1%\n\n").arg(getTauxCompletion(), 0, 'f', 1);

    // Liste des pannes
    rapport += "📋 LISTE DES PANNES\n";
    rapport += "===================\n";

    for (const Panne &panne : pannes) {
        rapport += QString("ID: %1 | Desc: %2 | Statut: %3 | Objet: %4 | Employé: %5\n")
                       .arg(panne.id)
                       .arg(panne.description.left(40))
                       .arg(panne.statut)
                       .arg(panne.id_objet)
                       .arg(panne.id_employee);
    }

    return rapport;
}

// ==================== RAFRAÎCHISSEMENT ====================

void PanneManager::rafraichirDonnees()
{
    chargerPannesDepuisBDD();
    qDebug() << "🔄 Données pannes rafraîchies -" << pannes.size() << "pannes";
}

// ==================== BASE DE DONNÉES ====================

void PanneManager::chargerPannesDepuisBDD()
{
    pannes.clear();

    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");

    if (!db.isValid()) {
        qDebug() << "❌ Connexion BDD invalide pour le chargement des pannes";
        return;
    }

    // Réouverture si nécessaire
    bool needToReopen = !db.isOpen();
    if (needToReopen) {
        if (!db.open()) {
            qDebug() << "❌ Impossible de rouvrir la connexion pour le chargement des pannes";
            return;
        }
    }

    QSqlQuery query(db);
    QString sql = "SELECT ID, DESCRIPTION, ID_OBJET, ID_EMPLOYEE, STATUT, DATE_PANNE FROM PANNES ORDER BY ID";

    if (query.exec(sql)) {
        int count = 0;
        while (query.next()) {
            Panne panne;
            panne.id            = query.value(0).toInt();
            panne.description   = query.value(1).toString();
            panne.id_objet      = query.value(2).toInt();
            panne.id_employee   = query.value(3).toInt();
            panne.statut        = query.value(4).toString();
            panne.date_panne    = query.value(5).toDateTime();

            // Calcul de la date d'estimation si en cours
            if (panne.statut == "En cours" && panne.date_panne.isValid()) {
                panne.date_estimation = panne.date_panne.addDays(7);
            }

            pannes.append(panne);
            count++;
        }
        qDebug() << "✅" << count << "pannes chargées depuis la base";
    } else {
        qDebug() << "❌ Erreur chargement pannes:" << query.lastError().text();
    }

    // Ne pas fermer explicitement - la connexion reste dans le pool
}

QMap<QString, int> PanneManager::calculerStatsParStatut()const
{
    QMap<QString, int> stats;

    qDebug() << "🔍 Calcul des statistiques par statut...";

    // Vérifier la connexion à la base de données
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ Base de données non disponible pour calculerStatsParStatut";

        // Fallback : calculer depuis la liste en mémoire
        for (const Panne &panne : pannes) {
            stats[panne.statut]++;
        }

        qDebug() << "📊 Statistiques de secours calculées:" << stats;
        return stats;
    }

    // Requête SQL pour compter les pannes par statut
    QSqlQuery query(db);
    QString requete = "SELECT STATUT, COUNT(*) as nombre FROM PANNES GROUP BY STATUT";

    if (query.exec(requete)) {
        while (query.next()) {
            QString statut = query.value(0).toString().trimmed();
            int count = query.value(1).toInt();

            // Normaliser les statuts
            if (statut.isEmpty()) {
                statut = "Non spécifié";
            }

            stats[statut] = count;
            qDebug() << "📊 Statut:" << statut << "->" << count << "pannes";
        }

        qDebug() << "✅ Statistiques calculées avec succès:" << stats;

    } else {
        qDebug() << "❌ Erreur lors du calcul des statistiques:" << query.lastError().text();

        // Fallback : calculer depuis la liste en mémoire
        qDebug() << "🔄 Utilisation des données en mémoire...";
        for (const Panne &panne : pannes) {
            QString statut = panne.statut;
            if (statut.isEmpty()) {
                statut = "Non spécifié";
            }
            stats[statut]++;
        }

        qDebug() << "📊 Statistiques de secours:" << stats;
    }

    // S'assurer que tous les statuts possibles sont présents
    QStringList statutsParDefaut = {"En attente", "En cours", "Terminé", "Non spécifié"};
    for (const QString &statut : statutsParDefaut) {
        if (!stats.contains(statut)) {
            stats[statut] = 0;
        }
    }

    return stats;
}



bool PanneManager::sauvegarderPanneDansBDD(const Panne &panne)
{
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");  // ← CORRIGER ICI

    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ BDD non ouverte pour sauvegarde panne";
        return false;
    }

    if (!db.transaction()) {
        qDebug() << "❌ Transaction impossible";
        return false;
    }

    QSqlQuery query(db);
    query.prepare("INSERT INTO PANNES (DESCRIPTION, ID_OBJET, ID_EMPLOYEE, STATUT, DATE_PANNE) "
                  "VALUES (:description, :id_objet, :id_employee, :statut, :date_panne)");

    query.bindValue(":description", panne.description);
    query.bindValue(":id_objet", panne.id_objet);
    query.bindValue(":id_employee", panne.id_employee);
    query.bindValue(":statut", panne.statut);
    query.bindValue(":date_panne", QDate::currentDate());

    if (!query.exec()) {
        qDebug() << "❌ ERREUR INSERTION PANNE:" << query.lastError().text();
        db.rollback();
        return false;
    }

    // Récupération de l'ID généré par le trigger
    QSqlQuery idQuery(db);
    if (!idQuery.exec("SELECT seq_pannes.CURRVAL FROM DUAL") || !idQuery.next()) {
        qDebug() << "⚠️ Impossible de récupérer CURRVAL de seq_pannes:" << idQuery.lastError().text();
    }

    if (!db.commit()) {
        qDebug() << "❌ ERREUR COMMIT:" << db.lastError().text();
        db.rollback();
        return false;
    }

    qDebug() << "✅ Panne ajoutée avec succès";
    return true;
}

bool PanneManager::mettreAJourPanneDansBDD(int panneId, const Panne &panne)
{
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");  // ← CORRIGER ICI

    if (!db.isOpen()) {
        qDebug() << "❌ Base de données non ouverte pour la modification";
        return false;
    }

    if (!db.transaction()) {
        qDebug() << "❌ Impossible de démarrer la transaction";
        return false;
    }

    QSqlQuery query(db);
    query.prepare("UPDATE PANNES SET DESCRIPTION = :description, ID_OBJET = :id_objet, "
                  "ID_EMPLOYEE = :id_employee, STATUT = :statut, DATE_FIN = :date_fin WHERE ID = :id");

    query.bindValue(":description", panne.description);
    query.bindValue(":id_objet", panne.id_objet);
    query.bindValue(":id_employee", panne.id_employee);
    query.bindValue(":statut", panne.statut);

    // Mettre à jour DATE_FIN si le statut est "Terminé"
    if (panne.statut == "Terminé") {
        query.bindValue(":date_fin", QDate::currentDate());
    } else {
        query.bindValue(":date_fin", QVariant(QVariant::Date));
    }

    query.bindValue(":id", panneId);

    qDebug() << "📝 Exécution UPDATE panne ID:" << panneId;

    if (query.exec()) {
        if (db.commit()) {
            qDebug() << "✅ Panne modifiée avec succès - ID:" << panneId;
            return true;
        } else {
            qDebug() << "❌ ERREUR COMMIT:" << db.lastError().text();
            db.rollback();
            return false;
        }
    } else {
        qDebug() << "❌ ERREUR UPDATE:" << query.lastError().text();
        db.rollback();
        return false;
    }
}

bool PanneManager::supprimerPanneDeBDD(int panneId)
{
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");  // ← CORRIGER ICI

    if (!db.isOpen()) {
        qDebug() << "❌ Base de données non ouverte pour la suppression";
        return false;
    }

    QSqlQuery query(db);
    query.prepare("DELETE FROM PANNES WHERE ID = :id");
    query.bindValue(":id", panneId);

    qDebug() << "🗑️ Exécution DELETE panne ID:" << panneId;

    if (query.exec()) {
        qDebug() << "✅ Panne supprimée de la base de données - ID:" << panneId;
        return true;
    } else {
        qDebug() << "❌ ERREUR DELETE:" << query.lastError().text();
        return false;
    }
}

