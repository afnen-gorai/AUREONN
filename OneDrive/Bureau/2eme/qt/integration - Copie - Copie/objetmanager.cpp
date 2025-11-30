#include "objetmanager.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QRegularExpression>
#include <QMessageBox>
#include <QDate>
#include <QRandomGenerator>
#include <QSqlRecord>
#include <QDateTime>

ObjetManager::ObjetManager(QObject *parent) : QObject(parent)
{
    chargerObjetsDepuisBDD();
}

// ==================== MÉTHODES CRUD ====================

bool ObjetManager::ajouterObjet(const Objet &objet)
{
    // Validation des données
    QStringList erreurs;
    if (!validerObjet(objet, erreurs)) {
        qDebug() << "❌ Validation échouée:" << erreurs;
        return false;
    }

    // Vérifier les doublons
    if (objetExists(objet.type, objet.modele)) {
        qDebug() << "❌ Objet existe déjà avec ce type et modèle";
        return false;
    }

    // Ajouter à la liste locale
    Objet nouvelObjet = objet;
    objets.append(nouvelObjet);

    // Sauvegarder dans la base de données
    if (sauvegarderObjetDansBDD(nouvelObjet)) {
        qDebug() << "✅ Objet ajouté avec succès - ID:" << nouvelObjet.id;
        emit objetAjoute(nouvelObjet);
        return true;
    } else {
        // Retirer de la liste locale en cas d'échec
        objets.removeLast();
        qDebug() << "❌ Échec sauvegarde BDD";
        return false;
    }
}

bool ObjetManager::modifierObjet(int id, const Objet &nouvelObjet)
{
    // Validation des données
    QStringList erreurs;
    if (!validerObjet(nouvelObjet, erreurs)) {
        qDebug() << "❌ Validation échouée:" << erreurs;
        return false;
    }

    // Trouver l'objet
    int index = -1;
    for (int i = 0; i < objets.size(); ++i) {
        if (objets[i].id == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        qDebug() << "❌ Objet non trouvé ID:" << id;
        return false;
    }

    // Vérifier les doublons (exclure l'objet actuel)
    if (objetExistsExcludingId(id, nouvelObjet.type, nouvelObjet.modele)) {
        qDebug() << "❌ Doublon détecté avec un autre objet";
        return false;
    }

    // Sauvegarder l'ancien objet pour rollback
    Objet ancienObjet = objets[index];

    // Mettre à jour dans la liste locale
    objets[index] = nouvelObjet;
    objets[index].id = id; // Garder le même ID

    // Mettre à jour dans la base de données
    if (mettreAJourObjetDansBDD(id, nouvelObjet)) {
        qDebug() << "✅ Objet modifié avec succès - ID:" << id;
        emit objetModifie(nouvelObjet);
        return true;
    } else {
        // Rollback en cas d'échec
        objets[index] = ancienObjet;
        qDebug() << "❌ Échec modification BDD";
        return false;
    }
}

bool ObjetManager::supprimerObjet(int id)
{
    // Trouver l'objet
    int index = -1;
    Objet objetASupprimer;

    for (int i = 0; i < objets.size(); ++i) {
        if (objets[i].id == id) {
            index = i;
            objetASupprimer = objets[i];
            break;
        }
    }

    if (index == -1) {
        qDebug() << "❌ Objet non trouvé ID:" << id;
        return false;
    }

    // Supprimer de la base de données
    if (supprimerObjetDeBDD(id)) {
        // Supprimer de la liste locale
        objets.removeAt(index);
        qDebug() << "✅ Objet supprimé avec succès - ID:" << id;
        emit objetSupprime(objetASupprimer);
        return true;
    } else {
        qDebug() << "❌ Échec suppression BDD";
        return false;
    }
}

Objet ObjetManager::rechercherObjet(int id)
{
    for (const Objet &objet : objets) {
        if (objet.id == id) {
            return objet;
        }
    }
    return Objet(); // Retourne un objet vide si non trouvé
}

Objet ObjetManager::rechercherObjetParType(const QString &type)
{
    for (const Objet &objet : objets) {
        if (objet.type.compare(type, Qt::CaseInsensitive) == 0) {
            return objet;
        }
    }
    return Objet();
}

QList<Objet> ObjetManager::rechercherObjets(const QString &critere)
{
    QList<Objet> resultats;
    QString critereLower = critere.toLower();

    for (const Objet &objet : objets) {
        if (objet.type.toLower().contains(critereLower) ||
            objet.modele.toLower().contains(critereLower) ||
            objet.statut.toLower().contains(critereLower) ||
            QString::number(objet.id).contains(critere) ||
            QString::number(objet.id_client).contains(critere) ||
            getPremiereLettre(objet.type).toLower() == critere.toLower()) {
            resultats.append(objet);
        }
    }

    return resultats;
}

QList<Objet> ObjetManager::getTousLesObjets() const
{
    QList<Objet> result;

    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");  // ← CORRIGER ICI

    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ Connexion BDD non disponible dans getTousLesObjets";
        return result;
    }

    QSqlQuery query(db);
    if (!query.prepare("SELECT ID, TYPE, MODEL, ID_CLIENT, STATUT, DATE_AJOUT FROM OBJET ORDER BY ID")) {
        qDebug() << "❌ Erreur préparation requête objets:" << query.lastError().text();
        return result;
    }

    if (query.exec()) {
        while (query.next()) {
            if (!query.isValid()) continue;

            Objet obj;
            obj.id         = query.value(0).isValid() ? query.value(0).toInt() : 0;
            obj.type       = query.value(1).isValid() ? query.value(1).toString() : QString();
            obj.modele     = query.value(2).isValid() ? query.value(2).toString() : QString();
            obj.id_client  = query.value(3).isValid() ? query.value(3).toInt() : 0;
            obj.statut     = query.value(4).isValid() ? query.value(4).toString() : QString();
            obj.date_ajout = query.value(5).isValid() ? query.value(5).toDate() : QDate();

            if (!obj.type.isEmpty() || obj.id > 0) {
                result.append(obj);
            }
        }
        qDebug() << "✅" << result.size() << "objets chargés (sécurisé)";
    } else {
        qDebug() << "❌ Erreur exécution requête objets:" << query.lastError().text();
    }

    return result;
}
// ==================== VALIDATION ====================

bool ObjetManager::validerObjet(const Objet &objet, QStringList &erreurs)
{
    erreurs.clear();

    // Validation du type
    if (objet.type.isEmpty()) {
        erreurs << "Le type est obligatoire";
    } else if (objet.type.length() < 2) {
        erreurs << "Le type doit contenir au moins 2 caractères";
    } else if (!validerType(objet.type)) {
        erreurs << "Le type contient des caractères invalides";
    }

    // Validation du modèle
    if (objet.modele.isEmpty()) {
        erreurs << "Le modèle est obligatoire";
    } else if (objet.modele.length() < 2) {
        erreurs << "Le modèle doit contenir au moins 2 caractères";
    } else if (!validerModele(objet.modele)) {
        erreurs << "Le modèle contient des caractères invalides";
    }

    return erreurs.isEmpty();
}

bool ObjetManager::validerType(const QString &type)
{
    if (type.isEmpty()) return false;

    // Type doit contenir au moins une lettre
    QRegularExpression regexLettre(".*[A-Za-zÀ-ÿ].*");
    if (!regexLettre.match(type.trimmed()).hasMatch()) {
        return false;
    }

    // Type peut contenir lettres, espaces et tirets
    QRegularExpression regex("^[A-Za-zÀ-ÿ\\s\\-]{2,50}$");
    return regex.match(type.trimmed()).hasMatch();
}

bool ObjetManager::validerModele(const QString &modele)
{
    if (modele.isEmpty()) return false;

    // Modèle doit contenir au moins une lettre ou un chiffre
    QRegularExpression regexLettreChiffre(".*[A-Za-zÀ-ÿ0-9].*");
    if (!regexLettreChiffre.match(modele.trimmed()).hasMatch()) {
        return false;
    }

    // Modèle peut contenir lettres, chiffres, espaces, tirets, points et underscores
    QRegularExpression regex("^[A-Za-zÀ-ÿ0-9\\s\\-._]{2,50}$");
    return regex.match(modele.trimmed()).hasMatch();
}

// ==================== VÉRIFICATIONS ====================

bool ObjetManager::objetExists(const QString &type, const QString &modele)
{
    for (const Objet &objet : objets) {
        if (objet.type.compare(type, Qt::CaseInsensitive) == 0 &&
            objet.modele.compare(modele, Qt::CaseInsensitive) == 0) {
            return true;
        }
    }
    return false;
}

bool ObjetManager::objetExistsExcludingId(int id, const QString &type, const QString &modele)
{
    for (const Objet &objet : objets) {
        if (objet.id != id &&
            objet.type.compare(type, Qt::CaseInsensitive) == 0 &&
            objet.modele.compare(modele, Qt::CaseInsensitive) == 0) {
            return true;
        }
    }
    return false;
}

bool ObjetManager::objetIdExists(int id)
{
    for (const Objet &objet : objets) {
        if (objet.id == id) {
            return true;
        }
    }
    return false;
}

// ==================== STATISTIQUES ====================
QMap<QString, int> ObjetManager::calculerStatsParType() const
{
    QMap<QString, int> stats;

    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");  // ← AJOUTER

    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ BDD non disponible pour statistiques objets";
        return stats;
    }

    QSqlQuery query(db);  // ← Passer 'db'

    if (query.exec("SELECT TYPE, COUNT(*) FROM OBJET GROUP BY TYPE")) {
        while (query.next()) {
            QString type = query.value(0).toString().toLower();
            int count = query.value(1).toInt();
            stats[type] = count;
        }
        qDebug() << "✅ Stats par type calculées:" << stats;
    } else {
        qDebug() << "❌ Erreur calcul stats:" << query.lastError().text();
    }

    return stats;
}
int ObjetManager::getNombreObjets() const
{
    return objets.size();
}

int ObjetManager::getNombreObjetsParType(const QString &type) const
{
    int count = 0;
    for (const Objet &objet : objets) {
        if (objet.type.compare(type, Qt::CaseInsensitive) == 0) {
            count++;
        }
    }
    return count;
}

QList<QString> ObjetManager::getTypesUniques() const
{
    QList<QString> types;

    for (const Objet &objet : objets) {
        if (!types.contains(objet.type, Qt::CaseInsensitive)) {
            types.append(objet.type);
        }
    }

    return types;
}

// ==================== BASE DE DONNÉES ====================

void ObjetManager::chargerObjetsDepuisBDD()
{
    objets.clear();

    // CORRECTION: Utiliser la bonne connexion
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");

    if (!db.isValid()) {
        qDebug() << "❌ Connexion BDD invalide pour les objets";
        return;
    }

    if (!db.isOpen()) {
        qDebug() << "❌ Base de données non ouverte pour le chargement des objets";
        return;
    }

    QSqlQuery query(db);  // IMPORTANT: Passer 'db' au constructeur

    // Utiliser les bons noms de colonnes selon votre schéma
    QString sql = "SELECT ID, TYPE, MODEL, ID_CLIENT, STATUT, DATE_AJOUT FROM OBJET ORDER BY ID";

    if (query.exec(sql)) {
        int count = 0;
        while (query.next()) {
            Objet objet;
            objet.id         = query.value(0).toInt();
            objet.type       = query.value(1).toString();
            objet.modele     = query.value(2).toString();
            objet.id_client  = query.value(3).toInt();
            objet.statut     = query.value(4).toString();
            objet.date_ajout = query.value(5).toDate();

            objets.append(objet);
            count++;
        }
        qDebug() << "✅" << count << "objets chargés depuis la base";
    } else {
        qDebug() << "❌ Erreur chargement objets:" << query.lastError().text();
        qDebug() << "   Requête SQL:" << sql;
    }
}

bool ObjetManager::sauvegarderObjetDansBDD(const Objet &objet)
{
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");  // ← CORRIGER ICI

    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ BDD non ouverte pour sauvegarde objet";
        emit erreurBDD("BDD non ouverte");
        return false;
    }

    if (!db.transaction()) {
        qDebug() << "❌ Transaction impossible";
        emit erreurBDD("Transaction impossible");
        return false;
    }

    QSqlQuery query(db);
    query.prepare("INSERT INTO OBJET (TYPE, MODEL, ID_CLIENT, STATUT) VALUES (:type, :modele, :id_client, :statut)");
    query.bindValue(":type", objet.type);
    query.bindValue(":modele", objet.modele);
    query.bindValue(":id_client", objet.id_client);
    query.bindValue(":statut", objet.statut);

    if (!query.exec()) {
        qDebug() << "❌ ERREUR INSERTION OBJET:" << query.lastError().text();
        db.rollback();
        emit erreurBDD("Erreur d'insertion: " + query.lastError().text());
        return false;
    }

    // Récupération de l'ID généré par le trigger
    QSqlQuery idQuery(db);
    if (!idQuery.exec("SELECT seq_objet.CURRVAL FROM DUAL") || !idQuery.next()) {
        qDebug() << "⚠️ Impossible de récupérer CURRVAL de seq_objet:" << idQuery.lastError().text();
    }

    if (!db.commit()) {
        qDebug() << "❌ ERREUR COMMIT:" << db.lastError().text();
        db.rollback();
        emit erreurBDD("Erreur commit: " + db.lastError().text());
        return false;
    }

    qDebug() << "✅ Objet ajouté avec succès";
    return true;
}

bool ObjetManager::mettreAJourObjetDansBDD(int objetId, const Objet &objet)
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
    query.prepare("UPDATE OBJET SET TYPE = :type, MODEL = :modele, ID_CLIENT = :id_client, STATUT = :statut WHERE ID = :id");
    query.bindValue(":type", objet.type);
    query.bindValue(":modele", objet.modele);
    query.bindValue(":id_client", objet.id_client);
    query.bindValue(":statut", objet.statut);
    query.bindValue(":id", objetId);

    qDebug() << "📝 Exécution UPDATE objet ID:" << objetId;

    if (query.exec()) {
        if (db.commit()) {
            qDebug() << "✅ Objet modifié avec succès - ID:" << objetId;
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

bool ObjetManager::supprimerObjetDeBDD(int objetId)
{
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");  // ← CORRIGER ICI

    if (!db.isOpen()) {
        qDebug() << "❌ Base de données non ouverte pour la suppression";
        return false;
    }

    QSqlQuery query(db);
    query.prepare("DELETE FROM OBJET WHERE ID = :id");
    query.bindValue(":id", objetId);

    qDebug() << "🗑️ Exécution DELETE objet ID:" << objetId;

    if (query.exec()) {
        qDebug() << "✅ Objet supprimé de la base de données - ID:" << objetId;
        return true;
    } else {
        qDebug() << "❌ ERREUR DELETE:" << query.lastError().text();
        return false;
    }
}

// ==================== UTILITAIRES ====================

QString ObjetManager::getPremiereLettre(const QString &texte) const
{
    if (texte.isEmpty()) {
        return "";
    }
    return texte.left(1).toUpper();
}

void ObjetManager::rafraichirDonnees()
{
    chargerObjetsDepuisBDD();
    qDebug() << "🔄 Données objets rafraîchies -" << objets.size() << "objets";
}

QList<Objet> ObjetManager::trierParType(bool croissant)
{
    QList<Objet> objetsTries = objets;

    std::sort(objetsTries.begin(), objetsTries.end(),
              [croissant](const Objet &a, const Objet &b) {
                  if (croissant) {
                      return a.type.toLower() < b.type.toLower();
                  } else {
                      return a.type.toLower() > b.type.toLower();
                  }
              });

    return objetsTries;
}

QList<Objet> ObjetManager::trierParID(bool croissant)
{
    QList<Objet> objetsTries = objets;

    std::sort(objetsTries.begin(), objetsTries.end(),
              [croissant](const Objet &a, const Objet &b) {
                  if (croissant) {
                      return a.id < b.id;
                  } else {
                      return a.id > b.id;
                  }
              });

    return objetsTries;
}
QList<Objet> ObjetManager::trierParPremiereLettre(bool croissant)
{
    QList<Objet> objetsTries = objets;

    std::sort(objetsTries.begin(), objetsTries.end(),
              [this, croissant](const Objet &a, const Objet &b) {
                  QString lettreA = getPremiereLettre(a.type);
                  QString lettreB = getPremiereLettre(b.type);

                  if (lettreA == lettreB) {
                      return croissant ? (a.id < b.id) : (a.id > b.id);
                  }

                  if (croissant) {
                      return lettreA < lettreB;
                  } else {
                      return lettreA > lettreB;
                  }
              });

    return objetsTries;
}



// ==================== EXPORT ====================

QString ObjetManager::genererRapportHTML() const
{
    QString html;

    html += "<html><head><title>Rapport Objets</title>";
    html += "<style>";
    html += "body { font-family: Arial, sans-serif; margin: 20px; }";
    html += "h1 { color: #2c3e50; }";
    html += "table { width: 100%; border-collapse: collapse; margin: 20px 0; }";
    html += "th, td { border: 1px solid #ddd; padding: 12px; text-align: left; }";
    html += "th { background-color: #3498db; color: white; }";
    html += "tr:nth-child(even) { background-color: #f2f2f2; }";
    html += ".stats { background-color: #ecf0f1; padding: 15px; border-radius: 5px; }";
    html += "</style></head><body>";

    html += "<h1>📦 Rapport des Objets</h1>";
    html += QString("<p>Généré le: %1</p>").arg(QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"));

    // Statistiques
    QMap<QString, int> stats = calculerStatsParType();
    html += "<div class='stats'>";
    html += "<h3>📈 Statistiques</h3>";
    html += QString("<p><strong>Total objets:</strong> %1</p>").arg(objets.size());

    for (auto it = stats.begin(); it != stats.end(); ++it) {
        html += QString("<p><strong>%1:</strong> %2</p>").arg(it.key()).arg(it.value());
    }
    html += "</div>";

    // Tableau des objets
    html += "<h3>📋 Liste des Objets</h3>";
    html += "<table>";
    html += "<tr><th>ID</th><th>Type</th><th>Modèle</th><th>ID Client</th><th>Statut</th><th>Date Ajout</th></tr>";

    for (const Objet &objet : objets) {
        html += QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td><td>%6</td></tr>")
        .arg(objet.id)
            .arg(objet.type)
            .arg(objet.modele)
            .arg(objet.id_client)
            .arg(objet.statut)
            .arg(objet.date_ajout.toString("dd/MM/yyyy"));
    }

    html += "</table>";
    html += "</body></html>";

    return html;
}

QString ObjetManager::genererRapportTexte() const
{
    QString rapport;

    rapport += "📦 RAPPORT DES OBJETS\n";
    rapport += "======================\n\n";
    rapport += QString("Généré le: %1\n\n").arg(QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"));

    // Statistiques
    QMap<QString, int> stats = calculerStatsParType();
    rapport += "📈 STATISTIQUES\n";
    rapport += QString("Total objets: %1\n").arg(objets.size());

    for (auto it = stats.begin(); it != stats.end(); ++it) {
        rapport += QString("%1: %2\n").arg(it.key()).arg(it.value());
    }
    rapport += "\n";

    // Liste des objets
    rapport += "📋 LISTE DES OBJETS\n";
    rapport += "===================\n";

    for (const Objet &objet : objets) {
        rapport += QString("ID: %1 | Type: %2 | Modèle: %3 | Client: %4 | Statut: %5 | Date: %6\n")
                       .arg(objet.id)
                       .arg(objet.type)
                       .arg(objet.modele)
                       .arg(objet.id_client)
                       .arg(objet.statut)
                       .arg(objet.date_ajout.toString("dd/MM/yyyy"));
    }

    return rapport;
}

QString ObjetManager::genererHistoriqueObjet(int objetId)
{
    // Trouver l'objet
    Objet objet;
    bool trouve = false;
    for (const Objet &o : objets) {
        if (o.id == objetId) {
            objet = o;
            trouve = true;
            break;
        }
    }

    if (!trouve) {
        return "Objet non trouvé";
    }

    QString historique;
    historique += "================================================================================\n";
    historique += "                           HISTORIQUE COMPLET DE L'OBJET\n";
    historique += "================================================================================\n\n";

    historique += "INFORMATIONS DE L'OBJET\n";
    historique += "────────────────────────────────────────────────────────────────────────────────\n";
    historique += QString("ID Objet      : %1\n").arg(objet.id);
    historique += QString("Type          : %1\n").arg(objet.type);
    historique += QString("Modèle        : %1\n").arg(objet.modele);
    historique += QString("Statut        : %1\n").arg(objet.statut);
    historique += QString("ID Client     : %1\n").arg(objet.id_client);
    historique += QString("Date d'ajout  : %1\n\n").arg(objet.date_ajout.toString("dd/MM/yyyy"));

    historique += "================================================================================\n";
    historique += "                         FIN DU RAPPORT D'HISTORIQUE\n";
    historique += "================================================================================\n";

    return historique;
}

// ==================== QR CODE ====================

void ObjetManager::ajouterQRCode(const QRCodeData &qrData)
{
    // Vérifier si un QR Code existe déjà pour cet objet
    for (int i = 0; i < qrCodesGeneres.size(); ++i) {
        if (qrCodesGeneres[i].objetId == qrData.objetId) {
            qrCodesGeneres[i] = qrData; // Remplacer
            return;
        }
    }

    // Ajouter nouveau
    qrCodesGeneres.append(qrData);
}

QRCodeData ObjetManager::rechercherQRCode(int objetId) const
{
    for (const QRCodeData &qrData : qrCodesGeneres) {
        if (qrData.objetId == objetId) {
            return qrData;
        }
    }
    return QRCodeData();
}
