#include "clientmanager.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QRegularExpression>
#include <QMessageBox>
#include <QDate>
#include <QRandomGenerator>
#include <QSqlRecord> // AJOUTÉ
#include <QDebug>


#include <QString>
#include <QDebug>


// Opérateur de debug
ClientManager::ClientManager(QObject *parent) : QObject(parent)
{
    chargerClientsDepuisBDD();
}

// ==================== MÉTHODES CRUD ====================

bool ClientManager::ajouterClient(const Client &client)
{
    // ========== VALIDATION PRÉALABLE ==========
    qDebug() << "=== TENTATIVE AJOUT CLIENT ===";
    qDebug() << "Nom:" << (client.name.isNull() ? "NULL" : client.name);
    qDebug() << "Phone:" << (client.phone.isNull() ? "NULL" : client.phone);
    qDebug() << "Email:" << (client.email.isNull() ? "NULL" : client.email);
    qDebug() << "Sexe:" << (client.sexe.isNull() ? "NULL" : client.sexe);

    // Vérifier que les champs obligatoires ne sont pas vides
    if (client.name.isEmpty()) {
        qDebug() << "❌ Nom vide";
        return false;
    }
    if (client.phone.isEmpty()) {
        qDebug() << "❌ Phone vide";
        return false;
    }
    if (client.email.isEmpty()) {
        qDebug() << "❌ Email vide";
        return false;
    }
    if (client.sexe.isEmpty()) {
        qDebug() << "❌ Sexe vide";
        return false;
    }

    // ========== CONNEXION BASE DE DONNÉES ==========
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");
    if (!db.isOpen()) {
        qDebug() << "❌ Base de données non ouverte";
        return false;
    }

    // ========== PRÉPARATION REQUÊTE ==========
    QSqlQuery query(db);
    query.prepare("INSERT INTO CLIENTS (NOM, PHONE, SEXE, EMAIL) "
                  "VALUES (:nom, :phone, :sexe, :email)");

    // Nettoyer et valider les données avant binding
    QString nomPropre = client.name.trimmed();
    QString phonePropre = client.phone.trimmed();
    QString emailPropre = client.email.trimmed().toLower();
    QString sexePropre = client.sexe.trimmed().toUpper().left(1); // Seulement 'M' ou 'F'

    qDebug() << "Données nettoyées:";
    qDebug() << "  Nom:" << nomPropre;
    qDebug() << "  Phone:" << phonePropre;
    qDebug() << "  Email:" << emailPropre;
    qDebug() << "  Sexe:" << sexePropre;

    // Binding des valeurs
    query.bindValue(":nom", nomPropre);
    query.bindValue(":phone", phonePropre);
    query.bindValue(":sexe", sexePropre);
    query.bindValue(":email", emailPropre);

    qDebug() << "Requête SQL:" << query.lastQuery();

    // ========== EXÉCUTION ==========
    if (query.exec()) {
        qDebug() << "✅ Client ajouté avec succès en base de données";

        // Recharger les clients depuis la BDD
        chargerClientsDepuisBDD();

        return true;
    } else {
        qDebug() << "❌ Échec sauvegarde BDD:" << query.lastError().text();
        qDebug() << "   Requête exécutée:" << query.executedQuery();
        return false;
    }
}

bool ClientManager::modifierClient(int id, const Client &nouveauClient)
{
    // Validation des données
    QStringList erreurs;
    if (!validerClient(nouveauClient, erreurs)) {
        qDebug() << "❌ Validation échouée:" << erreurs;
        return false;
    }

    // Trouver le client
    int index = -1;
    for (int i = 0; i < clients.size(); ++i) {
        if (clients[i].id == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        qDebug() << "❌ Client non trouvé ID:" << id;
        return false;
    }

    // Vérifier les doublons (exclure le client actuel)
    for (const Client &client : clients) {
        if (client.id != id && (client.email == nouveauClient.email || client.phone == nouveauClient.phone)) {
            qDebug() << "❌ Doublon détecté avec un autre client";
            return false;
        }
    }

    // Sauvegarder l'ancien client pour rollback
    Client ancienClient = clients[index];

    // Mettre à jour dans la liste locale
    clients[index] = nouveauClient;
    clients[index].id = id; // Garder le même ID

    // Mettre à jour dans la base de données
    if (mettreAJourClientDansBDD(id, nouveauClient)) {
        qDebug() << "✅ Client modifié avec succès - ID:" << id;
        emit clientModifie(nouveauClient);
        return true;
    } else {
        // Rollback en cas d'échec
        clients[index] = ancienClient;
        qDebug() << "❌ Échec modification BDD";
        return false;
    }
}

bool ClientManager::supprimerClient(int id)
{
    // Trouver le client
    int index = -1;
    Client clientASupprimer;

    for (int i = 0; i < clients.size(); ++i) {
        if (clients[i].id == id) {
            index = i;
            clientASupprimer = clients[i];
            break;
        }
    }

    if (index == -1) {
        qDebug() << "❌ Client non trouvé ID:" << id;
        return false;
    }

    // Supprimer de la base de données
    if (supprimerClientDeBDD(id)) {
        // Supprimer de la liste locale
        clients.removeAt(index);
        qDebug() << "✅ Client supprimé avec succès - ID:" << id;
        emit clientSupprime(clientASupprimer);
        return true;
    } else {
        qDebug() << "❌ Échec suppression BDD";
        return false;
    }
}

Client ClientManager::rechercherClient(int id)
{
    for (const Client &client : clients) {
        if (client.id == id) {
            return client;
        }
    }
    return Client(); // Retourne un client vide si non trouvé
}

Client ClientManager::rechercherClientParNom(const QString &nom)
{
    for (const Client &client : clients) {
        if (client.name.compare(nom, Qt::CaseInsensitive) == 0) {
            return client;
        }
    }
    return Client();
}

QList<Client> ClientManager::rechercherClients(const QString &critere)
{
    QList<Client> resultats;
    QString critereLower = critere.toLower();

    for (const Client &client : clients) {
        if (client.name.toLower().contains(critereLower) ||      // CORRIGÉ: name
            client.phone.contains(critere) ||                   // CORRIGÉ: phone
            client.email.toLower().contains(critereLower) ||
            client.sexe.toLower().contains(critereLower) ||
            QString::number(client.id).contains(critere)) {
            resultats.append(client);
        }
    }
    return resultats;
}

QList<Client> ClientManager::getTousLesClients() const
{
    QList<Client> result;
    qDebug() << "=== CHARGEMENT CLIENTS DEPUIS BDD ===";

    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");
    if (!db.isValid()) {
        qDebug() << "❌ Connexion BDD invalide";
        return result;
    }

    if (!db.isOpen()) {
        qDebug() << "❌ Connexion BDD fermée, tentative de réouverture...";
        if (!db.open()) {
            qDebug() << "❌ Impossible de rouvrir la connexion:" << db.lastError().text();
            return result;
        }
    }

    // Essayer différents noms de table (Oracle peut être case-sensitive)
    QStringList possibleTables = {"CLIENTS", "clients", "Clients", "SYSTEM.CLIENTS"};

    for (const QString &tableName : possibleTables) {
        QSqlQuery query(db);
        QString sql = QString("SELECT ID, NOM, PHONE, EMAIL, SEXE FROM %1 ORDER BY ID").arg(tableName);

        qDebug() << "🔍 Exécution requête:" << sql;

        if (query.exec(sql)) {
            int count = 0;
            while (query.next()) {
                Client c;
                c.id = query.value(0).toInt();
                c.name = query.value(1).toString();
                c.phone = query.value(2).toString();
                c.email = query.value(3).toString();
                c.sexe = query.value(4).toString();

                result.append(c);
                count++;
            }
            qDebug() << "✅" << count << "clients chargés depuis table:" << tableName;
            break; // Arrêter dès qu'une table fonctionne
        } else {
            qDebug() << "❌ Échec avec table" << tableName << ":" << query.lastError().text();
        }
    }

    if (result.isEmpty()) {
        qDebug() << "❌ Aucun client trouvé dans aucune table";

        // Afficher les tables disponibles pour debug
        QSqlQuery tablesQuery(db);
        if (tablesQuery.exec("SELECT TABLE_NAME FROM USER_TABLES WHERE UPPER(TABLE_NAME) LIKE '%CLIENT%'")) {
            qDebug() << "📋 Tables client disponibles:";
            while (tablesQuery.next()) {
                qDebug() << "   -" << tablesQuery.value(0).toString();
            }
        }
    }

    return result;
}

// ==================== VALIDATION ====================

bool ClientManager::validerClient(const Client &client, QStringList &erreurs) const
{
    erreurs.clear();

    // Validation du nom
    if (client.name.isEmpty()) {
        erreurs << "Le nom est obligatoire";
    } else if (client.name.length() < 2) {
        erreurs << "Le nom doit contenir au moins 2 caractères";
    } else if (!validerNom(client.name)) {
        erreurs << "Le nom contient des caractères invalides";
    }

    // Validation du téléphone
    if (client.phone.isEmpty()) {
        erreurs << "Le téléphone est obligatoire";
    } else if (!validerTelephone(client.phone)) {
        erreurs << "Le téléphone doit contenir 8 chiffres valides";
    }

    // Validation de l'email
    if (client.email.isEmpty()) {
        erreurs << "L'email est obligatoire";
    } else if (!validerEmail(client.email)) {
        erreurs << "Le format de l'email est invalide";
    }

    // Validation du sexe
    if (client.sexe.isEmpty()) {
        erreurs << "Le sexe est obligatoire";
    } else if (!validerSexe(client.sexe)) {
        erreurs << "Le sexe doit être M (Masculin) ou F (Féminin)";
    }

    return erreurs.isEmpty();
}

bool ClientManager::validerEmail(const QString &email) const
{
    return validerEmailStatique(email);
}

bool ClientManager::validerTelephone(const QString &telephone) const
{
    return validerTelephoneStatique(telephone);
}

bool ClientManager::validerNom(const QString &nom) const
{
    return validerNomStatique(nom);
}

bool ClientManager::validerSexe(const QString &sexe) const
{
    return validerSexeStatique(sexe);
}

// Méthodes statiques pour la validation
bool ClientManager::validerEmailStatique(const QString &email)
{
    if (email.isEmpty()) return false;

    QRegularExpression regex("^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$");
    return regex.match(email.trimmed()).hasMatch();
}

bool ClientManager::validerTelephoneStatique(const QString &telephone)
{
    QString numeroPropre = telephone.trimmed().replace(" ", "").replace(".", "").replace("-", "");

    // Validation pour numéros tunisiens (8 chiffres)
    if (numeroPropre.length() == 8) {
        QRegularExpression regex("^[2459][0-9]{7}$");
        return regex.match(numeroPropre).hasMatch();
    }

    // Validation pour numéros internationaux (+216)
    if (numeroPropre.startsWith("+216") && numeroPropre.length() == 12) {
        QRegularExpression regex("^\\+216[2459][0-9]{7}$");
        return regex.match(numeroPropre).hasMatch();
    }

    // Validation pour format 00216
    if (numeroPropre.startsWith("00216") && numeroPropre.length() == 13) {
        QRegularExpression regex("^00216[2459][0-9]{7}$");
        return regex.match(numeroPropre).hasMatch();
    }

    return false;
}

bool ClientManager::validerNomStatique(const QString &nom)
{
    if (nom.isEmpty()) return false;

    QRegularExpression regex("^[A-Za-zÀ-ÿ][A-Za-zÀ-ÿ' -]{0,48}[A-Za-zÀ-ÿ]?$");
    return regex.match(nom.trimmed()).hasMatch();
}

bool ClientManager::validerSexeStatique(const QString &sexe)
{
    QString sexeUpper = sexe.trimmed().toUpper();
    return sexeUpper == "M" || sexeUpper == "F" ||
           sexeUpper == "MASCULIN" || sexeUpper == "FÉMININ" ||
           sexeUpper == "HOMME" || sexeUpper == "FEMME";
}

QString ClientManager::corrigerEmail(const QString &email)
{
    QString emailCorrige = email.trimmed().toLower();

    // Corrections courantes
    if (emailCorrige.contains("@gmailcom")) {
        emailCorrige = emailCorrige.replace("@gmailcom", "@gmail.com");
    }
    if (emailCorrige.contains("@yahoomail")) {
        emailCorrige = emailCorrige.replace("@yahoomail", "@yahoo.com");
    }
    if (emailCorrige.contains("@hotmailcom")) {
        emailCorrige = emailCorrige.replace("@hotmailcom", "@hotmail.com");
    }

    emailCorrige = emailCorrige.replace(" ", "");
    qDebug() << "🔧 Email corrigé:" << email << "->" << emailCorrige;
    return emailCorrige;
}

QString ClientManager::corrigerNumero(const QString &numero)
{
    QString numeroCorrige = numero.trimmed().replace(" ", "").replace(".", "").replace("-", "");

    qDebug() << "🔧 Correction numéro:" << numero << "->" << numeroCorrige;

    // Si le numéro a 8 chiffres (format tunisien), ajouter +216
    if (numeroCorrige.length() == 8 && validerTelephoneStatique(numeroCorrige)) {
        QString nouveauNumero = "+216" + numeroCorrige;
        qDebug() << "   ➕ Ajout indicatif:" << nouveauNumero;
        return nouveauNumero;
    }

    // Remplacer 00216 par +216
    if (numeroCorrige.startsWith("00216")) {
        QString nouveauNumero = "+216" + numeroCorrige.mid(5);
        qDebug() << "   🔄 Remplacement 00216->+216:" << nouveauNumero;
        return nouveauNumero;
    }

    // Si déjà au format +216, le garder
    if (numeroCorrige.startsWith("+216")) {
        qDebug() << "   ✅ Déjà au bon format";
        return numeroCorrige;
    }

    qDebug() << "   ⚠️  Aucune correction appliquée";
    return numeroCorrige;
}

// ==================== VÉRIFICATIONS ====================

bool ClientManager::clientExists(const QString &email, const QString &phone)
{
    QString emailCorrige = corrigerEmail(email);
    QString phoneCorrige = corrigerNumero(phone);

    for (const Client &client : clients) {
        if (client.email == emailCorrige || client.phone == phoneCorrige) {
            return true;
        }
    }
    return false;
}

bool ClientManager::emailExists(const QString &email)
{
    QString emailCorrige = corrigerEmail(email);

    for (const Client &client : clients) {
        if (client.email == emailCorrige) {
            return true;
        }
    }
    return false;
}

bool ClientManager::phoneExists(const QString &phone)
{
    QString phoneCorrige = corrigerNumero(phone);

    for (const Client &client : clients) {
        if (client.phone == phoneCorrige) {
            return true;
        }
    }
    return false;
}

// ==================== STATISTIQUES ====================

QMap<QString, int> ClientManager::calculerStatsParSexe() const
{
    QMap<QString, int> stats;
    stats["Masculin"] = 0;
    stats["Féminin"] = 0;
    stats["Non spécifié"] = 0;

    for (const Client &client : clients) {
        QString sexe = client.sexe.toUpper().trimmed();
        if (sexe == "M" || sexe == "MASCULIN" || sexe == "HOMME") {
            stats["Masculin"]++;
        } else if (sexe == "F" || sexe == "FÉMININ" || sexe == "FEMME") {
            stats["Féminin"]++;
        } else {
            stats["Non spécifié"]++;
        }
    }

    qDebug() << "📊 Stats par sexe calculées:" << stats;
    return stats;
}

QMap<QString, int> ClientManager::calculerStatsMensuelles() const
{
    QMap<QString, int> stats;
    QDate currentDate = QDate::currentDate();

    // Initialiser les 12 derniers mois
    for (int i = 0; i < 12; ++i) {
        QDate monthDate = currentDate.addMonths(-i);
        QString key = monthDate.toString("yyyy-MM");
        stats[key] = 0;
    }

    // Compter les clients par mois (simulation - à adapter selon vos données)
    for (const Client &client : clients) {
        // Si vous avez une date de création dans Client, utilisez-la
        // Pour l'instant, on simule avec une répartition aléatoire
        int monthsAgo = QRandomGenerator::global()->bounded(12);
        QDate clientDate = currentDate.addMonths(-monthsAgo);
        QString key = clientDate.toString("yyyy-MM");
        stats[key]++;
    }

    return stats;
}

int ClientManager::getNombreClients() const
{
    return clients.size();
}

int ClientManager::getNombreClientsActifs() const
{
    // Définition d'un client actif (à adapter selon votre logique métier)
    int count = 0;
    for (const Client &client : clients) {
        // Exemple: client avec email valide et téléphone valide
        if (validerEmailStatique(client.email) && validerTelephoneStatique(client.phone)) {
            count++;
        }
    }
    return count;
}

// ==================== BASE DE DONNÉES ====================

// CORRIGER cette méthode de chargement des clients
void ClientManager::chargerClientsDepuisBDD()
{
    clients.clear();

    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");
    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ Base de données non ouverte ou invalide pour le chargement des clients";
        return;
    }

    QSqlQuery query(db);
    QString sql = "SELECT ID, NOM, PHONE, SEXE, EMAIL FROM CLIENTS ORDER BY ID";

    if (query.exec(sql)) {
        int count = 0;
        QSqlRecord rec = query.record();
        while (query.next()) {
            Client client;
            client.id    = query.value(rec.indexOf("ID")).toInt();
            client.name  = query.value(rec.indexOf("NOM")).toString();
            client.phone = query.value(rec.indexOf("PHONE")).toString();
            client.sexe  = query.value(rec.indexOf("SEXE")).toString();
            client.email = query.value(rec.indexOf("EMAIL")).toString();

            clients.append(client);
            count++;
        }
        qDebug() << "✅" << count << "clients chargés depuis la base";
    } else {
        qDebug() << "❌ Erreur chargement clients:" << query.lastError().text();
    }
}


bool ClientManager::sauvegarderClientDansBDD(const Client &client)
{
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");
    if (!db.isValid() || !db.isOpen()) { emit erreurBDD("BDD non ouverte"); return false; }

    if (!db.transaction()) { emit erreurBDD("Transaction impossible"); return false; }

    QSqlQuery query(db);
    query.prepare("INSERT INTO CLIENTS (NOM, PHONE, EMAIL, SEXE) VALUES (:nom, :telephone, :email, :sexe)");
    query.bindValue(":nom", client.name);
    query.bindValue(":telephone", client.phone);
    query.bindValue(":email", client.email);
    query.bindValue(":sexe", client.sexe);

    if (!query.exec()) {
        qDebug() << "❌ ERREUR INSERTION:" << query.lastError().text();
        db.rollback();
        emit erreurBDD("Erreur d'insertion: " + query.lastError().text());
        return false;
    }

    // Récupération ID depuis la séquence du trigger
    QSqlQuery idQuery(db);
    if (!idQuery.exec("SELECT seq_clients.CURRVAL FROM DUAL") || !idQuery.next()) {
        qDebug() << "⚠️ Impossible de récupérer CURRVAL de seq_clients:" << idQuery.lastError().text();
        // On peut continuer quand même, l'ID reste inconnu côté client
    } else {
        int newId = idQuery.value(0).toInt();
        // Mets à jour dans la liste locale si utile
    }

    if (!db.commit()) {
        qDebug() << "❌ ERREUR COMMIT:" << db.lastError().text();
        db.rollback();
        emit erreurBDD("Erreur commit: " + db.lastError().text());
        return false;
    }
    return true;
}


bool ClientManager::mettreAJourClientDansBDD(int clientId, const Client &client)
{
    // CORRECTION: Utiliser le bon nom de connexion
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");

    if (!db.isValid()) {
        qDebug() << "❌ Connexion base de données invalide";
        return false;
    }

    if (!db.isOpen()) {
        qDebug() << "❌ Base de données non ouverte pour la modification";
        return false;
    }

    if (!db.transaction()) {
        qDebug() << "❌ Impossible de démarrer la transaction";
        return false;
    }

    QSqlQuery query(db);

    QString sql = "UPDATE CLIENTS SET NOM = :nom, PHONE = :phone, EMAIL = :email, SEXE = :sexe WHERE ID = :id";
    query.prepare(sql);

    // Nettoyer les données
    query.bindValue(":nom", client.name.trimmed());
    query.bindValue(":phone", client.phone.trimmed());
    query.bindValue(":email", client.email.trimmed().toLower());
    query.bindValue(":sexe", client.sexe.trimmed().toUpper().left(1));
    query.bindValue(":id", clientId);

    qDebug() << "📝 Tentative modification client ID:" << clientId;
    qDebug() << "Nouvelles données:"
             << client.name << client.phone
             << client.email << client.sexe;

    if (query.exec()) {
        int rowsAffected = query.numRowsAffected();
        if (rowsAffected > 0) {
            if (db.commit()) {
                qDebug() << "✅ Client modifié avec succès - ID:" << clientId;
                return true;
            } else {
                qDebug() << "❌ ERREUR COMMIT:" << db.lastError().text();
                db.rollback();
                return false;
            }
        } else {
            qDebug() << "⚠️ Aucun client modifié (ID inexistant?)";
            db.rollback();
            return false;
        }
    } else {
        qDebug() << "❌ ERREUR UPDATE:" << query.lastError().text();
        qDebug() << "   Requête:" << query.executedQuery();
        db.rollback();
        return false;
    }
}

bool ClientManager::supprimerClientDeBDD(int clientId)
{
    // CORRECTION: Utiliser le bon nom de connexion
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");

    if (!db.isValid()) {
        qDebug() << "❌ Connexion base de données invalide";
        return false;
    }

    if (!db.isOpen()) {
        qDebug() << "❌ Base de données non ouverte pour la suppression";
        return false;
    }

    QSqlQuery query(db);

    QString sql = "DELETE FROM CLIENTS WHERE ID = :id";
    query.prepare(sql);
    query.bindValue(":id", clientId);

    qDebug() << "🗑️ Tentative suppression client ID:" << clientId;

    if (query.exec()) {
        int rowsAffected = query.numRowsAffected();
        if (rowsAffected > 0) {
            qDebug() << "✅ Client supprimé avec succès - ID:" << clientId;
            return true;
        } else {
            qDebug() << "⚠️ Aucun client trouvé avec ID:" << clientId;
            return false;
        }
    } else {
        qDebug() << "❌ ERREUR DELETE:" << query.lastError().text();
        qDebug() << "   Requête:" << query.executedQuery();
        return false;
    }
}

// ==================== UTILITAIRES ====================

QString ClientManager::formaterNumeroTunisien(const QString &phone) const
{
    QString numero = phone.trimmed().replace(" ", "").replace(".", "").replace("-", "");

    if (numero.length() == 8) {
        return QString("%1 %2 %3")
        .arg(numero.mid(0, 2))
            .arg(numero.mid(2, 3))
            .arg(numero.mid(5, 3));
    }

    return numero;
}

QString ClientManager::getSexeComplet(const QString &sexe) const
{
    QString sexeUpper = sexe.trimmed().toUpper();
    if (sexeUpper == "M" || sexeUpper == "MASCULIN" || sexeUpper == "HOMME") {
        return "Masculin";
    } else if (sexeUpper == "F" || sexeUpper == "FÉMININ" || sexeUpper == "FEMME") {
        return "Féminin";
    } else {
        return "Non spécifié";
    }
}

void ClientManager::rafraichirDonnees()
{
    chargerClientsDepuisBDD();
    qDebug() << "🔄 Données clients rafraîchies -" << clients.size() << "clients";
}

QList<Client> ClientManager::trierParNom(bool croissant)
{
    QList<Client> clientsTries = clients;

    std::sort(clientsTries.begin(), clientsTries.end(),
              [croissant](const Client &a, const Client &b) {
                  if (croissant) {
                      return a.name.toLower() < b.name.toLower();
                  } else {
                      return a.name.toLower() > b.name.toLower();
                  }
              });

    return clientsTries;
}

QList<Client> ClientManager::trierParID(bool croissant)
{
    QList<Client> clientsTries = clients;

    std::sort(clientsTries.begin(), clientsTries.end(),
              [croissant](const Client &a, const Client &b) {
                  if (croissant) {
                      return a.id < b.id;
                  } else {
                      return a.id > b.id;
                  }
              });

    return clientsTries;
}

// ==================== EXPORT ====================

QString ClientManager::genererRapportHTML() const
{
    QString html;

    html += "<html><head><title>Rapport Clients</title>";
    html += "<style>";
    html += "body { font-family: Arial, sans-serif; margin: 20px; }";
    html += "h1 { color: #2c3e50; }";
    html += "table { width: 100%; border-collapse: collapse; margin: 20px 0; }";
    html += "th, td { border: 1px solid #ddd; padding: 12px; text-align: left; }";
    html += "th { background-color: #3498db; color: white; }";
    html += "tr:nth-child(even) { background-color: #f2f2f2; }";
    html += ".stats { background-color: #ecf0f1; padding: 15px; border-radius: 5px; }";
    html += "</style></head><body>";

    html += "<h1>📊 Rapport des Clients</h1>";
    html += QString("<p>Généré le: %1</p>").arg(QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"));

    // Statistiques
    QMap<QString, int> stats = calculerStatsParSexe();
    html += "<div class='stats'>";
    html += "<h3>📈 Statistiques</h3>";
    html += QString("<p><strong>Total clients:</strong> %1</p>").arg(clients.size());
    html += QString("<p><strong>Clients masculins:</strong> %1</p>").arg(stats["Masculin"]);
    html += QString("<p><strong>Clients féminins:</strong> %1</p>").arg(stats["Féminin"]);
    html += QString("<p><strong>Non spécifié:</strong> %1</p>").arg(stats["Non spécifié"]);
    html += "</div>";

    // Tableau des clients
    html += "<h3>👥 Liste des Clients</h3>";
    html += "<table>";
    html += "<tr><th>ID</th><th>Nom</th><th>Téléphone</th><th>Email</th><th>Sexe</th></tr>";

    for (const Client &client : clients) {
        html += QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td></tr>")
        .arg(client.id)
            .arg(client.name)
            .arg(formaterNumeroTunisien(client.phone))
            .arg(client.email)
            .arg(getSexeComplet(client.sexe));
    }

    html += "</table>";
    html += "</body></html>";

    return html;
}

QString ClientManager::genererRapportTexte() const
{
    QString rapport;

    rapport += "📊 RAPPORT DES CLIENTS\n";
    rapport += "=====================\n\n";
    rapport += QString("Généré le: %1\n\n").arg(QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"));

    // Statistiques
    QMap<QString, int> stats = calculerStatsParSexe();
    rapport += "📈 STATISTIQUES\n";
    rapport += QString("Total clients: %1\n").arg(clients.size());
    rapport += QString("Clients masculins: %1\n").arg(stats["Masculin"]);
    rapport += QString("Clients féminins: %1\n").arg(stats["Féminin"]);
    rapport += QString("Non spécifié: %1\n\n").arg(stats["Non spécifié"]);

    // Liste des clients
    rapport += "👥 LISTE DES CLIENTS\n";
    rapport += "===================\n";

    for (const Client &client : clients) {
        rapport += QString("ID: %1 | Nom: %2 | Tél: %3 | Email: %4 | Sexe: %5\n")
                       .arg(client.id)
                       .arg(client.name)
                       .arg(formaterNumeroTunisien(client.phone))
                       .arg(client.email)
                       .arg(getSexeComplet(client.sexe));
    }

    return rapport;
}
