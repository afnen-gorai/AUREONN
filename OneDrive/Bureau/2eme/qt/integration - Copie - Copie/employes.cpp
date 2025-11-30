#include "employes.h"
#include "ui_client.h"
#include "connection.h"
#include <QMessageBox>
#include <QDateTime>
#include <QDebug>
#include <QTextEdit>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QTabWidget>
#include <QTableView>
#include <QHeaderView>
#include <QRegularExpression>
#include <QIntValidator>
#include <QThread>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    qDebug() << "Application starting...";

    // Initialiser la liste des employés
    employes = QList<Employe>();

    // Connexions des boutons de navigation
    connect(ui->employer, &QPushButton::clicked, this, &MainWindow::onEmployeClicked);

    // Connexions Employés
    connect(ui->ajouter_employer_2, &QPushButton::clicked, this, &MainWindow::onAjouterEmployeClicked);
    connect(ui->rechercher_employer_2, &QPushButton::clicked, this, &MainWindow::onSearchEmployeClicked);
    connect(ui->ajouter_employer_3, &QPushButton::clicked, this, &MainWindow::onModifierEmployeClicked);
    connect(ui->supprimer_employer_2, &QPushButton::clicked, this, &MainWindow::onSupprimerEmployeClicked);
    connect(ui->actualiser_employer_2, &QPushButton::clicked, this, &MainWindow::onRefreshEmployeClicked);

    // Configuration de l'interface
    ui->employer_2->setEnabled(true);
    ui->employer_2->setVisible(true);

    // Initialiser les validateurs de saisie
    initialiserControlesSaisieEmploye();

    // APPLIQUER LE STYLE
    appliquerStyleModerne();

    // BOUTON TEST FORCAGE AFFICHAGE
    QPushButton *testButton = new QPushButton("FORCER AFFICHAGE", this);
    testButton->setGeometry(10, 10, 150, 30);
    connect(testButton, &QPushButton::clicked, this, &MainWindow::forcerAffichageEmployes);

    // Initialiser la base de données
    initDatabase();

    qDebug() << "Application started successfully";
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ==================== MÉTHODES DE DÉBOGAGE ====================

void MainWindow::debugEmployes()
{
    qDebug() << "=== DEBUG EMPLOYÉS ===";
    qDebug() << "Nombre d'employés en mémoire:" << employes.size();

    for (const Employe &employe : employes) {
        qDebug() << "Employé - ID:" << employe.id
                 << "Nom:" << employe.nom
                 << "Rôle:" << employe.role
                 << "Email:" << employe.email;
    }
    qDebug() << "=== FIN DEBUG ===";
}

void MainWindow::diagnostiquerBaseDonnees()
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);

    qDebug() << "=== DIAGNOSTIC BASE DE DONNÉES ===";

    // 1. Vérifier l'utilisateur connecté
    if (query.exec("SELECT USER FROM DUAL")) {
        if (query.next()) {
            qDebug() << "👤 Utilisateur connecté:" << query.value(0).toString();
        }
    }

    // 2. Vérifier toutes les tables EMPLOYES
    if (query.exec("SELECT OWNER, TABLE_NAME FROM ALL_TABLES WHERE TABLE_NAME = 'EMPLOYES' ORDER BY OWNER")) {
        qDebug() << "📋 Tables EMPLOYES trouvées:";
        while (query.next()) {
            QString owner = query.value(0).toString();
            QString tableName = query.value(1).toString();
            qDebug() << "   - Schéma:" << owner << "Table:" << tableName;
        }
    }

    // 3. Compter dans chaque schéma
    if (query.exec("SELECT OWNER FROM ALL_TABLES WHERE TABLE_NAME = 'EMPLOYES'")) {
        while (query.next()) {
            QString owner = query.value(0).toString();
            QSqlQuery countQuery(db);
            QString countSql = QString("SELECT COUNT(*) FROM %1.EMPLOYES").arg(owner);
            if (countQuery.exec(countSql) && countQuery.next()) {
                int count = countQuery.value(0).toInt();
                qDebug() << "   📊 Schéma" << owner << ":" << count << "employés";
            }
        }
    }

    qDebug() << "=== FIN DIAGNOSTIC ===";
}

void MainWindow::forcerAffichageEmployes()
{
    qDebug() << "=== FORCAGE AFFICHAGE EMPLOYÉS ===";

    QSqlDatabase db = QSqlDatabase::database();

    // Méthode 1: COMMIT explicite
    QSqlQuery commitQuery(db);
    commitQuery.exec("COMMIT");

    // Méthode 2: Lecture avec isolation
    QSqlQuery query(db);
    query.setForwardOnly(false);

    // Essayer différentes méthodes de lecture
    QStringList methodes = {
        "SELECT ID_EMPLOYEE, NOM, ROLE, EMAIL, PASSWORD FROM system.EMPLOYES",
        "SELECT ID_EMPLOYEE, NOM, ROLE, EMAIL, PASSWORD FROM system.EMPLOYES WHERE ID_EMPLOYEE IS NOT NULL"
    };

    for (const QString &sql : methodes) {
        qDebug() << "🔍 Méthode:" << sql;

        if (query.exec(sql)) {
            int count = 0;
            while (query.next()) {
                int id = query.value(0).toInt();
                QString nom = query.value(1).toString();
                qDebug() << "   ✅ ID:" << id << "Nom:" << nom;
                count++;
            }
            qDebug() << "   📊 Total:" << count << "employés";

            if (count > 0) {
                qDebug() << "🎉 SUCCÈS: Employés visibles!";
                loadEmployesFromDB(); // Recharger normalement
                return;
            }
        }
    }

    qDebug() << "❌ Aucune méthode n'a fonctionné correctement";
}

// ==================== CONTRÔLES DE SAISIE EMPLOYÉS ====================

void MainWindow::initialiserControlesSaisieEmploye()
{
    qDebug() << "=== INITIALISATION CONTROLES DE SAISIE EMPLOYES ===";

    // Validateur pour le nom (lettres, espaces, apostrophes, tirets)
    QRegularExpressionValidator *nomValidator = new QRegularExpressionValidator(
        QRegularExpression("^[A-Za-zÀ-ÿ][A-Za-zÀ-ÿ' -]{0,48}[A-Za-zÀ-ÿ]?$"), this);
    ui->nom_employer_2->setValidator(nomValidator);
    ui->new_nom_employer_2->setValidator(nomValidator);

    // Validateur pour le rôle
    QRegularExpressionValidator *roleValidator = new QRegularExpressionValidator(
        QRegularExpression("^[A-Za-zÀ-ÿ][A-Za-zÀ-ÿ' -]{0,48}[A-Za-zÀ-ÿ]?$"), this);
    ui->role_employer_2->setValidator(roleValidator);
    ui->new_role_employer_2->setValidator(roleValidator);

    // Validateur pour l'email
    QRegularExpressionValidator *emailValidator = new QRegularExpressionValidator(
        QRegularExpression("^[a-zA-Z0-9._%+-]*@?[a-zA-Z0-9.-]*\\.[a-zA-Z]*$"), this);
    ui->email_employer_2->setValidator(emailValidator);
    ui->new_email_employer_2->setValidator(emailValidator);

    // Validateur pour les IDs (chiffres seulement)
    QRegularExpressionValidator *idValidator = new QRegularExpressionValidator(
        QRegularExpression("^[0-9]*$"), this);
    ui->recherche_id_employer_2->setValidator(idValidator);
    ui->supp_id_employer_2->setValidator(idValidator);

    // Placeholders avec instructions
    ui->nom_employer_2->setPlaceholderText("Ex: Mohamed Ben Ali (lettres et espaces seulement)");
    ui->role_employer_2->setPlaceholderText("Ex: Réparateur, Administrateur");
    ui->email_employer_2->setPlaceholderText("Ex: email@exemple.com");
    ui->password_employer_2->setPlaceholderText("Mot de passe (minimum 3 caractères)");
    ui->new_password_employer_2->setPlaceholderText("Nouveau mot de passe");
    ui->recherche_id_employer_2->setPlaceholderText("ID numérique à rechercher");
    ui->supp_id_employer_2->setPlaceholderText("ID numérique à supprimer");

    qDebug() << "✅ Contrôles de saisie employés initialisés";
}

// ==================== VALIDATEURS GÉNÉRAUX ====================

bool MainWindow::validerEmail(const QString &email)
{
    QRegularExpression regex("^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$");
    return regex.match(email).hasMatch();
}

bool MainWindow::validerNom(const QString &nom)
{
    QRegularExpression regex("^[A-Za-zÀ-ÿ][A-Za-zÀ-ÿ' -]{1,48}[A-Za-zÀ-ÿ]$");
    return regex.match(nom).hasMatch();
}

bool MainWindow::validerPassword(const QString &password)
{
    return password.length() >= 3;
}

bool MainWindow::validerID(const QString &id)
{
    bool ok;
    int idValue = id.toInt(&ok);
    return ok && idValue > 0;
}

bool MainWindow::validerRole(const QString &role)
{
    return role.length() >= 2 && role.length() <= 50;
}

bool MainWindow::validerTelephone(const QString &telephone)
{
    QRegularExpression regex("^[0-9]{8,15}$");
    return regex.match(telephone).hasMatch();
}

// ==================== VALIDATION DU FORMULAIRE EMPLOYÉ ====================

bool MainWindow::validerFormulaireAjoutEmploye(QStringList &erreurs)
{
    QString nom = ui->nom_employer_2->text().trimmed();
    QString role = ui->role_employer_2->text().trimmed();
    QString email = ui->email_employer_2->text().trimmed().toLower();
    QString password = ui->password_employer_2->text().trimmed();

    // Validation du nom
    if (nom.isEmpty()) {
        erreurs << "Le nom est obligatoire";
    } else if (nom.length() < 2) {
        erreurs << "Le nom doit contenir au moins 2 caractères";
    } else if (!validerNom(nom)) {
        erreurs << "Le nom contient des caractères invalides (uniquement lettres, espaces, apostrophes et tirets)";
    }

    // Validation du rôle
    if (role.isEmpty()) {
        erreurs << "Le rôle est obligatoire";
    } else if (role.length() < 2) {
        erreurs << "Le rôle doit contenir au moins 2 caractères";
    } else if (!validerRole(role)) {
        erreurs << "Le rôle contient des caractères invalides";
    }

    // Validation de l'email
    if (email.isEmpty()) {
        erreurs << "L'email est obligatoire";
    } else if (!validerEmail(email)) {
        erreurs << "Le format de l'email est invalide (ex: nom@domaine.com)";
    }

    // Validation du mot de passe
    if (password.isEmpty()) {
        erreurs << "Le mot de passe est obligatoire";
    } else if (!validerPassword(password)) {
        erreurs << "Le mot de passe doit contenir au moins 3 caractères";
    }

    return erreurs.isEmpty();
}

// ==================== NAVIGATION ====================

void MainWindow::onEmployeClicked()
{
    ui->employer_2->setVisible(true);
    ui->employer_2->setCurrentIndex(2); // Forcer l'onglet "afficher"
    actualiserAffichageEmploye();
}

// ==================== MÉTHODES EMPLOYÉS ====================

void MainWindow::onAjouterEmployeClicked()
{
    QString nom = ui->nom_employer_2->text().trimmed();
    QString role = ui->role_employer_2->text().trimmed();
    QString email = ui->email_employer_2->text().trimmed().toLower();
    QString password = ui->password_employer_2->text().trimmed();

    qDebug() << "=== TENTATIVE AJOUT EMPLOYÉ ===";
    qDebug() << "Champs saisis:" << nom << role << email << password;

    QStringList erreurs;
    if (!validerFormulaireAjoutEmploye(erreurs)) {
        QString messageErreur = "Veuillez corriger les erreurs suivantes:\n\n• " + erreurs.join("\n• ");
        QMessageBox::warning(this, "Erreur de validation", messageErreur);
        return;
    }

    if (employeExistsInDB(email)) {
        QMessageBox::warning(this, "Erreur", "Un employé avec cet email existe déjà dans la base!");
        return;
    }

    Employe newEmploye(nom, role, email, password);
    saveEmployeToDB(newEmploye);
    viderChampsAjoutEmploye();

    qDebug() << "=== FIN AJOUT EMPLOYÉ ===";
}

void MainWindow::onSearchEmployeClicked()
{
    QString searchText = ui->recherche_id_employer_2->text().trimmed();

    if (searchText.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un ID!");
        ui->recherche_id_employer_2->setFocus();
        return;
    }

    if (!validerID(searchText)) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un ID valide (nombre positif)!");
        ui->recherche_id_employer_2->setFocus();
        return;
    }

    bool isNumeric;
    int searchId = searchText.toInt(&isNumeric);
    bool found = false;

    for (const Employe &employe : employes) {
        if (employe.id == searchId) {
            // AFFICHER SEULEMENT LES CHAMPS MODIFIABLES (pas l'ID)
            ui->new_nom_employer_2->setText(employe.nom);
            ui->new_role_employer_2->setText(employe.role);
            ui->new_email_employer_2->setText(employe.email);
            ui->new_password_employer_2->setText(employe.password);
            found = true;
            qDebug() << "🔍 Employé trouvé par ID:" << searchId;
            break;
        }
    }

    if (!found) {
        QMessageBox::information(this, "Recherche", QString("Aucun employé trouvé avec l'ID: %1").arg(searchId));
        viderChampsModificationEmploye();
        ui->recherche_id_employer_2->setFocus();
    }
}

void MainWindow::onModifierEmployeClicked()
{
    QString searchText = ui->recherche_id_employer_2->text().trimmed();
    QString newNom = ui->new_nom_employer_2->text().trimmed();
    QString newRole = ui->new_role_employer_2->text().trimmed();
    QString newEmail = ui->new_email_employer_2->text().trimmed().toLower();
    QString newPassword = ui->new_password_employer_2->text().trimmed();

    if (searchText.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez d'abord rechercher un employé!");
        ui->recherche_id_employer_2->setFocus();
        return;
    }

    if (!validerID(searchText)) {
        QMessageBox::warning(this, "Erreur", "ID invalide!");
        ui->recherche_id_employer_2->setFocus();
        return;
    }

    bool isNumeric;
    int employeId = searchText.toInt(&isNumeric);

    QStringList erreurs;

    // Validation du nouveau nom
    if (newNom.isEmpty()) {
        erreurs << "Le nom est obligatoire";
    } else if (newNom.length() < 2) {
        erreurs << "Le nom doit contenir au moins 2 caractères";
    } else if (!validerNom(newNom)) {
        erreurs << "Le nom contient des caractères invalides (uniquement lettres, espaces, apostrophes et tirets)";
    }

    // Validation du nouveau rôle
    if (newRole.isEmpty()) {
        erreurs << "Le rôle est obligatoire";
    } else if (newRole.length() < 2) {
        erreurs << "Le rôle doit contenir au moins 2 caractères";
    } else if (!validerRole(newRole)) {
        erreurs << "Le rôle contient des caractères invalides";
    }

    // Validation du nouvel email
    if (newEmail.isEmpty()) {
        erreurs << "L'email est obligatoire";
    } else if (!validerEmail(newEmail)) {
        erreurs << "Le format de l'email est invalide (ex: nom@domaine.com)";
    }

    // Validation du nouveau mot de passe
    if (newPassword.isEmpty()) {
        erreurs << "Le mot de passe est obligatoire";
    } else if (!validerPassword(newPassword)) {
        erreurs << "Le mot de passe doit contenir au moins 3 caractères";
    }

    if (!erreurs.isEmpty()) {
        QString messageErreur = "Veuillez corriger les erreurs suivantes:\n\n• " + erreurs.join("\n• ");
        QMessageBox::warning(this, "Erreur de validation", messageErreur);
        return;
    }

    // Vérifier si l'email existe déjà pour un autre employé
    for (const Employe &employe : employes) {
        if (employe.email == newEmail && employe.id != employeId) {
            QMessageBox::warning(this, "Erreur", "Un autre employé utilise déjà cet email!");
            return;
        }
    }

    Employe updatedEmploye(newNom, newRole, newEmail, newPassword);
    updateEmployeInDB(employeId, updatedEmploye);

    // VIDER TOUS LES CHAMPS APRÈS MODIFICATION
    viderChampsModificationEmploye();
}

void MainWindow::onSupprimerEmployeClicked()
{
    QString deleteText = ui->supp_id_employer_2->text().trimmed();

    if (deleteText.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un ID!");
        ui->supp_id_employer_2->setFocus();
        return;
    }

    if (!validerID(deleteText)) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un ID valide (nombre positif)!");
        ui->supp_id_employer_2->setFocus();
        return;
    }

    bool isNumeric;
    int deleteId = deleteText.toInt(&isNumeric);

    // Rechercher l'employé
    Employe employeToDelete;
    bool found = false;

    for (const Employe &employe : employes) {
        if (employe.id == deleteId) {
            employeToDelete = employe;
            found = true;
            break;
        }
    }

    if (!found) {
        QMessageBox::warning(this, "Erreur", QString("Aucun employé trouvé avec l'ID: %1").arg(deleteId));
        ui->supp_id_employer_2->setFocus();
        return;
    }

    // Confirmation de suppression
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Confirmation de suppression",
                                  QString("Êtes-vous sûr de vouloir supprimer l'employé:\n\n"
                                          "• ID: %1\n"
                                          "• Nom: %2\n"
                                          "• Rôle: %3\n"
                                          "• Email: %4\n\n"
                                          "⚠️ Cette action est irréversible!")
                                      .arg(employeToDelete.id)
                                      .arg(employeToDelete.nom)
                                      .arg(employeToDelete.role)
                                      .arg(employeToDelete.email),
                                  QMessageBox::Yes | QMessageBox::No,
                                  QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        deleteEmployeFromDB(deleteId);
        ui->supp_id_employer_2->clear();
        QMessageBox::information(this, "Succès", "Employé supprimé avec succès!");
    }
}

void MainWindow::onRefreshEmployeClicked()
{
    loadEmployesFromDB();
    QMessageBox::information(this, "Actualisation", "Liste des employés actualisée!");
}

// ==================== NETTOYAGE DES CHAMPS ====================

void MainWindow::viderChampsAjoutEmploye()
{
    // NE PAS EFFACER L'ID - IL EST GÉRÉ AUTOMATIQUEMENT PAR ORACLE
    ui->nom_employer_2->clear();
    ui->role_employer_2->clear();
    ui->email_employer_2->clear();
    ui->password_employer_2->clear();
    ui->nom_employer_2->setFocus();
}

void MainWindow::viderChampsModificationEmploye()
{
    ui->new_nom_employer_2->clear();
    ui->new_role_employer_2->clear();
    ui->new_email_employer_2->clear();
    ui->new_password_employer_2->clear();
    ui->recherche_id_employer_2->clear();  // VIDER aussi l'ID de recherche
    ui->recherche_id_employer_2->setFocus();
}

// ==================== CONNEXION ORACLE ====================

bool MainWindow::connectToOracle()
{
    if (QSqlDatabase::contains("oracle_connection")) {
        QSqlDatabase::removeDatabase("oracle_connection");
        qDebug() << "🔄 Ancienne connexion fermée";
    }

    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC", "oracle_connection");

    // Utiliser SYSTEM
    QString connectionString = "DRIVER={Oracle in XE};DBQ=XE;UID=system;PWD=hedi1234;";
    db.setDatabaseName(connectionString);

    if (db.open()) {
        qDebug() << "✅ Connexion Oracle réussie avec SYSTEM!";

        // Tester l'accès à system.EMPLOYES
        QSqlQuery testQuery(db);
        if (testQuery.exec("SELECT COUNT(*) FROM system.EMPLOYES")) {
            if (testQuery.next()) {
                int count = testQuery.value(0).toInt();
                qDebug() << "👥 Nombre d'employés dans system.EMPLOYES:" << count;
            }
        }

        return true;
    } else {
        qDebug() << "❌ Échec connexion Oracle:" << db.lastError().text();
        return false;
    }
}

void MainWindow::initDatabase()
{
    qDebug() << "=== INITIALISATION BASE DE DONNEES ===";

    Connection conn;
    if (conn.createconnect()) {
        qDebug() << "✅ Connexion établie via classe Connection";

        // Charger les données employés
        loadEmployesFromDB();

        qDebug() << "✅ Base de données initialisée avec succès";
    } else {
        qDebug() << "❌ Échec connexion via classe Connection";
        QMessageBox::warning(this, "Mode Hors Ligne",
                             "Impossible de se connecter à Oracle. Le mode hors ligne sera utilisé.");
    }
}

bool MainWindow::testConnection()
{
    QSqlDatabase db = QSqlDatabase::database("oracle_connection");

    if (!db.isOpen()) {
        qDebug() << "⚠️ Connexion fermée - tentative de réouverture";
        if (!connectToOracle()) {
            qDebug() << "❌ Réouverture impossible";
            return false;
        }
        db = QSqlDatabase::database("oracle_connection");
    }

    QSqlQuery query(db);
    query.setForwardOnly(true);

    if (query.exec("SELECT 1 FROM DUAL")) {
        if (query.next()) {
            qDebug() << "✅ Test connexion réussi";
            return true;
        }
    }
    return false;
}

// ==================== MÉTHODES CRUD EMPLOYÉS ====================

void MainWindow::loadEmployesFromDB()
{
    qDebug() << "=== DÉBUT CHARGEMENT EMPLOYÉS ===";

    employes.clear();
    QSqlDatabase db = QSqlDatabase::database();

    if (!db.isOpen()) {
        qDebug() << "❌ Base de données non ouverte";
        QMessageBox::warning(this, "Erreur", "Connexion à la base de données perdue");
        return;
    }

    // FORCER LE COMMIT AVANT LA LECTURE
    QSqlQuery commitQuery(db);
    if (!commitQuery.exec("COMMIT")) {
        qDebug() << "⚠️ Impossible de faire COMMIT:" << commitQuery.lastError().text();
    }

    // REQUÊTE AVEC SCHÉMA EXPLICITE
    QString sql = "SELECT ID_EMPLOYEE, NOM, ROLE, EMAIL, PASSWORD FROM system.EMPLOYES ORDER BY ID_EMPLOYEE";
    qDebug() << "🔍 Requête SQL:" << sql;

    QSqlQuery query(db);
    query.setForwardOnly(false); // Important pour pouvoir naviguer librement

    if (query.exec(sql)) {
        qDebug() << "✅ Requête employés réussie!";

        int count = 0;
        bool hasData = false;

        while (query.next()) {
            int id = query.value(0).toInt();
            QString nom = query.value(1).toString();
            QString role = query.value(2).toString();
            QString email = query.value(3).toString();
            QString password = query.value(4).toString();

            // VÉRIFIER SI LES DONNÉES SONT VALIDES
            if (id > 0 && !nom.isEmpty()) {
                qDebug() << "📥 Employé VALIDE - ID:" << id
                         << "Nom:" << nom
                         << "Role:" << role
                         << "Email:" << email;

                Employe employe(id, nom, role, email, password);
                employes.append(employe);
                count++;
                hasData = true;
            } else {
                qDebug() << "⚠️  Employé INVALIDE - ID:" << id << "Nom:" << nom;
            }
        }

        qDebug() << "🎉" << count << "employés VALIDES chargés depuis system.EMPLOYES!";

        if (!hasData) {
            qDebug() << "🔍 Aucune donnée valide trouvée. Test alternatif...";

            // TEST ALTERNATIF : Compter d'abord
            QSqlQuery countQuery(db);
            if (countQuery.exec("SELECT COUNT(*) FROM system.EMPLOYES") && countQuery.next()) {
                int totalCount = countQuery.value(0).toInt();
                qDebug() << "📊 Nombre total d'employés dans la table:" << totalCount;

                if (totalCount > 0) {
                    qDebug() << "🚨 PROBLÈME: La table contient" << totalCount << "employés mais Qt n'en lit que" << count;
                }
            }
        }

        // FORCER L'AFFICHAGE MÊME SI 0 EMPLOYÉS
        actualiserAffichageEmploye();

    } else {
        qDebug() << "❌ Échec chargement employés:" << query.lastError().text();
        QMessageBox::critical(this, "Erreur de chargement",
                              QString("Impossible de charger les employés.\n\nErreur: %1").arg(query.lastError().text()));
    }

    qDebug() << "=== FIN CHARGEMENT EMPLOYÉS ===";
}

void MainWindow::actualiserAffichageEmploye()
{
    qDebug() << "=== ACTUALISATION AFFICHAGE EMPLOYÉS ===";
    qDebug() << "Nombre d'employés à afficher:" << employes.size();

    // FORCER LA CRÉATION D'UN NOUVEAU MODÈLE
    QStandardItemModel *modelEmploye = new QStandardItemModel(this);
    modelEmploye->setColumnCount(5);
    modelEmploye->setHorizontalHeaderLabels({"ID", "Nom", "Rôle", "Email", "Password"});

    // Remplir le modèle
    for (const Employe &employe : employes) {
        QList<QStandardItem*> rowItems;
        rowItems << new QStandardItem(QString::number(employe.id));
        rowItems << new QStandardItem(employe.nom);
        rowItems << new QStandardItem(employe.role);
        rowItems << new QStandardItem(employe.email);
        rowItems << new QStandardItem(employe.password);
        modelEmploye->appendRow(rowItems);
    }

    QTableView *tableView = ui->tableview_employe_2;

    // SUPPRIMER L'ANCIEN MODÈLE
    if (tableView->model()) {
        delete tableView->model();
    }

    // APPLIQUER LE NOUVEAU MODÈLE
    tableView->setModel(modelEmploye);

    // FORCER LE REDIMENSIONNEMENT
    tableView->resizeColumnsToContents();
    tableView->horizontalHeader()->setStretchLastSection(true);

    // FORCER LA MISE À JOUR VISUELLE
    tableView->update();
    tableView->repaint();
    tableView->viewport()->update();

    qDebug() << "✅ Tableau employés actualisé - Lignes:" << modelEmploye->rowCount();

    // VÉRIFIER QUE LE TABLEAU EST BIEN AFFICHÉ
    if (tableView->isVisible()) {
        qDebug() << "👀 Tableau visible dans l'interface";
    } else {
        qDebug() << "⚠️  Tableau non visible!";
    }
}

void MainWindow::saveEmployeToDB(const Employe &employe)
{
    qDebug() << "=== TENTATIVE SAUVEGARDE EMPLOYÉ DANS ORACLE ===";

    if (!testConnection()) {
        qDebug() << "❌ Connexion non disponible pour la sauvegarde";
        QMessageBox::critical(this, "Erreur", "Connexion à la base de données perdue!");
        return;
    }

    QSqlDatabase db = QSqlDatabase::database();

    if (!db.transaction()) {
        qDebug() << "❌ Impossible de démarrer la transaction";
        QMessageBox::critical(this, "Erreur", "Impossible de démarrer la transaction!");
        return;
    }

    QSqlQuery query(db);
    query.setForwardOnly(true);

    // UTILISER UNIQUEMENT LA SÉQUENCE - IGNORER L'ID SAISI
    QString sql = "INSERT INTO system.EMPLOYES (ID_EMPLOYEE, NOM, ROLE, EMAIL, PASSWORD) "
                  "VALUES (system.seq_employes.NEXTVAL, :nom, :role, :email, :password)";
    query.prepare(sql);
    query.bindValue(":nom", employe.nom);
    query.bindValue(":role", employe.role);
    query.bindValue(":email", employe.email);
    query.bindValue(":password", employe.password);

    qDebug() << "📝 Exécution de la requête INSERT avec ID automatique...";
    qDebug() << "Données:" << employe.nom << employe.role << employe.email << employe.password;

    if (query.exec()) {
        if (db.commit()) {
            qDebug() << "✅✅✅ COMMIT RÉUSSI - Employé sauvegardé dans system.EMPLOYES!";

            // Récupérer l'ID généré automatiquement
            QSqlQuery idQuery(db);
            idQuery.setForwardOnly(true);

            if (idQuery.exec("SELECT system.seq_employes.CURRVAL FROM DUAL") && idQuery.next()) {
                int newId = idQuery.value(0).toInt();
                qDebug() << "🆕 ID généré automatiquement:" << newId;

                QMessageBox::information(this, "Succès",
                                         QString("Employé ajouté avec succès!\nID généré automatiquement: %1").arg(newId));
            } else {
                QMessageBox::information(this, "Succès", "Employé ajouté avec succès (ID généré automatiquement)!");
            }

            // FORCER LE RECHARGEMENT ET L'AFFICHAGE
            loadEmployesFromDB();
            viderChampsAjoutEmploye();

        } else {
            qDebug() << "❌ ERREUR COMMIT:" << db.lastError().text();
            db.rollback();
            QMessageBox::critical(this, "Erreur",
                                  "Erreur lors de la sauvegarde: " + db.lastError().text());
        }
    } else {
        qDebug() << "❌ ERREUR INSERTION:" << query.lastError().text();
        db.rollback();
        QMessageBox::critical(this, "Erreur",
                              "Erreur d'insertion: " + query.lastError().text());
    }
}

void MainWindow::updateEmployeInDB(int employeId, const Employe &employe)
{
    if (!testConnection()) {
        QMessageBox::critical(this, "Erreur", "Connexion à la base de données perdue!");
        return;
    }

    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);
    query.setForwardOnly(true);

    // UTILISER system.EMPLOYES
    QString sql = "UPDATE system.EMPLOYES SET NOM = :nom, ROLE = :role, EMAIL = :email, PASSWORD = :password WHERE ID_EMPLOYEE = :id";
    query.prepare(sql);
    query.bindValue(":nom", employe.nom);
    query.bindValue(":role", employe.role);
    query.bindValue(":email", employe.email);
    query.bindValue(":password", employe.password);
    query.bindValue(":id", employeId);

    if (query.exec()) {
        qDebug() << "✅ Employé ID" << employeId << "modifié avec succès dans system.EMPLOYES";
        QMessageBox::information(this, "Succès", "Employé modifié avec succès!");
        // FORCER LE RECHARGEMENT
        loadEmployesFromDB();
    } else {
        qDebug() << "❌ Erreur modification employé ID" << employeId << ":" << query.lastError().text();
        QMessageBox::critical(this, "Erreur", "Erreur lors de la modification: " + query.lastError().text());
    }
}

void MainWindow::deleteEmployeFromDB(int employeId)
{
    if (!testConnection()) {
        QMessageBox::critical(this, "Erreur", "Connexion à la base de données perdue!");
        return;
    }

    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);
    query.setForwardOnly(true);

    // UTILISER system.EMPLOYES
    QString sql = "DELETE FROM system.EMPLOYES WHERE ID_EMPLOYEE = :id";
    query.prepare(sql);
    query.bindValue(":id", employeId);

    if (query.exec()) {
        qDebug() << "✅ Employé ID" << employeId << "supprimé avec succès de system.EMPLOYES";
        QMessageBox::information(this, "Succès", "Employé supprimé avec succès!");
        // FORCER LE RECHARGEMENT
        loadEmployesFromDB();
    } else {
        qDebug() << "❌ Erreur suppression employé ID" << employeId << ":" << query.lastError().text();
        QMessageBox::critical(this, "Erreur", "Erreur lors de la suppression: " + query.lastError().text());
    }
}

bool MainWindow::employeExistsInDB(const QString &email)
{
    if (!testConnection()) return false;

    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);
    query.setForwardOnly(true);

    // UTILISER system.EMPLOYES
    QString sql = "SELECT COUNT(*) FROM system.EMPLOYES WHERE EMAIL = :email";
    query.prepare(sql);
    query.bindValue(":email", email);

    if (query.exec() && query.next()) {
        int count = query.value(0).toInt();
        return count > 0;
    }

    return false;
}

// ==================== STYLE ====================

void MainWindow::appliquerStyleModerne()
{
    this->setStyleSheet(
        "QMainWindow {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "    stop:0 #0c0c0c, stop:0.5 #1a1a2e, stop:1 #16213e);"
        "    color: #ffffff;"
        "}"
        "QTabWidget::pane {"
        "    border: 2px solid #00ffff;"
        "    border-radius: 15px;"
        "    background: #1a1a2e;"
        "    margin: 5px;"
        "}"
        "QTabBar::tab {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #2d2d2d, stop:1 #1a1a1a);"
        "    color: #00ffff;"
        "    border: 2px solid #00ffff;"
        "    border-bottom: none;"
        "    border-top-left-radius: 10px;"
        "    border-top-right-radius: 10px;"
        "    min-width: 120px;"
        "    padding: 8px;"
        "    margin-right: 2px;"
        "    font-weight: bold;"
        "}"
        "QTabBar::tab:selected {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #00ffff, stop:1 #0080ff);"
        "    color: #000000;"
        "}"
        "QTabBar::tab:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #0080ff, stop:1 #00ffff);"
        "}"
        "QLabel {"
        "    color: #00ffff;"
        "    font-weight: bold;"
        "    background: transparent;"
        "}"
        "QLineEdit {"
        "    background: #1a1a2e;"
        "    border: 2px solid #00ffff;"
        "    border-radius: 8px;"
        "    padding: 8px;"
        "    color: #ffffff;"
        "    font-weight: bold;"
        "}"
        "QLineEdit:focus {"
        "    border: 2px solid #0080ff;"
        "    background: #16213e;"
        "}"
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #00ffff, stop:1 #0080ff);"
        "    border: 2px solid #00ffff;"
        "    border-radius: 10px;"
        "    color: #000000;"
        "    font-weight: bold;"
        "    padding: 10px;"
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #0080ff, stop:1 #00ffff);"
        "    border: 2px solid #0080ff;"
        "}"
        "QPushButton:pressed {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #0066cc, stop:1 #00cccc);"
        "}"
        "QTextEdit {"
        "    background: #1a1a2e;"
        "    border: 2px solid #00ffff;"
        "    border-radius: 10px;"
        "    color: #ffffff;"
        "    padding: 10px;"
        "    font-weight: bold;"
        "}"
        "QTextEdit:focus {"
        "    border: 2px solid #0080ff;"
        "}"
        "QComboBox {"
        "    background: #1a1a2e;"
        "    border: 2px solid #00ffff;"
        "    border-radius: 8px;"
        "    padding: 8px;"
        "    color: #ffffff;"
        "    font-weight: bold;"
        "}"
        "QComboBox:focus {"
        "    border: 2px solid #0080ff;"
        "}"
        "QComboBox QAbstractItemView {"
        "    background: #1a1a2e;"
        "    border: 2px solid #00ffff;"
        "    color: #ffffff;"
        "    selection-background-color: #0080ff;"
        "}"
        );

    QString styleSuppression =
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #ff4444, stop:1 #cc0000);"
        "    border: 2px solid #ff0000;"
        "    color: #ffffff;"
        "    border-radius: 10px;"
        "    font-weight: bold;"
        "    padding: 10px;"
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #ff6666, stop:1 #ff0000);"
        "    border: 2px solid #ff4444;"
        "}"
        "QPushButton:pressed {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #cc0000, stop:1 #990000);"
        "}";

    ui->supprimer_employer_2->setStyleSheet(styleSuppression);

    QString tableViewStyle =
        "QTableView {"
        "    background: #1a1a2e;"
        "    border: 2px solid #00ffff;"
        "    border-radius: 10px;"
        "    color: #ffffff;"
        "    gridline-color: #00ffff;"
        "    font-weight: bold;"
        "}"
        "QTableView::item {"
        "    padding: 5px;"
        "    border-bottom: 1px solid #00ffff;"
        "}"
        "QTableView::item:selected {"
        "    background: #0080ff;"
        "    color: #000000;"
        "}"
        "QHeaderView::section {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #00ffff, stop:1 #0080ff);"
        "    color: #000000;"
        "    font-weight: bold;"
        "    padding: 8px;"
        "    border: 1px solid #00ffff;"
        "}"
        "QHeaderView::section:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #0080ff, stop:1 #00ffff);"
        "}";

    ui->tableview_employe_2->setStyleSheet(tableViewStyle);

    // Style pour les menus
    QString menuStyle =
        "QMenuBar {"
        "    background: #1a1a2e;"
        "    color: #00ffff;"
        "    font-weight: bold;"
        "    border-bottom: 2px solid #00ffff;"
        "}"
        "QMenuBar::item:selected {"
        "    background: #0080ff;"
        "    color: #000000;"
        "    border-radius: 5px;"
        "}"
        "QMenu {"
        "    background: #1a1a2e;"
        "    border: 2px solid #00ffff;"
        "    color: #00ffff;"
        "    font-weight: bold;"
        "}"
        "QMenu::item:selected {"
        "    background: #0080ff;"
        "    color: #000000;"
        "}";

    ui->menubar->setStyleSheet(menuStyle);
}
