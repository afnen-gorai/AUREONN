#include "employesmanager.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QRegularExpression>
#include <QMessageBox>
#include <QRandomGenerator>
#include <QDateTime>


// ==================== IMPLÉMENTATION DE LA CLASSE EMPLOYE ====================

Employe::Employe()
    : id(0), nom(""), role(""), email(""), password("") {}

Employe::Employe(QString nom, QString role, QString email, QString password)
    : id(0), nom(nom), role(role), email(email), password(password) {}

Employe::Employe(int id, QString nom, QString role, QString email, QString password)
    : id(id), nom(nom), role(role), email(email), password(password) {}

// ==================== IMPLÉMENTATION DE EMPLOYESMANAGER ====================

EmployesManager::EmployesManager(QObject *parent) : QObject(parent)
{
    chargerEmployesDepuisBDD();
}

// ==================== MÉTHODES CRUD ====================

bool EmployesManager::ajouterEmploye(const Employe &employe)
{
    // Validation des données
    QStringList erreurs;
    if (!validerEmploye(employe, erreurs)) {
        qDebug() << "❌ Validation employé échouée:" << erreurs;
        return false;
    }

    // Vérifier les doublons
    if (employeExists(employe.email)) {
        qDebug() << "❌ Employé existe déjà avec cet email:" << employe.email;
        return false;
    }

    // Vérifier si l'ID est déjà utilisé (si spécifié)
    if (employe.id > 0 && idExists(employe.id)) {
        qDebug() << "❌ ID déjà utilisé:" << employe.id;
        return false;
    }

    // Ajouter à la liste locale
    Employe nouvelEmploye = employe;
    if (nouvelEmploye.id == 0) {
        nouvelEmploye.id = getProchainID();
    }

    employes.append(nouvelEmploye);

    // Sauvegarder dans la base de données
    if (sauvegarderEmployeDansBDD(nouvelEmploye)) {
        qDebug() << "✅ Employé ajouté avec succès - ID:" << nouvelEmploye.id;
        emit employeAjoute(nouvelEmploye);
        return true;
    } else {
        // Retirer de la liste locale en cas d'échec
        employes.removeLast();
        qDebug() << "❌ Échec sauvegarde BDD";
        return false;
    }
}

bool EmployesManager::modifierEmploye(int id, const Employe &nouvelEmploye)
{
    // Validation des données
    QStringList erreurs;
    if (!validerEmploye(nouvelEmploye, erreurs)) {
        qDebug() << "❌ Validation employé échouée:" << erreurs;
        return false;
    }

    // Trouver l'employé
    int index = -1;
    for (int i = 0; i < employes.size(); ++i) {
        if (employes[i].id == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        qDebug() << "❌ Employé non trouvé ID:" << id;
        return false;
    }

    // Vérifier les doublons d'email (exclure l'employé actuel)
    for (const Employe &employe : employes) {
        if (employe.id != id && employe.email == nouvelEmploye.email) {
            qDebug() << "❌ Doublon d'email détecté avec un autre employé";
            return false;
        }
    }

    // Sauvegarder l'ancien employé pour rollback
    Employe ancienEmploye = employes[index];

    // Mettre à jour dans la liste locale
    employes[index] = nouvelEmploye;
    employes[index].id = id; // Garder le même ID

    // Mettre à jour dans la base de données
    if (mettreAJourEmployeDansBDD(id, nouvelEmploye)) {
        qDebug() << "✅ Employé modifié avec succès - ID:" << id;
        emit employeModifie(nouvelEmploye);
        return true;
    } else {
        // Rollback en cas d'échec
        employes[index] = ancienEmploye;
        qDebug() << "❌ Échec modification BDD";
        return false;
    }
}

bool EmployesManager::supprimerEmploye(int id)
{
    // Trouver l'employé
    int index = -1;
    Employe employeASupprimer;

    for (int i = 0; i < employes.size(); ++i) {
        if (employes[i].id == id) {
            index = i;
            employeASupprimer = employes[i];
            break;
        }
    }

    if (index == -1) {
        qDebug() << "❌ Employé non trouvé ID:" << id;
        return false;
    }

    // Empêcher la suppression de soi-même
    if (employeConnecte.id == id) {
        qDebug() << "❌ Impossible de supprimer l'employé connecté";
        return false;
    }

    // Supprimer de la base de données
    if (supprimerEmployeDeBDD(id)) {
        // Supprimer de la liste locale
        employes.removeAt(index);
        qDebug() << "✅ Employé supprimé avec succès - ID:" << id;
        emit employeSupprime(employeASupprimer);
        return true;
    } else {
        qDebug() << "❌ Échec suppression BDD";
        return false;
    }
}

Employe EmployesManager::rechercherEmploye(int id)
{
    for (const Employe &employe : employes) {
        if (employe.id == id) {
            return employe;
        }
    }
    return Employe(); // Retourne un employé vide si non trouvé
}

Employe EmployesManager::rechercherEmployeParEmail(const QString &email)
{
    QString emailCorrige = corrigerEmail(email);

    for (const Employe &employe : employes) {
        if (employe.email.compare(emailCorrige, Qt::CaseInsensitive) == 0) {
            return employe;
        }
    }
    return Employe();
}

QList<Employe> EmployesManager::rechercherEmployes(const QString &critere)
{
    QList<Employe> resultats;
    QString critereLower = critere.toLower();

    for (const Employe &employe : employes) {
        if (employe.nom.toLower().contains(critereLower) ||
            employe.role.toLower().contains(critereLower) ||
            employe.email.toLower().contains(critereLower) ||
            QString::number(employe.id).contains(critere)) {
            resultats.append(employe);
        }
    }

    return resultats;
}

QList<Employe> EmployesManager::getTousLesEmployes() const
{
    QList<Employe> result;

    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");  // ← CORRIGER ICI

    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ Connexion BDD non disponible dans getTousLesEmployes";
        return result;
    }

    QSqlQuery query(db);
    if (!query.prepare("SELECT ID_EMPLOYEE, NOM, ROLE, EMAIL, PASSWORD FROM EMPLOYES ORDER BY ID_EMPLOYEE")) {
        qDebug() << "❌ Erreur préparation requête employés:" << query.lastError().text();
        return result;
    }

    if (query.exec()) {
        while (query.next()) {
            if (!query.isValid()) continue;

            Employe e;
            e.id       = query.value(0).isValid() ? query.value(0).toInt() : 0;
            e.nom      = query.value(1).isValid() ? query.value(1).toString() : QString();
            e.role     = query.value(2).isValid() ? query.value(2).toString() : QString();
            e.email    = query.value(3).isValid() ? query.value(3).toString() : QString();
            e.password = query.value(4).isValid() ? query.value(4).toString() : QString();

            if (!e.nom.isEmpty()) {
                result.append(e);
            }
        }
        qDebug() << "✅" << result.size() << "employés chargés (sécurisé)";
    } else {
        qDebug() << "❌ Erreur exécution requête employés:" << query.lastError().text();
    }

    return result;
}

// ==================== VALIDATION ====================

bool EmployesManager::validerEmploye(const Employe &employe, QStringList &erreurs)
{
    erreurs.clear();

    // Validation du nom
    if (employe.nom.isEmpty()) {
        erreurs << "Le nom est obligatoire";
    } else if (employe.nom.length() < 2) {
        erreurs << "Le nom doit contenir au moins 2 caractères";
    } else if (!validerNom(employe.nom)) {
        erreurs << "Le nom contient des caractères invalides";
    }

    // Validation du rôle
    if (employe.role.isEmpty()) {
        erreurs << "Le rôle est obligatoire";
    } else if (employe.role.length() < 2) {
        erreurs << "Le rôle doit contenir au moins 2 caractères";
    } else if (!validerRole(employe.role)) {
        erreurs << "Le rôle contient des caractères invalides";
    }

    // Validation de l'email
    if (employe.email.isEmpty()) {
        erreurs << "L'email est obligatoire";
    } else if (!validerEmail(employe.email)) {
        erreurs << "Le format de l'email est invalide";
    }

    // Validation du mot de passe
    if (employe.password.isEmpty()) {
        erreurs << "Le mot de passe est obligatoire";
    } else if (!validerPassword(employe.password)) {
        erreurs << "Le mot de passe doit contenir au moins 3 caractères";
    }

    return erreurs.isEmpty();
}

bool EmployesManager::validerEmail(const QString &email)
{
    if (email.isEmpty()) return false;

    QRegularExpression regex("^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$");
    return regex.match(email.trimmed()).hasMatch();
}

bool EmployesManager::validerNom(const QString &nom)
{
    if (nom.isEmpty()) return false;

    // Autorise lettres, espaces, apostrophes et tirets
    QRegularExpression regex("^[a-zA-ZÀ-ÿ\\s'-]+$");
    return regex.match(nom).hasMatch() && nom.length() >= 2;
}

bool EmployesManager::validerRole(const QString &role)
{
    if (role.isEmpty()) return false;

    // Autorise lettres, espaces, apostrophes, tirets et chiffres
    QRegularExpression regex("^[a-zA-ZÀ-ÿ0-9\\s'-]+$");
    return regex.match(role).hasMatch() && role.length() >= 2;
}

bool EmployesManager::validerPassword(const QString &password)
{
    // Mot de passe doit avoir au moins 3 caractères
    return password.length() >= 3;
}

bool EmployesManager::validerID(const QString &id)
{
    if (id.isEmpty()) return false;

    bool ok;
    int idValue = id.toInt(&ok);

    return ok && idValue > 0;
}

QString EmployesManager::corrigerEmail(const QString &email)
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
    qDebug() << "🔧 Email employé corrigé:" << email << "->" << emailCorrige;
    return emailCorrige;
}

// ==================== VÉRIFICATIONS ====================

bool EmployesManager::employeExists(const QString &email)
{
    QString emailCorrige = corrigerEmail(email);

    for (const Employe &employe : employes) {
        if (employe.email == emailCorrige) {
            return true;
        }
    }
    return false;
}

bool EmployesManager::emailExists(const QString &email)
{
    return employeExists(email);
}

bool EmployesManager::idExists(int id)
{
    for (const Employe &employe : employes) {
        if (employe.id == id) {
            return true;
        }
    }
    return false;
}

// ==================== RECHERCHE ET FILTRAGE ====================

QList<Employe> EmployesManager::rechercherParNom(const QString &nom)
{
    QList<Employe> resultats;
    QString nomLower = nom.toLower();

    for (const Employe &employe : employes) {
        if (employe.nom.toLower().contains(nomLower)) {
            resultats.append(employe);
        }
    }

    return resultats;
}

QList<Employe> EmployesManager::filtrerParRole(const QString &role)
{
    QList<Employe> resultats;
    QString roleLower = role.toLower();

    for (const Employe &employe : employes) {
        if (employe.role.toLower().contains(roleLower)) {
            resultats.append(employe);
        }
    }

    return resultats;
}

QList<Employe> EmployesManager::rechercherParRole(const QString &role)
{
    QList<Employe> resultats;

    for (const Employe &employe : employes) {
        if (employe.role.compare(role, Qt::CaseInsensitive) == 0) {
            resultats.append(employe);
        }
    }

    return resultats;
}

// ==================== STATISTIQUES ====================

QMap<QString, int> EmployesManager::calculerStatsParRole() const
{
    QMap<QString, int> stats;

    for (const Employe &employe : employes) {
        stats[employe.role]++;
    }

    qDebug() << "📊 Stats par rôle calculées:" << stats;
    return stats;
}

int EmployesManager::getNombreEmployes() const
{
    return employes.size();
}

int EmployesManager::getNombreEmployesParRole(const QString &role) const
{
    int count = 0;
    for (const Employe &employe : employes) {
        if (employe.role.compare(role, Qt::CaseInsensitive) == 0) {
            count++;
        }
    }
    return count;
}

QList<QString> EmployesManager::getRolesUniques() const
{
    QList<QString> roles;

    for (const Employe &employe : employes) {
        if (!roles.contains(employe.role)) {
            roles.append(employe.role);
        }
    }

    return roles;
}

// ==================== BASE DE DONNÉES ====================

void EmployesManager::chargerEmployesDepuisBDD()
{
    employes.clear();

    // CORRECTION: Utiliser la bonne connexion
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");

    if (!db.isValid()) {
        qDebug() << "❌ Connexion BDD invalide pour les employés";
        return;
    }

    if (!db.isOpen()) {
        qDebug() << "❌ Base de données non ouverte pour le chargement des employés";
        return;
    }

    QSqlQuery query(db);  // IMPORTANT: Passer 'db' au constructeur

    // Utiliser le bon nom de table et de colonnes
    QString sql = "SELECT ID_EMPLOYEE, NOM, ROLE, EMAIL, PASSWORD FROM EMPLOYES ORDER BY ID_EMPLOYEE";

    if (query.exec(sql)) {
        int count = 0;
        while (query.next()) {
            Employe employe;
            employe.id       = query.value(0).toInt();
            employe.nom      = query.value(1).toString();
            employe.role     = query.value(2).toString();
            employe.email    = query.value(3).toString();
            employe.password = query.value(4).toString();

            employes.append(employe);
            count++;
        }
        qDebug() << "✅" << count << "employés chargés depuis la base";
    } else {
        qDebug() << "❌ Erreur chargement employés:" << query.lastError().text();
        qDebug() << "   Requête SQL:" << sql;
    }
}

bool EmployesManager::sauvegarderEmployeDansBDD(const Employe &employe)
{
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");  // ← CORRIGER ICI

    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ BDD non ouverte pour sauvegarde employé";
        return false;
    }

    if (!db.transaction()) {
        qDebug() << "❌ Transaction impossible";
        return false;
    }

    QSqlQuery query(db);
    query.prepare("INSERT INTO EMPLOYES (NOM, ROLE, EMAIL, PASSWORD) VALUES (:nom, :role, :email, :password)");
    query.bindValue(":nom", employe.nom);
    query.bindValue(":role", employe.role);
    query.bindValue(":email", employe.email);
    query.bindValue(":password", employe.password);

    if (!query.exec()) {
        qDebug() << "❌ ERREUR INSERTION EMPLOYÉ:" << query.lastError().text();
        db.rollback();
        return false;
    }

    if (!db.commit()) {
        qDebug() << "❌ ERREUR COMMIT:" << db.lastError().text();
        db.rollback();
        return false;
    }

    qDebug() << "✅ Employé ajouté avec succès";
    return true;
}

bool EmployesManager::mettreAJourEmployeDansBDD(int employeId, const Employe &employe)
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
    query.prepare("UPDATE EMPLOYES SET NOM = :nom, ROLE = :role, EMAIL = :email, PASSWORD = :password WHERE ID_EMPLOYEE = :id");
    query.bindValue(":nom", employe.nom);
    query.bindValue(":role", employe.role);
    query.bindValue(":email", employe.email);
    query.bindValue(":password", employe.password);
    query.bindValue(":id", employeId);

    qDebug() << "📝 Exécution UPDATE employé ID:" << employeId;

    if (query.exec()) {
        if (db.commit()) {
            qDebug() << "✅ Employé modifié avec succès - ID:" << employeId;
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

bool EmployesManager::supprimerEmployeDeBDD(int employeId)
{
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");  // ← CORRIGER ICI

    if (!db.isOpen()) {
        qDebug() << "❌ Base de données non ouverte pour la suppression";
        return false;
    }

    QSqlQuery query(db);
    query.prepare("DELETE FROM EMPLOYES WHERE ID_EMPLOYEE = :id");
    query.bindValue(":id", employeId);

    qDebug() << "🗑️ Exécution DELETE employé ID:" << employeId;

    if (query.exec()) {
        qDebug() << "✅ Employé supprimé de la base de données - ID:" << employeId;
        return true;
    } else {
        qDebug() << "❌ ERREUR DELETE:" << query.lastError().text();
        return false;
    }
}

int EmployesManager::getProchainID() const
{
    int maxId = 0;
    for (const Employe &employe : employes) {
        if (employe.id > maxId) {
            maxId = employe.id;
        }
    }
    return maxId + 1;
}

// ==================== UTILITAIRES ====================

void EmployesManager::rafraichirDonnees()
{
    chargerEmployesDepuisBDD();
    qDebug() << "🔄 Données employés rafraîchies -" << employes.size() << "employés";
    emit donneesRafraichies();
}

QList<Employe> EmployesManager::trierParNom(bool croissant)
{
    QList<Employe> employesTries = employes;

    std::sort(employesTries.begin(), employesTries.end(),
              [croissant](const Employe &a, const Employe &b) {
                  if (croissant) {
                      return a.nom.toLower() < b.nom.toLower();
                  } else {
                      return a.nom.toLower() > b.nom.toLower();
                  }
              });

    return employesTries;
}

QList<Employe> EmployesManager::trierParID(bool croissant)
{
    QList<Employe> employesTries = employes;

    std::sort(employesTries.begin(), employesTries.end(),
              [croissant](const Employe &a, const Employe &b) {
                  if (croissant) {
                      return a.id < b.id;
                  } else {
                      return a.id > b.id;
                  }
              });

    return employesTries;
}

QList<Employe> EmployesManager::trierParRole(bool croissant)
{
    QList<Employe> employesTries = employes;

    std::sort(employesTries.begin(), employesTries.end(),
              [croissant](const Employe &a, const Employe &b) {
                  if (croissant) {
                      return a.role.toLower() < b.role.toLower();
                  } else {
                      return a.role.toLower() > b.role.toLower();
                  }
              });

    return employesTries;
}

// ==================== AUTHENTIFICATION ====================

bool EmployesManager::authentifierEmploye(const QString &email, const QString &password)
{
    QString emailCorrige = corrigerEmail(email);

    for (const Employe &employe : employes) {
        if (employe.email == emailCorrige && employe.password == password) {
            employeConnecte = employe;
            qDebug() << "✅ Authentification réussie pour:" << employe.nom;
            emit authentificationReussie(employe);
            return true;
        }
    }

    qDebug() << "❌ Authentification échouée pour:" << email;
    emit authentificationEchouee();
    return false;
}

Employe EmployesManager::getEmployeConnecte() const
{
    return employeConnecte;
}

// ==================== EXPORT ====================

QString EmployesManager::genererRapportHTML() const
{
    QString html;

    html += "<html><head><title>Rapport Employés</title>";
    html += "<style>";
    html += "body { font-family: Arial, sans-serif; margin: 20px; }";
    html += "h1 { color: #2c3e50; }";
    html += "table { width: 100%; border-collapse: collapse; margin: 20px 0; }";
    html += "th, td { border: 1px solid #ddd; padding: 12px; text-align: left; }";
    html += "th { background-color: #3498db; color: white; }";
    html += "tr:nth-child(even) { background-color: #f2f2f2; }";
    html += ".stats { background-color: #ecf0f1; padding: 15px; border-radius: 5px; }";
    html += ".role-admin { background-color: #e74c3c; color: white; }";
    html += ".role-rh { background-color: #3498db; color: white; }";
    html += ".role-reparateur { background-color: #2ecc71; color: white; }";
    html += "</style></head><body>";

    html += "<h1>👥 Rapport des Employés</h1>";
    html += QString("<p>Généré le: %1</p>").arg(QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"));

    // Statistiques
    QMap<QString, int> stats = calculerStatsParRole();
    html += "<div class='stats'>";
    html += "<h3>📈 Statistiques</h3>";
    html += QString("<p><strong>Total employés:</strong> %1</p>").arg(employes.size());

    for (auto it = stats.begin(); it != stats.end(); ++it) {
        html += QString("<p><strong>%1:</strong> %2</p>").arg(it.key()).arg(it.value());
    }
    html += "</div>";

    // Tableau des employés
    html += "<h3>👤 Liste des Employés</h3>";
    html += "<table>";
    html += "<tr><th>ID</th><th>Nom</th><th>Rôle</th><th>Email</th></tr>";

    for (const Employe &employe : employes) {
        QString roleClass;
        if (employe.role.contains("Admin", Qt::CaseInsensitive)) roleClass = "role-admin";
        else if (employe.role.contains("RH", Qt::CaseInsensitive)) roleClass = "role-rh";
        else if (employe.role.contains("Réparateur", Qt::CaseInsensitive)) roleClass = "role-reparateur";

        html += QString("<tr><td>%1</td><td>%2</td><td class='%3'>%4</td><td>%5</td></tr>")
                    .arg(employe.id)
                    .arg(employe.nom)
                    .arg(roleClass)
                    .arg(employe.role)
                    .arg(employe.email);
    }

    html += "</table>";
    html += "</body></html>";

    return html;
}

QString EmployesManager::genererRapportTexte() const
{
    QString rapport;

    rapport += "👥 RAPPORT DES EMPLOYÉS\n";
    rapport += "======================\n\n";
    rapport += QString("Généré le: %1\n\n").arg(QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"));

    // Statistiques
    QMap<QString, int> stats = calculerStatsParRole();
    rapport += "📈 STATISTIQUES\n";
    rapport += QString("Total employés: %1\n").arg(employes.size());

    for (auto it = stats.begin(); it != stats.end(); ++it) {
        rapport += QString("%1: %2\n").arg(it.key()).arg(it.value());
    }
    rapport += "\n";

    // Liste des employés
    rapport += "👤 LISTE DES EMPLOYÉS\n";
    rapport += "====================\n";

    for (const Employe &employe : employes) {
        rapport += QString("ID: %1 | Nom: %2 | Rôle: %3 | Email: %4\n")
                       .arg(employe.id)
                       .arg(employe.nom)
                       .arg(employe.role)
                       .arg(employe.email);
    }

    return rapport;
}
