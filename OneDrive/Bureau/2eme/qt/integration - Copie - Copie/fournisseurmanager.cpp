#include "fournisseurmanager.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QDebug>
#include <QRegularExpression>
#include <QDateTime>
#include <algorithm>
#include <QFile>
#include <cmath>

#include <QColor>  // Ajoutez cette ligne
#include <QTextStream>
// ==================== CONSTRUCTEUR ====================

FournisseurManager::FournisseurManager(QObject *parent) : QObject(parent)
{
    chargerFournisseursDepuisBDD();
    chargerCommandesDepuisBDD();
}

// ==================== MÉTHODES CRUD FOURNISSEURS ====================
bool FournisseurManager::ajouterFournisseur(const Fournisseur &fournisseur)
{
    // Utiliser la connexion principale par son nom
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");

    if (!db.isOpen()) {
        qDebug() << "❌ Base de données non ouverte pour l'ajout fournisseur";
        return false;
    }

    QSqlQuery query(db);
    // CORRECTION : Utiliser FOURNISSEURS au lieu de FOURNISSEUR
    // Le trigger gère l'auto-incrémentation de l'ID
    query.prepare("INSERT INTO FOURNISSEURS (NOM, TELEPHONE) "
                  "VALUES (:nom, :telephone)");
    query.bindValue(":nom", fournisseur.nom);
    query.bindValue(":telephone", fournisseur.telephone);

    if (query.exec()) {
        qDebug() << "✅ Fournisseur ajouté avec succès en base de données";
        emit fournisseurAjoute(fournisseur);
        return true;
    } else {
        qDebug() << "❌ Échec sauvegarde BDD:" << query.lastError().text();
        return false;
    }
}

QList<Fournisseur> FournisseurManager::getTousLesFournisseurs() const
{
    QList<Fournisseur> result;

    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");

    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ Connexion BDD non disponible dans getTousLesFournisseurs";
        return result;
    }

    QSqlQuery query(db);

    // CORRECTION: Utiliser FOURNISSEURS (avec S)
    if (!query.prepare("SELECT ID_FOURNISSEUR, NOM, TELEPHONE FROM FOURNISSEURS ORDER BY ID_FOURNISSEUR")) {
        qDebug() << "❌ Erreur préparation requête fournisseurs:" << query.lastError().text();
        return result;
    }

    if (query.exec()) {
        while (query.next()) {
            if (!query.isValid()) continue;

            Fournisseur f;
            f.id_fournisseur = query.value(0).isValid() ? query.value(0).toInt() : 0;
            f.nom           = query.value(1).isValid() ? query.value(1).toString() : QString();
            f.telephone     = query.value(2).isValid() ? query.value(2).toString() : QString();

            if (!f.nom.isEmpty() || f.id_fournisseur > 0) {
                result.append(f);
            }
        }
        qDebug() << "✅" << result.size() << "fournisseurs chargés (sécurisé)";
    } else {
        qDebug() << "❌ Erreur exécution requête fournisseurs:" << query.lastError().text();
    }

    return result;
}



bool FournisseurManager::exporterPDF(const QString &fileName)
{
    qDebug() << "=== EXPORT PDF SIMPLIFIÉ ===" << fileName;

    try {
        // Version simplifiée : exporter en texte pour l'instant
        QFile file(fileName);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            qDebug() << "❌ Impossible d'ouvrir le fichier:" << fileName;
            return false;
        }

        QTextStream out(&file);

        // Générer le rapport texte
        QString rapport = genererRapportTexte();
        out << rapport;

        file.close();

        bool success = QFile::exists(fileName);
        qDebug() << "✅ Fichier généré:" << fileName << "- Succès:" << success;

        if (success) {
            qDebug() << "📄 Contenu exporté (version texte)";
        }

        return success;

    } catch (const std::exception &e) {
        qDebug() << "❌ Erreur export:" << e.what();
        return false;
    }
}

bool FournisseurManager::modifierFournisseur(int id, const Fournisseur &nouveauFournisseur)
{
    qDebug() << "=== MODIFICATION FOURNISSEUR ID" << id << "===";

    // Validation
    QStringList erreurs;
    if (!validerFournisseur(nouveauFournisseur, erreurs)) {
        qDebug() << "❌ Validation échouée:" << erreurs;
        return false;
    }

    // Trouver le fournisseur
    int index = -1;
    for (int i = 0; i < fournisseurs.size(); ++i) {
        if (fournisseurs[i].id_fournisseur == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        qDebug() << "❌ Fournisseur non trouvé";
        return false;
    }

    // Vérifier les doublons (exclure le fournisseur actuel)
    for (const Fournisseur &f : fournisseurs) {
        if (f.id_fournisseur != id &&
            (f.nom == nouveauFournisseur.nom || f.telephone == nouveauFournisseur.telephone)) {
            qDebug() << "❌ Doublon détecté";
            return false;
        }
    }

    // Sauvegarder l'ancien pour rollback
    Fournisseur ancienFournisseur = fournisseurs[index];

    // Mettre à jour localement
    fournisseurs[index] = nouveauFournisseur;
    fournisseurs[index].id_fournisseur = id;

    // Mettre à jour en BDD
    if (mettreAJourFournisseurDansBDD(id, nouveauFournisseur)) {
        qDebug() << "✅ Fournisseur modifié - ID:" << id;
        emit fournisseurModifie(nouveauFournisseur);
        return true;
    } else {
        fournisseurs[index] = ancienFournisseur;
        qDebug() << "❌ Échec modification BDD";
        return false;
    }
}

bool FournisseurManager::supprimerFournisseur(int id)
{
    qDebug() << "=== SUPPRESSION FOURNISSEUR ID" << id << "===";

    // Trouver le fournisseur
    int index = -1;
    Fournisseur fournisseurASupprimer;

    for (int i = 0; i < fournisseurs.size(); ++i) {
        if (fournisseurs[i].id_fournisseur == id) {
            index = i;
            fournisseurASupprimer = fournisseurs[i];
            break;
        }
    }

    if (index == -1) {
        qDebug() << "❌ Fournisseur non trouvé";
        return false;
    }

    // Supprimer de la BDD
    if (supprimerFournisseurDeBDD(id)) {
        fournisseurs.removeAt(index);
        qDebug() << "✅ Fournisseur supprimé - ID:" << id;
        emit fournisseurSupprime(fournisseurASupprimer);
        return true;
    } else {
        qDebug() << "❌ Échec suppression BDD";
        return false;
    }
}

Fournisseur FournisseurManager::rechercherFournisseur(int fournisseurId){
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");  // ← CORRIGER ICI

    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ BDD non disponible pour recherche fournisseur";
        return Fournisseur();
    }

    QSqlQuery query(db);
    query.prepare("SELECT ID_FOURNISSEUR, NOM, TELEPHONE FROM FOURNISSEURS WHERE ID_FOURNISSEUR = :id");
    query.bindValue(":id", fournisseurId);

    if (query.exec() && query.next()) {
        Fournisseur f;
        f.id_fournisseur = query.value(0).toInt();
        f.nom           = query.value(1).toString();
        f.telephone     = query.value(2).toString();

        qDebug() << "✅ Fournisseur trouvé - ID:" << fournisseurId;
        return f;
    }

    qDebug() << "❌ Fournisseur non trouvé - ID:" << fournisseurId;
    return Fournisseur();
}

Fournisseur FournisseurManager::rechercherFournisseurParNom(const QString &nom)
{
    for (const Fournisseur &f : fournisseurs) {
        if (f.nom.compare(nom, Qt::CaseInsensitive) == 0) {
            return f;
        }
    }
    return Fournisseur();
}

QList<Fournisseur> FournisseurManager::rechercherFournisseurs(const QString &critere)
{
    QList<Fournisseur> resultats;
    QString critereLower = critere.toLower();

    for (const Fournisseur &f : fournisseurs) {
        if (f.nom.toLower().contains(critereLower) ||
            f.telephone.contains(critere) ||
            QString::number(f.id_fournisseur).contains(critere)) {
            resultats.append(f);
        }
    }

    return resultats;
}



// ==================== MÉTHODES CRUD COMMANDES ====================

bool FournisseurManager::ajouterCommande(const Commande &commande)
{
    qDebug() << "=== AJOUT COMMANDE ===";

    Commande nouvelleCommande = commande;
    if (nouvelleCommande.id_commande == 0) {
        nouvelleCommande.id_commande = getProchainIDCommande();
    }

    commandes.append(nouvelleCommande);

    if (sauvegarderCommandeDansBDD(nouvelleCommande)) {
        qDebug() << "✅ Commande ajoutée - ID:" << nouvelleCommande.id_commande;
        emit commandeAjoutee(nouvelleCommande);
        return true;
    } else {
        commandes.removeLast();
        return false;
    }
}

bool FournisseurManager::modifierCommande(int id, const Commande &nouvelleCommande)
{
    int index = -1;
    for (int i = 0; i < commandes.size(); ++i) {
        if (commandes[i].id_commande == id) {
            index = i;
            break;
        }
    }

    if (index == -1) return false;

    Commande ancienne = commandes[index];
    commandes[index] = nouvelleCommande;
    commandes[index].id_commande = id;

    if (mettreAJourCommandeDansBDD(id, nouvelleCommande)) {
        emit commandeModifiee(nouvelleCommande);
        return true;
    } else {
        commandes[index] = ancienne;
        return false;
    }
}

bool FournisseurManager::supprimerCommande(int id)
{
    int index = -1;
    Commande commandeASupprimer;

    for (int i = 0; i < commandes.size(); ++i) {
        if (commandes[i].id_commande == id) {
            index = i;
            commandeASupprimer = commandes[i];
            break;
        }
    }

    if (index == -1) return false;

    if (supprimerCommandeDeBDD(id)) {
        commandes.removeAt(index);
        emit commandeSupprimee(commandeASupprimer);
        return true;
    }
    return false;
}

Commande FournisseurManager::rechercherCommande(int id)
{
    for (const Commande &c : commandes) {
        if (c.id_commande == id) {
            return c;
        }
    }
    return Commande();
}

QList<Commande> FournisseurManager::getToutesLesCommandes() const
{
    return commandes;
}

QList<Commande> FournisseurManager::getCommandesFournisseur(int idFournisseur)
{
    QList<Commande> resultats;
    for (const Commande &c : commandes) {
        if (c.id_fournisseur == idFournisseur) {
            resultats.append(c);
        }
    }
    return resultats;
}

// ==================== VALIDATION ====================

bool FournisseurManager::validerFournisseur(const Fournisseur &fournisseur, QStringList &erreurs) const
{
    erreurs.clear();

    if (fournisseur.nom.isEmpty()) {
        erreurs << "Le nom est obligatoire";
    } else if (fournisseur.nom.length() < 2) {
        erreurs << "Le nom doit contenir au moins 2 caractères";
    } else if (!validerNom(fournisseur.nom)) {
        erreurs << "Le nom contient des caractères invalides";
    }

    if (fournisseur.telephone.isEmpty()) {
        erreurs << "Le téléphone est obligatoire";
    } else if (!validerTelephone(fournisseur.telephone)) {
        erreurs << "Le téléphone doit contenir au moins 8 chiffres";
    }

    return erreurs.isEmpty();
}

bool FournisseurManager::validerNom(const QString &nom) const
{
    return validerNomStatique(nom);
}

bool FournisseurManager::validerTelephone(const QString &telephone) const
{
    return validerTelephoneStatique(telephone);
}

bool FournisseurManager::validerNomStatique(const QString &nom)
{
    if (nom.isEmpty()) return false;
    QRegularExpression regex("^[A-Za-zÀ-ÿ][A-Za-zÀ-ÿ' -]{0,48}[A-Za-zÀ-ÿ]?$");
    return regex.match(nom.trimmed()).hasMatch();
}

bool FournisseurManager::validerTelephoneStatique(const QString &telephone)
{
    QString tel = telephone.trimmed().replace(" ", "").replace(".", "").replace("-", "");

    if (tel.length() == 8) {
        QRegularExpression regex("^[0-9]{8}$");
        return regex.match(tel).hasMatch();
    }

    return false;
}

// ==================== CORRECTION DES DONNÉES ====================

QString FournisseurManager::corrigerNumero(const QString &numero)
{
    QString numeroCorrige = numero.trimmed().replace(" ", "").replace(".", "").replace("-", "");

    if (numeroCorrige.length() == 8 && validerTelephoneStatique(numeroCorrige)) {
        return "+216" + numeroCorrige;
    }

    if (numeroCorrige.startsWith("00216")) {
        return "+216" + numeroCorrige.mid(5);
    }

    return numeroCorrige;
}

// ==================== VÉRIFICATIONS ====================

bool FournisseurManager::fournisseurExists(const QString &nom, const QString &telephone)
{
    QString telCorrige = corrigerNumero(telephone);

    for (const Fournisseur &f : fournisseurs) {
        if (f.nom.compare(nom, Qt::CaseInsensitive) == 0 || f.telephone == telCorrige) {
            return true;
        }
    }
    return false;
}

bool FournisseurManager::nomExists(const QString &nom)
{
    for (const Fournisseur &f : fournisseurs) {
        if (f.nom.compare(nom, Qt::CaseInsensitive) == 0) {
            return true;
        }
    }
    return false;
}

bool FournisseurManager::telephoneExists(const QString &telephone)
{
    QString telCorrige = corrigerNumero(telephone);

    for (const Fournisseur &f : fournisseurs) {
        if (f.telephone == telCorrige) {
            return true;
        }
    }
    return false;
}

bool FournisseurManager::idExists(int id)
{
    for (const Fournisseur &f : fournisseurs) {
        if (f.id_fournisseur == id) {
            return true;
        }
    }
    return false;
}

// ==================== STATISTIQUES ====================

QMap<QString, int> FournisseurManager::calculerStatsCommandes() const
{
    QMap<QString, int> stats;

    for (const Commande &c : commandes) {
        stats[c.produit]++;
    }

    return stats;
}

QMap<QString, int> FournisseurManager::calculerStatsParStatut() const
{
    QMap<QString, int> stats;
    stats["en_attente"] = 0;
    stats["confirmée"] = 0;
    stats["livrée"] = 0;
    stats["annulée"] = 0;

    for (const Commande &c : commandes) {
        stats[c.statut]++;
    }

    return stats;
}

int FournisseurManager::getNombreFournisseurs() const
{
    return fournisseurs.size();
}

int FournisseurManager::getNombreCommandes() const
{
    return commandes.size();
}

int FournisseurManager::getNombreCommandesFournisseur(int idFournisseur) const
{
    int count = 0;
    for (const Commande &c : commandes) {
        if (c.id_fournisseur == idFournisseur) {
            count++;
        }
    }
    return count;
}

// ==================== UTILITAIRES ====================

QString FournisseurManager::formaterNumeroTunisien(const QString &phone) const
{
    QString numero = phone.trimmed().replace(" ", "").replace(".", "").replace("-", "");

    numero = numero.replace("+216", "").replace("00216", "");

    if (numero.startsWith("0")) {
        numero = numero.mid(1);
    }

    if (numero.length() == 8) {
        return "+216 " + numero;
    }

    return numero;
}

void FournisseurManager::rafraichirDonnees()
{
    chargerFournisseursDepuisBDD();
    chargerCommandesDepuisBDD();
    qDebug() << "🔄 Données fournisseurs rafraîchies -" << fournisseurs.size() << "fournisseurs,"
             << commandes.size() << "commandes";
    emit donneesRafraichies();
}

// ==================== TRI ====================

QList<Fournisseur> FournisseurManager::trierParNom(bool croissant)
{
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");  // ← CORRIGER ICI

    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ BDD non disponible pour tri fournisseurs";
        return QList<Fournisseur>();
    }

    QSqlQuery query(db);
    QString ordre = croissant ? "ASC" : "DESC";
    QString sql = QString("SELECT ID_FOURNISSEUR, NOM, TELEPHONE FROM FOURNISSEURS ORDER BY NOM %1").arg(ordre);

    QList<Fournisseur> result;

    if (query.exec(sql)) {
        while (query.next()) {
            Fournisseur f;
            f.id_fournisseur = query.value(0).toInt();
            f.nom           = query.value(1).toString();
            f.telephone     = query.value(2).toString();
            result.append(f);
        }
        qDebug() << "✅ Fournisseurs triés par nom:" << result.size();
    } else {
        qDebug() << "❌ Erreur tri fournisseurs:" << query.lastError().text();
    }

    return result;
}

QList<Fournisseur> FournisseurManager::trierParID(bool croissant)
{
    QList<Fournisseur> fournisseursTries = fournisseurs;

    std::sort(fournisseursTries.begin(), fournisseursTries.end(),
              [croissant](const Fournisseur &a, const Fournisseur &b) {
                  if (croissant) {
                      return a.id_fournisseur < b.id_fournisseur;
                  } else {
                      return a.id_fournisseur > b.id_fournisseur;
                  }
              });

    return fournisseursTries;
}

QList<Commande> FournisseurManager::trierCommandesParDate(bool croissant)
{
    QList<Commande> commandesTriees = commandes;

    std::sort(commandesTriees.begin(), commandesTriees.end(),
              [croissant](const Commande &a, const Commande &b) {
                  if (croissant) {
                      return a.date_suggestion < b.date_suggestion;
                  } else {
                      return a.date_suggestion > b.date_suggestion;
                  }
              });

    return commandesTriees;
}

// ==================== EXPORT ====================

QString FournisseurManager::genererRapportHTML() const
{
    QString html = "<html><head><meta charset=\"utf-8\"><title>Rapport Fournisseurs</title>";
    html += "<style>";
    html += "body { font-family: Arial; margin: 20px; }";
    html += "table { width: 100%; border-collapse: collapse; margin: 20px 0; }";
    html += "th, td { border: 1px solid #ddd; padding: 12px; text-align: left; }";
    html += "th { background-color: #4CAF50; color: white; }";
    html += "tr:nth-child(even) { background-color: #f2f2f2; }";
    html += "</style></head><body>";
    html += QString("<h1>Rapport Fournisseurs (%1)</h1>").arg(QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"));
    html += "<table><tr><th>ID</th><th>Nom</th><th>Téléphone</th></tr>";

    for (const Fournisseur &f : fournisseurs) {
        html += QString("<tr><td>%1</td><td>%2</td><td>%3</td></tr>")
        .arg(f.id_fournisseur)
            .arg(f.nom.toHtmlEscaped())
            .arg(formaterNumeroTunisien(f.telephone).toHtmlEscaped());
    }

    html += "</table></body></html>";
    return html;
}

QString FournisseurManager::genererRapportTexte() const
{
    QString rapport = "RAPPORT FOURNISSEURS\n===================\n\n";
    rapport += QString("Généré le: %1\n\n").arg(QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"));
    rapport += QString("Total fournisseurs: %1\n\n").arg(fournisseurs.size());

    for (const Fournisseur &f : fournisseurs) {
        rapport += QString("ID: %1 | Nom: %2 | Tél: %3\n")
                       .arg(f.id_fournisseur)
                       .arg(f.nom)
                       .arg(formaterNumeroTunisien(f.telephone));
    }

    return rapport;
}

QString FournisseurManager::genererRapportCommandesHTML() const
{
    QString html = "<html><head><meta charset=\"utf-8\"><title>Rapport Commandes</title>";
    html += "<style>";
    html += "body { font-family: Arial; margin: 20px; }";
    html += "table { width: 100%; border-collapse: collapse; margin: 20px 0; }";
    html += "th, td { border: 1px solid #ddd; padding: 12px; text-align: left; }";
    html += "th { background-color: #2196F3; color: white; }";
    html += "</style></head><body>";
    html += "<h1>Rapport Commandes</h1>";
    html += "<table><tr><th>ID</th><th>Fournisseur</th><th>Produit</th><th>Quantité</th><th>Statut</th></tr>";

    for (const Commande &c : commandes) {
        Fournisseur f = const_cast<FournisseurManager*>(this)->rechercherFournisseur(c.id_fournisseur);
        html += QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td></tr>")
                    .arg(c.id_commande)
                    .arg(f.nom.toHtmlEscaped())
                    .arg(c.produit.toHtmlEscaped())
                    .arg(c.quantite)
                    .arg(c.statut.toHtmlEscaped());
    }

    html += "</table></body></html>";
    return html;
}

// ==================== MÉTHODES PRIVÉES BDD ====================

void FournisseurManager::chargerFournisseursDepuisBDD()
{
    fournisseurs.clear();

    // CORRECTION: Utiliser la bonne connexion
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");

    if (!db.isValid()) {
        qDebug() << "❌ Connexion BDD invalide pour les fournisseurs";
        return;
    }

    if (!db.isOpen()) {
        qDebug() << "❌ Base de données non ouverte pour le chargement des fournisseurs";
        return;
    }

    QSqlQuery query(db);  // IMPORTANT: Passer 'db' au constructeur

    // Utiliser les bons noms de colonnes selon votre schéma
    QString sql = "SELECT ID_FOURNISSEUR, NOM, TELEPHONE FROM FOURNISSEURS ORDER BY ID_FOURNISSEUR";

    if (query.exec(sql)) {
        int count = 0;
        while (query.next()) {
            Fournisseur fournisseur;
            fournisseur.id_fournisseur = query.value(0).toInt();
            fournisseur.nom            = query.value(1).toString();
            fournisseur.telephone      = query.value(2).toString();

            fournisseurs.append(fournisseur);
            count++;
        }
        qDebug() << "✅" << count << "fournisseurs chargés depuis la base";
    } else {
        qDebug() << "❌ Erreur chargement fournisseurs:" << query.lastError().text();
        qDebug() << "   Requête SQL:" << sql;
    }
}

void FournisseurManager::chargerCommandesDepuisBDD()
{
    qDebug() << "=== CHARGEMENT COMMANDES ===";
    commandes.clear();

    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");

    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ BDD non disponible pour chargement commandes";
        return;
    }

    // CORRECTION: Ne pas vérifier l'existence de la table, essayer directement la requête
    // Car parfois la liste des tables peut être incomplète ou avoir des problèmes de casse

    QSqlQuery query(db);
    QString sql = "SELECT ID_COMMANDE, ID_FOURNISSEUR, PRODUIT, QUANTITE, STATUT, DATE_SUGGESTION, REMARQUES "
                  "FROM COMMANDES ORDER BY DATE_SUGGESTION DESC";

    qDebug() << "📋 Tentative de chargement des commandes...";

    if (query.exec(sql)) {
        int count = 0;
        while (query.next()) {
            Commande c;
            c.id_commande = query.value(0).toInt();
            c.id_fournisseur = query.value(1).toInt();
            c.produit = query.value(2).toString();
            c.quantite = query.value(3).toInt();
            c.statut = query.value(4).toString();
            c.date_suggestion = query.value(5).toString();
            c.remarques = query.value(6).toString();
            commandes.append(c);
            count++;
        }
        qDebug() << "✅" << count << "commandes chargées depuis la base";

        if (count > 0) {
            // Afficher un échantillon pour vérification
            qDebug() << "📦 Échantillon des commandes chargées:";
            for (int i = 0; i < qMin(3, commandes.size()); ++i) {
                qDebug() << "   - Commande" << commandes[i].id_commande << ":"
                         << commandes[i].produit << "(Fournisseur:" << commandes[i].id_fournisseur << ")";
            }
        }
    } else {
        qDebug() << "❌ Erreur chargement commandes:" << query.lastError().text();
        qDebug() << "   Requête:" << sql;

        // Essayer avec différents noms de table (casse différente)
        qDebug() << "🔄 Essai avec différents noms de table...";
    }
}


bool FournisseurManager::sauvegarderFournisseurDansBDD(const Fournisseur &fournisseur)
{
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");  // ← CORRIGER ICI

    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ BDD non ouverte pour sauvegarde fournisseur";
        return false;
    }

    if (!db.transaction()) {
        qDebug() << "❌ Transaction impossible";
        return false;
    }

    QSqlQuery query(db);
    query.prepare("INSERT INTO FOURNISSEUR (NOM, TELEPHONE) VALUES (:nom, :telephone)");
    query.bindValue(":nom", fournisseur.nom);
    query.bindValue(":telephone", fournisseur.telephone);

    if (!query.exec()) {
        qDebug() << "❌ ERREUR INSERTION FOURNISSEUR:" << query.lastError().text();
        db.rollback();
        return false;
    }

    // Récupération de l'ID généré par le trigger
    QSqlQuery idQuery(db);
    if (!idQuery.exec("SELECT seq_fournisseur.CURRVAL FROM DUAL") || !idQuery.next()) {
        qDebug() << "⚠️ Impossible de récupérer CURRVAL de seq_fournisseur:" << idQuery.lastError().text();
    }

    if (!db.commit()) {
        qDebug() << "❌ ERREUR COMMIT:" << db.lastError().text();
        db.rollback();
        return false;
    }

    qDebug() << "✅ Fournisseur ajouté avec succès";
    return true;
}

bool FournisseurManager::mettreAJourFournisseurDansBDD(int fournisseurId, const Fournisseur &fournisseur)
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
    query.prepare("UPDATE FOURNISSEURS SET NOM = :nom, TELEPHONE = :telephone WHERE ID_FOURNISSEUR = :id");
    query.bindValue(":nom", fournisseur.nom);
    query.bindValue(":telephone", fournisseur.telephone);
    query.bindValue(":id", fournisseurId);

    qDebug() << "📝 Exécution UPDATE fournisseur ID:" << fournisseurId;

    if (query.exec()) {
        if (db.commit()) {
            qDebug() << "✅ Fournisseur modifié avec succès - ID:" << fournisseurId;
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

bool FournisseurManager::supprimerFournisseurDeBDD(int fournisseurId)
{
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");  // ← CORRIGER ICI

    if (!db.isOpen()) {
        qDebug() << "❌ Base de données non ouverte pour la suppression";
        return false;
    }

    QSqlQuery query(db);
    query.prepare("DELETE FROM FOURNISSEURS WHERE ID_FOURNISSEUR = :id");
    query.bindValue(":id", fournisseurId);

    qDebug() << "🗑️ Exécution DELETE fournisseur ID:" << fournisseurId;

    if (query.exec()) {
        qDebug() << "✅ Fournisseur supprimé de la base de données - ID:" << fournisseurId;
        return true;
    } else {
        qDebug() << "❌ ERREUR DELETE:" << query.lastError().text();
        return false;
    }
}


bool FournisseurManager::sauvegarderCommandeDansBDD(const Commande &commande)
{
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
    QSqlQuery query(db);
    QString sql = "INSERT INTO COMMANDES (ID_FOURNISSEUR, PRODUIT, QUANTITE, STATUT, DATE_SUGGESTION, REMARQUES) "
                  "VALUES (:id_fournisseur, :produit, :quantite, :statut, :date, :remarques)";
    query.prepare(sql);
    query.bindValue(":id_fournisseur", commande.id_fournisseur);
    query.bindValue(":produit", commande.produit);
    query.bindValue(":quantite", commande.quantite);
    query.bindValue(":statut", commande.statut);
    query.bindValue(":date", QDateTime::currentDateTime());
    query.bindValue(":remarques", commande.remarques);

    if (query.exec()) {
        qDebug() << "✅ Commande sauvegardée";
        return true;
    } else {
        qDebug() << "❌ Erreur sauvegarde commande:" << query.lastError().text();
        return false;
    }
}
bool FournisseurManager::mettreAJourCommandeDansBDD(int id, const Commande &commande)
{
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
    QSqlQuery query(db);
    QString sql = "UPDATE COMMANDES SET PRODUIT = :produit, QUANTITE = :quantite, "
                  "STATUT = :statut, REMARQUES = :remarques WHERE ID_COMMANDE = :id";
    query.prepare(sql);
    query.bindValue(":produit", commande.produit);
    query.bindValue(":quantite", commande.quantite);
    query.bindValue(":statut", commande.statut);
    query.bindValue(":remarques", commande.remarques);
    query.bindValue(":id", id);

    return query.exec();
}
bool FournisseurManager::supprimerCommandeDeBDD(int id)
{
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
    QSqlQuery query(db);
    QString sql = "DELETE FROM COMMANDES WHERE ID_COMMANDE = :id";
    query.prepare(sql);
    query.bindValue(":id", id);

    return query.exec();
}
int FournisseurManager::getProchainIDFournisseur() const
{
    int maxId = 0;
    for (const Fournisseur &f : fournisseurs) {
        if (f.id_fournisseur > maxId) {
            maxId = f.id_fournisseur;
        }
    }
    return maxId + 1;
}
int FournisseurManager::getProchainIDCommande() const
{
    int maxId = 0;
    for (const Commande &c : commandes) {
        if (c.id_commande > maxId) {
            maxId = c.id_commande;
        }
    }
    return maxId + 1;
}

// ==================== STATISTIQUES POUR GRAPHIQUES CERCLE ====================
// ==================== STATISTIQUES POUR GRAPHIQUES CERCLE ====================
// ==================== STATISTIQUES POUR GRAPHIQUES CERCLE ====================

QMap<QString, int> FournisseurManager::getStatsProduits() const
{
    QMap<QString, int> stats;

    for (const Commande &commande : commandes) {
        if (!commande.produit.isEmpty()) {
            stats[commande.produit]++;
        }
    }

    qDebug() << "📊 Stats produits calculées:" << stats.size() << "produits";
    return stats;
}

QMap<QString, int> FournisseurManager::getStatsStatutCommandes() const
{
    QMap<QString, int> stats;

    for (const Commande &commande : commandes) {
        if (!commande.statut.isEmpty()) {
            stats[commande.statut]++;
        }
    }

    qDebug() << "📊 Stats statuts commandes calculées:" << stats;
    return stats;
}

QMap<QString, int> FournisseurManager::getStatsFournisseursParCommandes() const
{
    QMap<QString, int> stats;

    for (const Commande &commande : commandes) {
        for (const Fournisseur &fournisseur : fournisseurs) {
            if (fournisseur.id_fournisseur == commande.id_fournisseur) {
                stats[fournisseur.nom]++;
                break;
            }
        }
    }

    qDebug() << "📊 Stats fournisseurs par commandes calculées:" << stats.size() << "fournisseurs";
    return stats;
}

int FournisseurManager::getTotalCommandes() const
{
    return commandes.size();
}

QList<QString> FournisseurManager::getTopProduits(int limit) const
{
    QMap<QString, int> stats = getStatsProduits();

    // Convertir en liste pour trier
    QList<QPair<QString, int>> pairs;
    for (auto it = stats.begin(); it != stats.end(); ++it) {
        pairs.append(qMakePair(it.key(), it.value()));
    }

    // Trier par quantité décroissante
    std::sort(pairs.begin(), pairs.end(),
              [](const QPair<QString, int> &a, const QPair<QString, int> &b) {
                  return a.second > b.second;
              });

    // Prendre les 'limit' premiers
    QList<QString> topProduits;
    for (int i = 0; i < qMin(limit, pairs.size()); ++i) {
        topProduits.append(pairs[i].first);
    }

    return topProduits;
}

QList<QString> FournisseurManager::getTopFournisseurs(int limit) const
{
    QMap<QString, int> stats = getStatsFournisseursParCommandes();

    // Convertir en liste pour trier
    QList<QPair<QString, int>> pairs;
    for (auto it = stats.begin(); it != stats.end(); ++it) {
        pairs.append(qMakePair(it.key(), it.value()));
    }

    // Trier par nombre de commandes décroissant
    std::sort(pairs.begin(), pairs.end(),
              [](const QPair<QString, int> &a, const QPair<QString, int> &b) {
                  return a.second > b.second;
              });

    // Prendre les 'limit' premiers
    QList<QString> topFournisseurs;
    for (int i = 0; i < qMin(limit, pairs.size()); ++i) {
        topFournisseurs.append(pairs[i].first);
    }

    return topFournisseurs;
}

QString FournisseurManager::genererRapportStatsHTML() const
{
    QMap<QString, int> statsProduits = getStatsProduits();
    QMap<QString, int> statsStatut = getStatsStatutCommandes();
    QMap<QString, int> statsFournisseurs = getStatsFournisseursParCommandes();

    QString html = "<html><head><meta charset=\"utf-8\"><title>Statistiques</title>";
    html += "<style>";
    html += "body { font-family: Arial; margin: 0; padding: 20px; background: #f8f9fa; }";
    html += ".container { display: flex; justify-content: center; gap: 30px; flex-wrap: wrap; }";
    html += ".carte { background: white; border-radius: 15px; padding: 25px; width: 280px; text-align: center; box-shadow: 0 4px 12px rgba(0,0,0,0.1); }";
    html += ".titre { color: #2c3e50; font-size: 20px; margin-bottom: 20px; font-weight: bold; }";
    html += "</style></head><body>";

    html += "<h1 style='text-align: center; color: #2c3e50; margin-bottom: 40px;'>📊 Statistiques</h1>";

    // ========== SUPPRIMER TOUT LE TEXTE ==========
    // ========== GARDER SEULEMENT LES CERCLES ==========

    html += "<div class=\"container\">";

    // Carte Produits - CERCLES SEULEMENT
    html += "<div class=\"carte\">";
    html += "<div class=\"titre\">📦 Produits</div>";
    html += genererGraphiqueCirculaireHTML(statsProduits, "");
    html += "</div>";

    // Carte Statuts - CERCLES SEULEMENT
    html += "<div class=\"carte\">";
    html += "<div class=\"titre\">📋 Statuts</div>";
    html += genererGraphiqueCirculaireHTML(statsStatut, "");
    html += "</div>";

    // Carte Fournisseurs - CERCLES SEULEMENT
    html += "<div class=\"carte\">";
    html += "<div class=\"titre\">⭐ Fournisseurs</div>";
    html += genererGraphiqueCirculaireHTML(statsFournisseurs, "");
    html += "</div>";

    html += "</div>";

    // ========== SUPPRIMER TOUTES LES STATS GÉNÉRALES ==========
    // ❌ SUPPRIMER: "📈 Général", "🏆 Top Produits", "⭐ Top Fournisseurs", "📊 Répartition Statuts"

    html += "</body></html>";

    return html;
}


QString FournisseurManager::genererGraphiqueCirculaireHTML(const QMap<QString, int> &data, const QString &titre) const
{
    if (data.isEmpty()) {
        return "<div style='text-align: center; padding: 40px;'>"
               "<p style='color: #666;'>Aucune donnée</p>"
               "</div>";
    }

    int total = 0;
    for (int value : data) total += value;

    QString html;

    // UNIQUEMENT DES CERCLES
    html += "<div style='text-align: center;'>";

    // Titre simple
    html += "<h3 style='color: #2c3e50; margin-bottom: 20px;'>" + titre + "</h3>";

    QVector<QString> colors = {"#e74c3c", "#3498db", "#2ecc71", "#f39c12", "#9b59b6", "#1abc9c"};
    int colorIndex = 0;

    // CERCLES
    html += "<div style='display: flex; flex-wrap: wrap; justify-content: center; gap: 20px;'>";

    for (auto it = data.begin(); it != data.end(); ++it) {
        QString color = colors[colorIndex % colors.size()];

        html += "<div style='text-align: center;'>";
        // CERCLE
        html += "<div style='width: 80px; height: 80px; border-radius: 50%; background: " + color + "; display: flex; align-items: center; justify-content: center; margin: 0 auto;'>";
        html += "<span style='color: white; font-weight: bold; font-size: 18px;'>" + QString::number(it.value()) + "</span>";
        html += "</div>";
        // Nom sous le cercle
        html += "<div style='margin-top: 8px; font-size: 12px; color: #2c3e50;'>" + it.key() + "</div>";
        html += "</div>";

        colorIndex++;
    }

    html += "</div>";
    html += "</div>";

    return html;
}


// Ajoutez ces méthodes à la fin de votre fournisseurmanager.cpp


bool FournisseurManager::enregistrerCommande(int idFournisseur, const QString &produit, int quantite, const QString &statut)
{
    qDebug() << "💾 Enregistrement commande - Fournisseur:" << idFournisseur
             << "Produit:" << produit << "Quantité:" << quantite;

    // Vérifier si le fournisseur existe
    Fournisseur fournisseur = rechercherFournisseur(idFournisseur);
    if (fournisseur.id_fournisseur == 0) {
        qDebug() << "❌ Fournisseur introuvable:" << idFournisseur;
        return false;
    }

    // Validation des données
    if (produit.isEmpty() || quantite <= 0) {
        qDebug() << "❌ Données de commande invalides";
        return false;
    }

    QSqlQuery query;
    query.prepare("INSERT INTO COMMANDES (ID_FOURNISSEUR, PRODUIT, QUANTITE, STATUT, DATE_SUGGESTION) "
                  "VALUES (:id_fournisseur, :produit, :quantite, :statut, SYSDATE)");

    query.bindValue(":id_fournisseur", idFournisseur);
    query.bindValue(":produit", produit);
    query.bindValue(":quantite", quantite);
    query.bindValue(":statut", statut);

    if (query.exec()) {
        qDebug() << "✅ Commande enregistrée avec succès";

        // Recharger les données
        chargerCommandesDepuisBDD();

        // Émettre le signal
        Commande nouvelleCommande;
        nouvelleCommande.id_fournisseur = idFournisseur;
        nouvelleCommande.produit = produit;
        nouvelleCommande.quantite = quantite;
        nouvelleCommande.statut = statut;
        nouvelleCommande.date_suggestion = QDate::currentDate().toString("dd/MM/yyyy");

        emit commandeAjoutee(nouvelleCommande);
        return true;
    } else {
        qDebug() << "❌ Erreur enregistrement commande:" << query.lastError().text();
        return false;
    }
}


QList<CommandeSuggestion> FournisseurManager::genererSuggestionsCommandes()
{
    qDebug() << "=== GÉNÉRATION SUGGESTIONS COMMANDES ===";

    QList<CommandeSuggestion> suggestions;

    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");

    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ BDD non disponible pour suggestions";
        return suggestions;
    }

    // Récupérer les pièces avec stock faible
    QSqlQuery query(db);
    QString sql = "SELECT p.ID_PIECE, p.REFERENCE, p.QUANTITE, p.PRIX "
                  "FROM PIECES p "
                  "WHERE p.QUANTITE < 10 "
                  "ORDER BY p.QUANTITE ASC";

    if (!query.exec(sql)) {
        qDebug() << "❌ Erreur requête suggestions:" << query.lastError().text();
        return suggestions;
    }

    // Créer des suggestions pour chaque pièce en stock faible
    while (query.next()) {
        QString reference = query.value(1).toString();
        int quantiteActuelle = query.value(2).toInt();

        // Déterminer le fournisseur approprié (simplification : prendre le premier fournisseur)
        if (!fournisseurs.isEmpty()) {
            CommandeSuggestion sugg;
            sugg.id_fournisseur = fournisseurs.first().id_fournisseur;
            sugg.nom_fournisseur = fournisseurs.first().nom;
            sugg.produit = reference;

            // Calculer quantité suggérée (20 - stock actuel, minimum 5)
            sugg.quantite = qMax(5, 20 - quantiteActuelle);

            if (quantiteActuelle == 0) {
                sugg.raison = "⚠️ RUPTURE DE STOCK - Commande urgente";
            } else if (quantiteActuelle < 5) {
                sugg.raison = "🔴 Stock critique - Réapprovisionnement nécessaire";
            } else {
                sugg.raison = "🟡 Stock faible - Réapprovisionnement recommandé";
            }

            suggestions.append(sugg);
        }
    }

    qDebug() << "✅" << suggestions.size() << "suggestions générées";
    return suggestions;
}

