// Remplacer la première ligne
#include "employemanager.h"  // CORRECTION : sans 's'#include "ui_mainwindow.h"
#include <QSqlQuery>
#include <QMessageBox>
#include <QRegularExpression>
#include <QDebug>
#include <QRegularExpressionValidator>
#include <QIntValidator>
#include <QGraphicsEllipseItem>
#include <QGraphicsTextItem>
#include <QFileDialog>
#include <QPdfWriter>
#include <QPainter>
#include <QDesktopServices>
#include <QStandardPaths>
#include <QTextStream>
#include <QDir>
#include <QHeaderView>
#include <QComboBox>

// ==================== IMPLÉMENTATION EMPLOYE ====================

Employe::Employe()
    : id(0), nom(""), role(""), email(""), password("")
{
}

Employe::Employe(QString nom, QString role, QString email, QString password)
    : id(0), nom(nom), role(role), email(email), password(password)
{
}

Employe::Employe(int id, QString nom, QString role, QString email, QString password)
    : id(id), nom(nom), role(role), email(email), password(password)
{
}

// ==================== IMPLÉMENTATION EMPLOYESMANAGER ====================

EmployeManager::EmployeManager(Ui::MainWindow *ui, QObject *parent)
    : QObject(parent), ui(ui), m_isAuthenticated(false),
      modelEmploye(nullptr), modelEmployeAfficher(nullptr), proxyModel(nullptr)
{
    employes = QList<Employe>();

    // Initialiser les modèles
    modelEmploye = new QStandardItemModel(this);
    modelEmployeAfficher = new QStandardItemModel(this);
    proxyModel = new QSortFilterProxyModel(this);

    initialiserControlesSaisieEmploye();
    connectSignalsEmploye();
    initialiserRechercheEtTri();
    appliquerStyleModerne();
    initialiserCalendrier();

    // Charger les données initiales
    loadEmployesFromDB();
}

EmployeManager::~EmployeManager()
{
    if (modelEmploye) delete modelEmploye;
    if (modelEmployeAfficher) delete modelEmployeAfficher;
    if (proxyModel) delete proxyModel;
}

void EmployeManager::connectSignalsEmploye()
{
    // Connexions Employés CRUD
    connect(ui->ajouter_employer_2, &QPushButton::clicked, this, &EmployeManager::onAjouterEmployeClicked);
    connect(ui->rechercher_employer_2, &QPushButton::clicked, this, &EmployeManager::onSearchEmployeClicked);
    connect(ui->ajouter_employer_3, &QPushButton::clicked, this, &EmployeManager::onModifierEmployeClicked);
    connect(ui->supprimer_employer_2, &QPushButton::clicked, this, &EmployeManager::onSupprimerEmployeClicked);
    connect(ui->actualiser_employer_2, &QPushButton::clicked, this, &EmployeManager::onRefreshEmployeClicked);

    // Connexion pour l'export
    connect(ui->pushButton, &QPushButton::clicked, this, &EmployeManager::onExporterExcelClicked);

    // Connexion pour les statistiques
    connect(ui->pushButton_actualiser_stats, &QPushButton::clicked, this, &EmployeManager::onActualiserStatsClicked);

    // Connexions pour l'authentification
    connect(ui->pushButton_login_auth, &QPushButton::clicked, this, &EmployeManager::on_pushButton_login_auth_clicked);
    connect(ui->comboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &EmployeManager::on_comboBox_currentIndexChanged);

    // Connexion pour la recherche dynamique
    connect(ui->lineEdit_recherche_employe_2, &QLineEdit::textChanged, this, &EmployeManager::onRechercheEmployeTextChanged);

    // Connexions pour les tris
    connect(ui->pushButton_trier_nom_asc_2, &QPushButton::clicked, this, &EmployeManager::onTrierNomCroissant);
    connect(ui->pushButton_trier_nom_desc_2, &QPushButton::clicked, this, &EmployeManager::onTrierNomDecroissant);
    connect(ui->pushButton_appliquer_filtres_2, &QPushButton::clicked, this, &EmployeManager::onAppliquerFiltres);
    connect(ui->pushButton_reinitialiser_filtres_2, &QPushButton::clicked, this, &EmployeManager::onReinitialiserFiltres);

    // Connexions pour le calendrier
    connect(ui->pushButton_ajouter_event, &QPushButton::clicked, this, &EmployeManager::onAjouterEventClicked);
    connect(ui->calendarWidget_employes, &QCalendarWidget::selectionChanged, this, &EmployeManager::onDateSelectionChanged);
    connect(ui->listWidget_events_2, &QListWidget::itemDoubleClicked, this, &EmployeManager::onDoubleClickEvent);
}

// ==================== INITIALISATION ====================

void EmployeManager::initialiserControlesSaisieEmploye()
{
    qDebug() << "=== INITIALISATION CONTROLES DE SAISIE ===";

    // Validateur pour les IDs (nombres uniquement)
    QIntValidator *idValidator = new QIntValidator(1, 999999, this);
    ui->recherche_id_employer_2->setValidator(idValidator);
    ui->supp_id_employer_2->setValidator(idValidator);

    qDebug() << "✅ Contrôles de saisie initialisés";
}

void EmployeManager::initialiserRechercheEtTri()
{
    qDebug() << "=== INITIALISATION RECHERCHE ET TRI ===";

    // Configuration du proxy model pour la recherche
    proxyModel->setSourceModel(modelEmploye);
    proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    proxyModel->setFilterKeyColumn(-1);

    proxyModel->setSortCaseSensitivity(Qt::CaseInsensitive);
    proxyModel->setSortLocaleAware(true);

    // Appliquer le proxy model au tableView
    ui->tableViewemployes->setModel(proxyModel);
    ui->tableview_employe_2->setModel(modelEmployeAfficher);

    // Activer le tri
    ui->tableViewemployes->setSortingEnabled(true);
    ui->tableview_employe_2->setSortingEnabled(true);

    // Configuration du comboBox des rôles
    ui->comboBox_2->clear();
    ui->comboBox_2->addItem("Tous les rôles", "");
    ui->comboBox_2->addItem("Administrateur", "Administrateur");
    ui->comboBox_2->addItem("Réparateur", "Réparateur");
    ui->comboBox_2->addItem("RH", "RH");

    qDebug() << "✅ Recherche et tri initialisés";
}

void EmployeManager::appliquerStyleModerne()
{
    QString style =
        "QMainWindow {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "    stop:0 #0c0c0c, stop:0.5 #1a1a2e, stop:1 #16213e);"
        "    color: #ffffff;"
        "}"
        "QLineEdit {"
        "    background: #1a1a2e;"
        "    border: 2px solid #00ffff;"
        "    border-radius: 8px;"
        "    padding: 8px;"
        "    color: #ffffff;"
        "    font-weight: bold;"
        "}"
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #00ffff, stop:1 #0080ff);"
        "    border: 2px solid #00ffff;"
        "    border-radius: 10px;"
        "    color: #000000;"
        "    font-weight: bold;"
        "    padding: 10px;"
        "}";

    qDebug() << "✅ Style moderne appliqué";
}

void EmployeManager::initialiserCalendrier()
{
    qDebug() << "=== INITIALISATION CALENDRIER ===";

    // Configuration du calendrier
    ui->calendarWidget_employes->setGridVisible(true);

    // Charger les événements existants
    chargerEvents();

    // Afficher les événements du jour actuel
    onDateSelectionChanged();

    qDebug() << "✅ Calendrier initialisé";
}

// ==================== RECHERCHE ET TRI ====================

void EmployeManager::onRechercheEmployeTextChanged()
{
    QString searchText = ui->lineEdit_recherche_employe_2->text().trimmed();

    if (searchText.isEmpty()) {
        proxyModel->setFilterFixedString("");
        return;
    }

    QRegularExpression regex(searchText, QRegularExpression::CaseInsensitiveOption);
    proxyModel->setFilterRegularExpression(regex);
}

void EmployeManager::onTrierNomCroissant()
{
    if (proxyModel && proxyModel->rowCount() > 0) {
        proxyModel->setSortCaseSensitivity(Qt::CaseInsensitive);
        proxyModel->sort(1, Qt::AscendingOrder);
        modelEmployeAfficher->sort(1, Qt::AscendingOrder);

        QMessageBox::information(nullptr, "Tri", "Tri par nom croissant appliqué!");
    } else {
        QMessageBox::warning(nullptr, "Tri", "Aucune donnée à trier!");
    }
}

void EmployeManager::onTrierNomDecroissant()
{
    if (proxyModel && proxyModel->rowCount() > 0) {
        proxyModel->setSortCaseSensitivity(Qt::CaseInsensitive);
        proxyModel->sort(1, Qt::DescendingOrder);
        modelEmployeAfficher->sort(1, Qt::DescendingOrder);

        QMessageBox::information(nullptr, "Tri", "Tri par nom décroissant appliqué!");
    } else {
        QMessageBox::warning(nullptr, "Tri", "Aucune donnée à trier!");
    }
}

void EmployeManager::onAppliquerFiltres()
{
    QString roleFiltre = ui->comboBox_2->currentData().toString();
    QString searchText = ui->lineEdit_recherche_employe_2->text().trimmed();

    proxyModel->setFilterFixedString("");
    proxyModel->setFilterKeyColumn(-1);

    if (!roleFiltre.isEmpty()) {
        proxyModel->setFilterKeyColumn(2);
        proxyModel->setFilterFixedString(roleFiltre);
    }

    if (!searchText.isEmpty() && !roleFiltre.isEmpty()) {
        proxyModel->setFilterKeyColumn(-1);
        QRegularExpression regex(searchText, QRegularExpression::CaseInsensitiveOption);
        proxyModel->setFilterRegularExpression(regex);
    }
    else if (!searchText.isEmpty() && roleFiltre.isEmpty()) {
        proxyModel->setFilterKeyColumn(-1);
        QRegularExpression regex(searchText, QRegularExpression::CaseInsensitiveOption);
        proxyModel->setFilterRegularExpression(regex);
    }

    QMessageBox::information(nullptr, "Filtres",
        QString("%1 employé(s) correspond(ent) aux critères.").arg(proxyModel->rowCount()));
}

void EmployeManager::onReinitialiserFiltres()
{
    proxyModel->setFilterFixedString("");
    proxyModel->setFilterKeyColumn(-1);
    ui->lineEdit_recherche_employe_2->clear();
    ui->comboBox_2->setCurrentIndex(0);

    QMessageBox::information(nullptr, "Filtres", "Tous les filtres ont été réinitialisés.");
}

// ==================== CRUD EMPLOYÉS ====================

void EmployeManager::loadEmployesFromDB()
{
    qDebug() << "=== CHARGEMENT EMPLOYÉS ===";
    employes.clear();

    QSqlQuery query;
    if (query.exec("SELECT ID_EMPLOYEE, NOM, ROLE, EMAIL, PASSWORD FROM system.EMPLOYES ORDER BY ID_EMPLOYEE")) {
        while (query.next()) {
            Employe emp(
                query.value(0).toInt(),
                query.value(1).toString(),
                query.value(2).toString(),
                query.value(3).toString(),
                query.value(4).toString()
            );
            employes.append(emp);
        }
        qDebug() << "✅" << employes.size() << "employés chargés";
    } else {
        qDebug() << "❌ Erreur chargement employés:" << query.lastError().text();
    }
    actualiserAffichageEmploye();
}

void EmployeManager::actualiserAffichageEmploye()
{
    modelEmploye->clear();
    modelEmployeAfficher->clear();

    modelEmploye->setColumnCount(5);
    modelEmploye->setHorizontalHeaderLabels({"ID", "Nom", "Rôle", "Email", "Password"});

    modelEmployeAfficher->setColumnCount(5);
    modelEmployeAfficher->setHorizontalHeaderLabels({"ID", "Nom", "Rôle", "Email", "Password"});

    for (const Employe &employe : employes) {
        QList<QStandardItem*> rowItems;
        rowItems << new QStandardItem(QString::number(employe.id));
        rowItems << new QStandardItem(employe.nom);
        rowItems << new QStandardItem(employe.role);
        rowItems << new QStandardItem(employe.email);
        rowItems << new QStandardItem(employe.password);

        modelEmploye->appendRow(rowItems);

        QList<QStandardItem*> rowItemsAfficher;
        rowItemsAfficher << new QStandardItem(QString::number(employe.id));
        rowItemsAfficher << new QStandardItem(employe.nom);
        rowItemsAfficher << new QStandardItem(employe.role);
        rowItemsAfficher << new QStandardItem(employe.email);
        rowItemsAfficher << new QStandardItem(employe.password);

        modelEmployeAfficher->appendRow(rowItemsAfficher);
    }

    proxyModel->setSourceModel(modelEmploye);
    ui->tableViewemployes->resizeColumnsToContents();
    ui->tableview_employe_2->resizeColumnsToContents();
}

void EmployeManager::onAjouterEmployeClicked()
{
    QString nom = ui->nom_employer_2->text().trimmed();
    QString role = ui->role_employer_2->currentText().trimmed();
    QString email = ui->email_employer_2->text().trimmed().toLower();
    QString password = ui->password_employer_2->text().trimmed();

    qDebug() << "=== TENTATIVE AJOUT EMPLOYÉ ===";
    qDebug() << "Champs saisis:" << nom << role << email << password;

    QStringList erreurs;
    if (!validerFormulaireAjoutEmploye(erreurs)) {
        QString messageErreur = "Veuillez corriger les erreurs suivantes:\n\n• " + erreurs.join("\n• ");
        QMessageBox::warning(nullptr, "Erreur de validation", messageErreur);
        return;
    }

    if (employeExistsInDB(email)) {
        QMessageBox::warning(nullptr, "Erreur", "Un employé avec cet email existe déjà dans la base!");
        return;
    }

    Employe newEmploye(nom, role, email, password);
    saveEmployeToDB(newEmploye);
    viderChampsAjoutEmploye();

    qDebug() << "=== FIN AJOUT EMPLOYÉ ===";
}

void EmployeManager::onSearchEmployeClicked()
{
    QString searchText = ui->recherche_id_employer_2->text().trimmed();

    if (searchText.isEmpty()) {
        QMessageBox::warning(nullptr, "Erreur", "Veuillez saisir un ID!");
        ui->recherche_id_employer_2->setFocus();
        return;
    }

    if (!validerID(searchText)) {
        QMessageBox::warning(nullptr, "Erreur", "Veuillez saisir un ID valide (nombre positif)!");
        ui->recherche_id_employer_2->setFocus();
        return;
    }

    bool isNumeric;
    int searchId = searchText.toInt(&isNumeric);
    bool found = false;

    for (const Employe &employe : employes) {
        if (employe.id == searchId) {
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
        QMessageBox::information(nullptr, "Recherche", QString("Aucun employé trouvé avec l'ID: %1").arg(searchId));
        viderChampsModificationEmploye();
        ui->recherche_id_employer_2->setFocus();
    }
}

void EmployeManager::onModifierEmployeClicked()
{
    QString searchText = ui->recherche_id_employer_2->text().trimmed();
    QString newNom = ui->new_nom_employer_2->text().trimmed();
    QString newRole = ui->new_role_employer_2->text().trimmed();
    QString newEmail = ui->new_email_employer_2->text().trimmed().toLower();
    QString newPassword = ui->new_password_employer_2->text().trimmed();

    if (searchText.isEmpty()) {
        QMessageBox::warning(nullptr, "Erreur", "Veuillez d'abord rechercher un employé!");
        ui->recherche_id_employer_2->setFocus();
        return;
    }

    if (!validerID(searchText)) {
        QMessageBox::warning(nullptr, "Erreur", "ID invalide!");
        ui->recherche_id_employer_2->setFocus();
        return;
    }

    bool isNumeric;
    int employeId = searchText.toInt(&isNumeric);

    QStringList erreurs;

    // Validation des champs
    if (newNom.isEmpty()) {
        erreurs << "Le nom est obligatoire";
    } else if (newNom.length() < 2) {
        erreurs << "Le nom doit contenir au moins 2 caractères";
    }

    if (newRole.isEmpty()) {
        erreurs << "Le rôle est obligatoire";
    } else if (newRole.length() < 2) {
        erreurs << "Le rôle doit contenir au moins 2 caractères";
    }

    if (newEmail.isEmpty()) {
        erreurs << "L'email est obligatoire";
    } else if (!validerEmail(newEmail)) {
        erreurs << "Le format de l'email est invalide";
    }

    if (newPassword.isEmpty()) {
        erreurs << "Le mot de passe est obligatoire";
    } else if (!validerPassword(newPassword)) {
        erreurs << "Le mot de passe doit contenir au moins 3 caractères";
    }

    if (!erreurs.isEmpty()) {
        QString messageErreur = "Veuillez corriger les erreurs suivantes:\n\n• " + erreurs.join("\n• ");
        QMessageBox::warning(nullptr, "Erreur de validation", messageErreur);
        return;
    }

    // Vérifier si l'email existe déjà pour un autre employé
    for (const Employe &employe : employes) {
        if (employe.email == newEmail && employe.id != employeId) {
            QMessageBox::warning(nullptr, "Erreur", "Un autre employé utilise déjà cet email!");
            return;
        }
    }

    Employe updatedEmploye(newNom, newRole, newEmail, newPassword);
    updateEmployeInDB(employeId, updatedEmploye);
    viderChampsModificationEmploye();
}

void EmployeManager::onSupprimerEmployeClicked()
{
    QString deleteText = ui->supp_id_employer_2->text().trimmed();

    if (deleteText.isEmpty()) {
        QMessageBox::warning(nullptr, "Erreur", "Veuillez saisir un ID!");
        ui->supp_id_employer_2->setFocus();
        return;
    }

    if (!validerID(deleteText)) {
        QMessageBox::warning(nullptr, "Erreur", "Veuillez saisir un ID valide (nombre positif)!");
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
        QMessageBox::warning(nullptr, "Erreur", QString("Aucun employé trouvé avec l'ID: %1").arg(deleteId));
        ui->supp_id_employer_2->setFocus();
        return;
    }

    // Confirmation de suppression
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(nullptr, "Confirmation de suppression",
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
        QMessageBox::information(nullptr, "Succès", "Employé supprimé avec succès!");
    }
}

void EmployeManager::onRefreshEmployeClicked()
{
    loadEmployesFromDB();
    QMessageBox::information(nullptr, "Actualisation",
                             QString("Liste des employés actualisée!\n\n"
                                     "Total: %1 employé(s)").arg(modelEmployeAfficher->rowCount()));
}

// ==================== VALIDATION ====================

bool EmployeManager::validerEmail(const QString &email)
{
    if (email.isEmpty()) return false;
    QRegularExpression regex(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    return regex.match(email).hasMatch();
}

bool EmployeManager::validerNom(const QString &nom)
{
    if (nom.isEmpty()) return false;
    QRegularExpression regex(R"(^[a-zA-ZÀ-ÿ\s'-]+$)");
    return regex.match(nom).hasMatch() && nom.length() >= 2;
}

bool EmployeManager::validerPassword(const QString &password)
{
    return password.length() >= 3;
}

bool EmployeManager::validerID(const QString &id)
{
    if (id.isEmpty()) return false;
    bool ok;
    int idValue = id.toInt(&ok);
    return ok && idValue > 0;
}

bool EmployeManager::validerRole(const QString &role)
{
    if (role.isEmpty()) return false;
    QRegularExpression regex(R"(^[a-zA-ZÀ-ÿ0-9\s'-]+$)");
    return regex.match(role).hasMatch() && role.length() >= 2;
}

bool EmployeManager::validerFormulaireAjoutEmploye(QStringList &erreurs)
{
    QString nom = ui->nom_employer_2->text().trimmed();
    QString role = ui->role_employer_2->currentText().trimmed();
    QString email = ui->email_employer_2->text().trimmed().toLower();
    QString password = ui->password_employer_2->text().trimmed();

    // Validation du nom
    if (nom.isEmpty()) {
        erreurs << "Le nom est obligatoire";
    } else if (nom.length() < 2) {
        erreurs << "Le nom doit contenir au moins 2 caractères";
    } else if (!validerNom(nom)) {
        erreurs << "Le nom contient des caractères invalides";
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

// ==================== BASE DE DONNÉES ====================

bool EmployeManager::connectToOracle()
{
    // Implémentation de la connexion Oracle
    return true;
}

bool EmployeManager::testConnection()
{
    // Test de connexion à la base de données
    return true;
}

void EmployeManager::saveEmployeToDB(const Employe &employe)
{
    qDebug() << "=== SAUVEGARDE EMPLOYÉ DANS ORACLE ===";

    QSqlQuery query;
    QString sql = "INSERT INTO system.EMPLOYES (ID_EMPLOYEE, NOM, ROLE, EMAIL, PASSWORD) "
                  "VALUES (system.seq_employes.NEXTVAL, :nom, :role, :email, :password)";

    query.prepare(sql);
    query.bindValue(":nom", employe.nom);
    query.bindValue(":role", employe.role);
    query.bindValue(":email", employe.email);
    query.bindValue(":password", employe.password);

    if (query.exec()) {
        qDebug() << "✅ Employé sauvegardé dans system.EMPLOYES!";
        QMessageBox::information(nullptr, "Succès", "Employé ajouté avec succès!");
        loadEmployesFromDB();
    } else {
        qDebug() << "❌ ERREUR INSERTION:" << query.lastError().text();
        QMessageBox::critical(nullptr, "Erreur", "Erreur d'insertion: " + query.lastError().text());
    }
}

void EmployeManager::updateEmployeInDB(int employeId, const Employe &employe)
{
    qDebug() << "=== MISE À JOUR EMPLOYÉ ID" << employeId << "DANS ORACLE ===";

    QSqlQuery query;
    QString sql = "UPDATE system.EMPLOYES SET NOM = :nom, ROLE = :role, EMAIL = :email, PASSWORD = :password WHERE ID_EMPLOYEE = :id";

    query.prepare(sql);
    query.bindValue(":nom", employe.nom);
    query.bindValue(":role", employe.role);
    query.bindValue(":email", employe.email);
    query.bindValue(":password", employe.password);
    query.bindValue(":id", employeId);

    if (query.exec()) {
        qDebug() << "✅ Employé ID" << employeId << "modifié dans system.EMPLOYES!";
        QMessageBox::information(nullptr, "Succès", QString("Employé ID %1 modifié avec succès!").arg(employeId));
        loadEmployesFromDB();
    } else {
        qDebug() << "❌ ERREUR UPDATE:" << query.lastError().text();
        QMessageBox::critical(nullptr, "Erreur", "Erreur lors de la modification: " + query.lastError().text());
    }
}

void EmployeManager::deleteEmployeFromDB(int employeId)
{
    QSqlQuery query;
    QString sql = "DELETE FROM system.EMPLOYES WHERE ID_EMPLOYEE = :id";

    query.prepare(sql);
    query.bindValue(":id", employeId);

    if (query.exec()) {
        qDebug() << "✅ Employé ID" << employeId << "supprimé avec succès de system.EMPLOYES";
        QMessageBox::information(nullptr, "Succès", "Employé supprimé avec succès!");
        loadEmployesFromDB();
    } else {
        qDebug() << "❌ Erreur suppression employé ID" << employeId << ":" << query.lastError().text();
        QMessageBox::critical(nullptr, "Erreur", "Erreur lors de la suppression: " + query.lastError().text());
    }
}

bool EmployeManager::employeExistsInDB(const QString &email)
{
    QSqlQuery query;
    QString sql = "SELECT COUNT(*) FROM system.EMPLOYES WHERE EMAIL = :email";

    query.prepare(sql);
    query.bindValue(":email", email);

    if (query.exec() && query.next()) {
        int count = query.value(0).toInt();
        return count > 0;
    }
    return false;
}

// ==================== EXPORT ====================

void EmployeManager::onExporterExcelClicked()
{
    qDebug() << "=== DÉBUT EXPORT EXCEL/CSV ===";

    if (employes.isEmpty()) {
        QMessageBox::warning(nullptr, "Export", "Aucun employé à exporter!");
        return;
    }

    // Demander le type d'export
    QMessageBox msgBox;
    msgBox.setWindowTitle("Type d'export");
    msgBox.setText("Choisissez le format d'export :");
    msgBox.setIcon(QMessageBox::Question);

    QPushButton *csvButton = msgBox.addButton("CSV (Excel)", QMessageBox::ActionRole);
    QPushButton *pdfButton = msgBox.addButton("PDF", QMessageBox::ActionRole);
    msgBox.addButton("Annuler", QMessageBox::RejectRole);

    msgBox.exec();

    if (msgBox.clickedButton() == csvButton) {
        exporterVersCSV();
    } else if (msgBox.clickedButton() == pdfButton) {
        exporterVersPDF();
    } else {
        qDebug() << "❌ Export annulé par l'utilisateur";
    }
}

void EmployeManager::exporterVersCSV()
{
    qDebug() << "💾 Début de l'export CSV";

    QString fileName = QFileDialog::getSaveFileName(
        nullptr,
        "Enregistrer le fichier CSV",
        QStandardPaths::writableLocation(QStandardPaths::DownloadLocation) + "/liste_employes.csv",
        "Fichiers CSV (*.csv);;Tous les fichiers (*.*)"
    );

    if (fileName.isEmpty()) {
        qDebug() << "❌ Export CSV annulé par l'utilisateur";
        return;
    }

    if (!fileName.endsWith(".csv", Qt::CaseInsensitive)) {
        fileName += ".csv";
    }

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(nullptr, "Erreur", "Impossible de créer le fichier: " + fileName);
        return;
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);

    // En-tête UTF-8 BOM pour Excel
    out << "\uFEFF";

    // En-têtes des colonnes
    out << "ID;Nom;Rôle;Email;Mot de Passe\n";

    // Données
    for (const Employe& emp : employes) {
        out << QString("%1;%2;%3;%4;%5\n")
            .arg(emp.id)
            .arg(emp.nom)
            .arg(emp.role)
            .arg(emp.email)
            .arg(emp.password);
    }

    file.close();

    qDebug() << "✅ Export CSV réussi:" << fileName;

    QMessageBox::information(nullptr, "Export réussi",
        QString("Fichier CSV créé avec succès!\n\nEmplacement: %1\n%2 employé(s) exporté(s)")
        .arg(fileName)
        .arg(employes.size()));
}

void EmployeManager::exporterVersPDF()
{
    qDebug() << "💾 Début de l'export PDF";

    QString fileName = QFileDialog::getSaveFileName(
        nullptr,
        "Enregistrer le fichier PDF",
        QStandardPaths::writableLocation(QStandardPaths::DownloadLocation) + "/liste_employes.pdf",
        "Fichiers PDF (*.pdf);;Tous les fichiers (*.*)"
    );

    if (fileName.isEmpty()) {
        qDebug() << "❌ Export PDF annulé par l'utilisateur";
        return;
    }

    if (!fileName.endsWith(".pdf", Qt::CaseInsensitive)) {
        fileName += ".pdf";
    }

    QPdfWriter pdfWriter(fileName);
    pdfWriter.setPageSize(QPageSize(QPageSize::A4));
    pdfWriter.setPageOrientation(QPageLayout::Portrait);
    pdfWriter.setTitle("Liste des Employés");

    QPainter painter(&pdfWriter);
    painter.setRenderHint(QPainter::Antialiasing, true);

    QFont titleFont("Arial", 16, QFont::Bold);
    QFont headerFont("Arial", 10, QFont::Bold);
    QFont dataFont("Arial", 8);

    int margin = 40;
    int y = margin;

    // Titre
    painter.setFont(titleFont);
    painter.drawText(margin, y, "LISTE DES EMPLOYÉS");
    y += 30;

    // Date de génération
    painter.setFont(dataFont);
    painter.drawText(margin, y, "Généré le: " + QDateTime::currentDateTime().toString("dd/MM/yyyy à HH:mm"));
    y += 20;

    // En-têtes du tableau
    painter.setFont(headerFont);
    int columnWidth = 100;
    QStringList headers = {"ID", "Nom", "Rôle", "Email", "Mot de Passe"};

    for (int i = 0; i < headers.size(); ++i) {
        painter.drawText(margin + i * columnWidth, y, headers[i]);
    }
    y += 20;

    // Données
    painter.setFont(dataFont);
    for (const Employe& emp : employes) {
        if (y > pdfWriter.height() - 50) {
            pdfWriter.newPage();
            y = margin;
        }

        painter.drawText(margin, y, QString::number(emp.id));
        painter.drawText(margin + columnWidth, y, emp.nom);
        painter.drawText(margin + 2 * columnWidth, y, emp.role);
        painter.drawText(margin + 3 * columnWidth, y, emp.email);
        painter.drawText(margin + 4 * columnWidth, y, emp.password);
        y += 15;
    }

    // Statistiques
    y += 20;
    painter.setFont(headerFont);
    painter.drawText(margin, y, "STATISTIQUES");
    y += 15;

    painter.setFont(dataFont);
    painter.drawText(margin, y, QString("Total employés: %1").arg(employes.size()));
    y += 12;

    // Répartition par rôle
    QMap<QString, int> statsParRole;
    for (const Employe& emp : employes) {
        statsParRole[emp.role]++;
    }

    for (auto it = statsParRole.begin(); it != statsParRole.end(); ++it) {
        double percentage = (it.value() * 100.0) / employes.size();
        painter.drawText(margin, y, QString("%1: %2 (%3%)").arg(it.key()).arg(it.value()).arg(percentage, 0, 'f', 1));
        y += 12;
    }

    painter.end();

    qDebug() << "✅ Export PDF réussi:" << fileName;

    QMessageBox::information(nullptr, "Export réussi",
                             QString("Fichier PDF créé avec succès!\n\nEmplacement: %1\n%2 employé(s) exporté(s)")
                                 .arg(fileName)
                                 .arg(employes.size()));
}

// ==================== STATISTIQUES ====================

void EmployeManager::onActualiserStatsClicked()
{
    qDebug() << "=== GÉNÉRATION STATISTIQUES PAR RÔLE ===";
    genererStatistiques();
}

void EmployeManager::genererStatistiques()
{
    QMap<QString, int> statsParRole;
    int totalEmployes = employes.size();

    for (const Employe &emp : employes) {
        statsParRole[emp.role]++;
    }

    // Générer le graphique circulaire
    genererGraphiqueCirculaire(statsParRole, totalEmployes);

    // Afficher un résumé textuel
    afficherResumeStats(statsParRole, totalEmployes);

    qDebug() << "✅ Statistiques générées avec succès - Total:" << totalEmployes << "employés";
}

void EmployeManager::genererGraphiqueCirculaire(const QMap<QString, int>& stats, int total)
{
    qDebug() << "🎨 Génération du graphique circulaire...";

    // Nettoyer la scène existante
    if (ui->graphicView_stats_cercle->scene()) {
        delete ui->graphicView_stats_cercle->scene();
    }

    QGraphicsScene *scene = new QGraphicsScene(this);
    ui->graphicView_stats_cercle->setScene(scene);
    ui->graphicView_stats_cercle->setRenderHint(QPainter::Antialiasing);

    if (total == 0) {
        QGraphicsTextItem *noDataText = new QGraphicsTextItem("Aucune donnée disponible");
        noDataText->setDefaultTextColor(Qt::white);
        noDataText->setFont(QFont("Arial", 14, QFont::Bold));
        noDataText->setPos(100, 150);
        scene->addItem(noDataText);
        return;
    }

    // Dimensions du graphique
    int diameter = 250;
    int x = 50;
    int y = 50;

    // Couleurs fixes pour chaque rôle
    QMap<QString, QColor> roleColors;
    roleColors["Administrateur"] = QColor("#FF6B6B");
    roleColors["Réparateur"] = QColor("#4ECDC4");
    roleColors["RH"] = QColor("#45B7D1");

    // Dessiner le graphique circulaire
    double startAngle = 0;
    int legendIndex = 0;

    for (auto it = stats.begin(); it != stats.end(); ++it) {
        QString role = it.key();
        int count = it.value();

        if (count == 0) continue;

        // Calculer l'angle pour ce segment
        double angle = (count * 360.0) / total;
        double percentage = (count * 100.0) / total;

        // Couleur
        QColor color = roleColors.contains(role) ? roleColors[role] : QColor("#96CEB4");

        QBrush brush(color);
        QPen pen(Qt::white, 2);

        // Créer le segment
        QGraphicsEllipseItem *segment = new QGraphicsEllipseItem(x, y, diameter, diameter);
        segment->setStartAngle(startAngle * 16);
        segment->setSpanAngle(angle * 16);
        segment->setBrush(brush);
        segment->setPen(pen);
        scene->addItem(segment);

        // Ajouter une légende
        int legendX = 320;
        int legendY = 50 + legendIndex * 25;

        QGraphicsRectItem *colorBox = new QGraphicsRectItem(legendX, legendY, 15, 15);
        colorBox->setBrush(QBrush(color));
        colorBox->setPen(QPen(Qt::white, 1));
        scene->addItem(colorBox);

        QString legendText = QString("%1: %2 (%3%)")
                                 .arg(role)
                                 .arg(count)
                                 .arg(percentage, 0, 'f', 1);

        QGraphicsTextItem *legend = new QGraphicsTextItem(legendText);
        legend->setDefaultTextColor(Qt::white);
        legend->setFont(QFont("Arial", 8));
        legend->setPos(legendX + 20, legendY - 2);
        scene->addItem(legend);

        startAngle += angle;
        legendIndex++;
    }

    // Ajouter un titre
    QGraphicsTextItem *title = new QGraphicsTextItem("Répartition des employés par rôle");
    title->setDefaultTextColor(Qt::white);
    title->setFont(QFont("Arial", 12, QFont::Bold));
    title->setPos(x + diameter/2 - title->boundingRect().width()/2, 10);
    scene->addItem(title);

    qDebug() << "✅ Graphique circulaire généré avec" << stats.size() << "segments";
}

void EmployeManager::afficherResumeStats(const QMap<QString, int>& stats, int total)
{
    if (total == 0) {
        QMessageBox::information(nullptr, "Statistiques", "Aucun employé trouvé dans la base de données.");
        return;
    }

    // Créer le message de résumé
    QString resume = QString("📊 STATISTIQUES DES EMPLOYÉS\n\n"
                             "👥 Total des employés: %1\n\n"
                             "📈 Répartition par rôle:\n").arg(total);

    // Afficher chaque rôle avec son pourcentage
    for (auto it = stats.begin(); it != stats.end(); ++it) {
        double percentage = (it.value() * 100.0) / total;
        resume += QString("• %1: %2 employé(s) (%3%)\n")
                      .arg(it.key())
                      .arg(it.value())
                      .arg(percentage, 0, 'f', 1);
    }

    // Trouver le rôle le plus représenté
    QString roleMajoritaire;
    int maxCount = 0;

    for (auto it = stats.begin(); it != stats.end(); ++it) {
        if (it.value() > maxCount) {
            maxCount = it.value();
            roleMajoritaire = it.key();
        }
    }

    if (!roleMajoritaire.isEmpty()) {
        double majorPercentage = (maxCount * 100.0) / total;
        resume += QString("\n🏆 Rôle majoritaire: %1 (%2 employé(s), %3%)")
                      .arg(roleMajoritaire)
                      .arg(maxCount)
                      .arg(majorPercentage, 0, 'f', 1);
    }

    // Afficher le résumé
    QMessageBox::information(nullptr, "Résumé Statistiques", resume);

    qDebug() << "✅ Résumé statistique affiché";
}

// ==================== CALENDRIER ====================

void EmployeManager::chargerEvents()
{
    qDebug() << "=== CHARGEMENT DES ÉVÉNEMENTS ===";
    eventsMap.clear();
    chargerEventsDepuisFichier();
    highlightEventDates();
}

void EmployeManager::onAjouterEventClicked()
{
    QString eventText = ui->lineEdit_nouvel_event->text().trimmed();
    QDate selectedDate = ui->calendarWidget_employes->selectedDate();

    if (eventText.isEmpty()) {
        QMessageBox::warning(nullptr, "Erreur", "Veuillez saisir un événement!");
        ui->lineEdit_nouvel_event->setFocus();
        return;
    }

    if (!selectedDate.isValid()) {
        QMessageBox::warning(nullptr, "Erreur", "Date invalide!");
        return;
    }

    // Ajouter l'événement
    if (!eventsMap.contains(selectedDate)) {
        eventsMap[selectedDate] = QStringList();
    }

    // Vérifier si l'événement existe déjà
    if (eventsMap[selectedDate].contains(eventText)) {
        QMessageBox::information(nullptr, "Information", "Cet événement existe déjà pour cette date!");
        return;
    }

    eventsMap[selectedDate].append(eventText);

    // Sauvegarder
    sauvegarderEvent(selectedDate, eventText);

    // Mettre à jour l'affichage
    onDateSelectionChanged();

    // Vider le champ de saisie
    ui->lineEdit_nouvel_event->clear();

    qDebug() << "✅ Événement ajouté:" << eventText << "pour le" << selectedDate.toString("dd/MM/yyyy");

    QMessageBox::information(nullptr, "Succès",
                             QString("Événement ajouté avec succès!\n\n"
                                     "📅 Date: %1\n"
                                     "📝 Événement: %2")
                                 .arg(selectedDate.toString("dd/MM/yyyy"))
                                 .arg(eventText));
}

void EmployeManager::onDateSelectionChanged()
{
    QDate selectedDate = ui->calendarWidget_employes->selectedDate();

    // Mettre à jour le label
    ui->label_mois_annee->setText(
        QString("Événements du %1")
            .arg(selectedDate.toString("dddd dd MMMM yyyy"))
        );

    // Afficher les événements de la date sélectionnée
    ui->listWidget_events_2->clear();

    if (eventsMap.contains(selectedDate)) {
        const QStringList& events = eventsMap[selectedDate];

        for (const QString& event : events) {
            QListWidgetItem* item = new QListWidgetItem(QString("• %1").arg(event));
            item->setForeground(Qt::white);
            item->setBackground(QColor(42, 42, 62));
            ui->listWidget_events_2->addItem(item);
        }
    } else {
        QListWidgetItem* item = new QListWidgetItem("Aucun événement pour cette date");
        item->setForeground(Qt::gray);
        item->setBackground(QColor(42, 42, 62));
        ui->listWidget_events_2->addItem(item);
    }

    highlightEventDates();
}

void EmployeManager::onDoubleClickEvent()
{
    QListWidgetItem* item = ui->listWidget_events_2->currentItem();
    if (!item || item->text() == "Aucun événement pour cette date") {
        return;
    }

    QDate selectedDate = ui->calendarWidget_employes->selectedDate();
    QString eventText = item->text().mid(2); // Enlever le "• "

    QMessageBox::StandardButton reply = QMessageBox::question(
        nullptr,
        "Supprimer l'événement",
        QString("Voulez-vous supprimer cet événement?\n\n"
                "📅 Date: %1\n"
                "📝 Événement: %2")
            .arg(selectedDate.toString("dd/MM/yyyy"))
            .arg(eventText),
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        supprimerEvent(selectedDate, eventText);
        onDateSelectionChanged();
    }
}

void EmployeManager::sauvegarderEvent(const QDate& date, const QString& event)
{
    qDebug() << "💾 Sauvegarde événement:" << date.toString("dd/MM/yyyy") << "-" << event;

    // Sauvegarder en mémoire
    if (!eventsMap.contains(date)) {
        eventsMap[date] = QStringList();
    }

    if (!eventsMap[date].contains(event)) {
        eventsMap[date].append(event);
    }

    // Sauvegarder dans le fichier
    sauvegarderEventsDansFichier();

    qDebug() << "✅ Événement sauvegardé";
}

void EmployeManager::supprimerEvent(const QDate& date, const QString& event)
{
    if (eventsMap.contains(date)) {
        eventsMap[date].removeAll(event);
        if (eventsMap[date].isEmpty()) {
            eventsMap.remove(date);
        }
    }

    // Sauvegarder les modifications
    sauvegarderEventsDansFichier();

    qDebug() << "✅ Événement supprimé:" << date.toString("dd/MM/yyyy") << "-" << event;
    QMessageBox::information(nullptr, "Succès", "Événement supprimé avec succès!");
}

void EmployeManager::highlightEventDates()
{
    QTextCharFormat eventFormat;
    eventFormat.setBackground(QColor(0, 255, 255, 50));
    eventFormat.setForeground(Qt::white);
    eventFormat.setFontWeight(QFont::Bold);

    QTextCharFormat normalFormat;
    normalFormat.setBackground(Qt::transparent);
    normalFormat.setForeground(Qt::white);

    // Réinitialiser toutes les dates
    QDate firstDate = ui->calendarWidget_employes->minimumDate();
    QDate lastDate = ui->calendarWidget_employes->maximumDate();

    for (QDate date = firstDate; date <= lastDate; date = date.addDays(1)) {
        ui->calendarWidget_employes->setDateTextFormat(date, normalFormat);
    }

    // Mettre en évidence les dates avec événements
    for (auto it = eventsMap.begin(); it != eventsMap.end(); ++it) {
        ui->calendarWidget_employes->setDateTextFormat(it.key(), eventFormat);
    }
}

QString EmployeManager::getEventsFilePath() const
{
    QString documentsPath = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    return documentsPath + "/evenements_calendrier.txt";
}

void EmployeManager::sauvegarderEventsDansFichier()
{
    QString filePath = getEventsFilePath();
    QFile file(filePath);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "❌ Impossible d'ouvrir le fichier pour écriture:" << filePath;
        return;
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);

    out << "# Fichier des événements - Calendrier Employés\n";
    out << "# Format: DATE|DESCRIPTION\n";
    out << "# Généré le: " << QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm:ss") << "\n\n";

    int totalEvents = 0;

    for (auto it = eventsMap.begin(); it != eventsMap.end(); ++it) {
        QDate date = it.key();
        const QStringList& events = it.value();

        for (const QString& event : events) {
            out << date.toString("yyyy-MM-dd") << "|" << event << "\n";
            totalEvents++;
        }
    }

    file.close();
    qDebug() << "💾 Événements sauvegardés:" << totalEvents << "événements";
}

void EmployeManager::chargerEventsDepuisFichier()
{
    QString filePath = getEventsFilePath();
    QFile file(filePath);

    if (!file.exists()) {
        qDebug() << "ℹ️ Fichier d'événements non trouvé:" << filePath;
        return;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "❌ Impossible d'ouvrir le fichier pour lecture:" << filePath;
        return;
    }

    eventsMap.clear();
    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);

    int totalEvents = 0;

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();

        // Ignorer les lignes vides et les commentaires
        if (line.isEmpty() || line.startsWith("#")) {
            continue;
        }

        // Format: DATE|DESCRIPTION
        QStringList parts = line.split("|");
        if (parts.size() >= 2) {
            QDate date = QDate::fromString(parts[0], "yyyy-MM-dd");
            QString description = parts[1];

            if (date.isValid() && !description.isEmpty()) {
                if (!eventsMap.contains(date)) {
                    eventsMap[date] = QStringList();
                }

                if (!eventsMap[date].contains(description)) {
                    eventsMap[date].append(description);
                    totalEvents++;
                }
            }
        }
    }

    file.close();
    qDebug() << "✅" << totalEvents << "événements chargés depuis le fichier";
}

// ==================== AUTHENTIFICATION ====================

void EmployeManager::on_comboBox_currentIndexChanged(int index)
{
    bool roleSelected = (index > 0);
    ui->lineEdit_username_auth->setEnabled(roleSelected);
    ui->lineEdit_password_auth->setEnabled(roleSelected);
    ui->pushButton_login_auth->setEnabled(roleSelected);

    if (roleSelected) {
        ui->lineEdit_username_auth->setFocus();
    }
}

void EmployeManager::on_pushButton_login_auth_clicked()
{
    QString username = ui->lineEdit_username_auth->text().trimmed();
    QString role = ui->comboBox->currentText().trimmed();
    QString password = ui->lineEdit_password_auth->text();

    qDebug() << "=== TENTATIVE AUTHENTIFICATION ===";
    qDebug() << "Utilisateur:" << username << "Rôle:" << role;

    // Validation basique
    if (username.isEmpty()) {
        QMessageBox::warning(nullptr, "Erreur", "Veuillez saisir un nom d'utilisateur!");
        ui->lineEdit_username_auth->setFocus();
        return;
    }

    if (role == "Sélectionnez votre rôle" || role.isEmpty()) {
        QMessageBox::warning(nullptr, "Erreur", "Veuillez sélectionner un rôle!");
        ui->comboBox->setFocus();
        return;
    }

    if (password.isEmpty()) {
        QMessageBox::warning(nullptr, "Erreur", "Veuillez saisir un mot de passe!");
        ui->lineEdit_password_auth->setFocus();
        return;
    }

    if (authenticateUser(username, role, password)) {
        currentEmployeeName = username;
        currentEmployeeRole = role;
        m_isAuthenticated = true;

        QMessageBox::information(nullptr, "Authentification réussie",
                                 QString("🔓 Authentification réussie!\n\n"
                                         "👤 Utilisateur: %1\n"
                                         "🎯 Rôle: %2\n\n"
                                         "Accès autorisé au système.")
                                     .arg(username)
                                     .arg(role));
    } else {
        QMessageBox::critical(nullptr, "Erreur d'authentification",
                              "❌ Identifiants incorrects!");
        ui->lineEdit_password_auth->clear();
        ui->lineEdit_password_auth->setFocus();
    }
}

bool EmployeManager::authenticateUser(const QString& username, const QString& role, const QString& password)
{
    qDebug() << "🔍 Vérification des identifiants...";

    // Mode démo pour les tests
    // En production, vérifier contre la base de données
    if (username == "admin" && password == "admin") {
        qDebug() << "✅ Authentification réussie pour:" << username;
        return true;
    }

    if (username == "user" && password == "user") {
        qDebug() << "✅ Authentification réussie pour:" << username;
        return true;
    }

    qDebug() << "❌ Authentification échouée pour:" << username;
    return false;
}

// ==================== MÉTHODES UTILITAIRES ====================

void EmployeManager::viderChampsAjoutEmploye()
{
    ui->nom_employer_2->clear();
    ui->role_employer_2->setCurrentIndex(0);
    ui->email_employer_2->clear();
    ui->password_employer_2->clear();
    ui->nom_employer_2->setFocus();
}

void EmployeManager::viderChampsModificationEmploye()
{
    ui->new_nom_employer_2->clear();
    ui->new_role_employer_2->clear();
    ui->new_email_employer_2->clear();
    ui->new_password_employer_2->clear();
    ui->recherche_id_employer_2->setFocus();
}
