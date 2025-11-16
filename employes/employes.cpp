#include "employes.h"
#include "ui_employes.h"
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
#include <QSortFilterProxyModel>
#include <QComboBox>
#include <QPdfWriter>
#include <QPainter>
#include <QPageSize>
#include <QPageLayout>
#include <numeric> // pour std::accumulate
// ==================== IMPLÉMENTATION DE LA CLASSE EMPLOYE ====================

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

// ==================== IMPLÉMENTATION DE LA CLASSE MAINWINDOW ====================

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , modelEmploye(nullptr)
    , modelEmployeAfficher(nullptr)
    , proxyModel(nullptr)
{
    ui->setupUi(this);

    qDebug() << "Application starting...";

    // Initialiser la liste des employés
    employes = QList<Employe>();

    // Initialiser les modèles
    modelEmploye = new QStandardItemModel(this);
    modelEmployeAfficher = new QStandardItemModel(this); // Modèle séparé pour l'affichage
    proxyModel = new QSortFilterProxyModel(this);

    // Connexions des boutons de navigation
    connect(ui->employer, &QPushButton::clicked, this, &MainWindow::onEmployeClicked);

    // Connexions Employés CRUD
    connect(ui->ajouter_employer_2, &QPushButton::clicked, this, &MainWindow::onAjouterEmployeClicked);
    connect(ui->rechercher_employer_2, &QPushButton::clicked, this, &MainWindow::onSearchEmployeClicked);
    connect(ui->ajouter_employer_3, &QPushButton::clicked, this, &MainWindow::onModifierEmployeClicked);
    connect(ui->supprimer_employer_2, &QPushButton::clicked, this, &MainWindow::onSupprimerEmployeClicked);
    connect(ui->actualiser_employer_2, &QPushButton::clicked, this, &MainWindow::onRefreshEmployeClicked);
    // Connexion pour l'export
    connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::onExporterExcelClicked);
    // Connexion pour les statistiques
    connect(ui->pushButton_actualiser_stats, &QPushButton::clicked,
            this, &MainWindow::onActualiserStatsClicked);
    // Configuration de l'interface
    ui->employer_2->setEnabled(true);
    ui->employer_2->setVisible(true);

    // Initialiser les validateurs de saisie
    initialiserControlesSaisieEmploye();

    // Initialiser la recherche et le tri
    initialiserRechercheEtTri();

    // APPLIQUER LE STYLE
    appliquerStyleModerne();

    // Initialiser la base de données
    initDatabase();
    // INITIALISER LE CALENDRIER - AJOUT IMPORTANT
    initialiserCalendrier();
    qDebug() << "Application started successfully";
}

MainWindow::~MainWindow()
{
    delete ui;
    if (modelEmploye) delete modelEmploye;
    if (modelEmployeAfficher) delete modelEmployeAfficher;
    if (proxyModel) delete proxyModel;
}

// ==================== INITIALISATION RECHERCHE ET TRI ====================
void MainWindow::initialiserRechercheEtTri()
{
    qDebug() << "=== INITIALISATION RECHERCHE ET TRI ===";

    // Configuration du proxy model pour la recherche
    proxyModel->setSourceModel(modelEmploye);
    proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    proxyModel->setFilterKeyColumn(-1); // Recherche sur toutes les colonnes

    // ✅ CONFIGURATION POUR LE TRI INSENSIBLE À LA CASSE
    proxyModel->setSortCaseSensitivity(Qt::CaseInsensitive);
    proxyModel->setSortLocaleAware(true); // Prend en compte les accents

    // Appliquer le proxy model au tableView de recherche/tri
    ui->tableViewemployes->setModel(proxyModel);

    // Appliquer le modèle séparé au tableView d'affichage
    ui->tableview_employe_2->setModel(modelEmployeAfficher);

    // ✅ CONFIGURATION DU MODÈLE D'AFFICHAGE POUR LE TRI INSENSIBLE
    modelEmployeAfficher->setSortRole(Qt::DisplayRole); // Utiliser le rôle d'affichage pour le tri

    // ACTIVER LE TRI PAR CLIC SUR LES EN-TÊTES POUR LES DEUX TABLEAUX
    ui->tableViewemployes->setSortingEnabled(true);
    ui->tableview_employe_2->setSortingEnabled(true);

    // ✅ CONFIGURATION DES TABLEAUX POUR LE TRI INSENSIBLE
    ui->tableViewemployes->setSortingEnabled(true);
    ui->tableview_employe_2->setSortingEnabled(true);

    // Connexion pour la recherche dynamique
    connect(ui->lineEdit_recherche_employe_2, &QLineEdit::textChanged,
            this, &MainWindow::onRechercheEmployeTextChanged);

    // Connexions pour les tris manuels
    connect(ui->pushButton_trier_nom_asc_2, &QPushButton::clicked,
            this, &MainWindow::onTrierNomCroissant);
    connect(ui->pushButton_trier_nom_desc_2, &QPushButton::clicked,
            this, &MainWindow::onTrierNomDecroissant);
    connect(ui->pushButton_appliquer_filtres_2, &QPushButton::clicked,
            this, &MainWindow::onAppliquerFiltres);
    connect(ui->pushButton_reinitialiser_filtres_2, &QPushButton::clicked,
            this, &MainWindow::onReinitialiserFiltres);

    // Configuration du comboBox des rôles
    ui->comboBox_2->clear();
    ui->comboBox_2->addItem("Tous les rôles", "");
    ui->comboBox_2->addItem("Administrateur", "Administrateur");
    ui->comboBox_2->addItem("Réparateur", "Réparateur");
    ui->comboBox_2->addItem("RH", "RH");

    qDebug() << "✅ Recherche et tri initialisés (insensible à la casse)";
}
// ==================== IMPLÉMENTATION RECHERCHE DYNAMIQUE ====================

void MainWindow::onRechercheEmployeTextChanged()
{
    QString searchText = ui->lineEdit_recherche_employe_2->text().trimmed();

    if (searchText.isEmpty()) {
        proxyModel->setFilterFixedString("");
        qDebug() << "🔍 Recherche annulée - champ vide";
        return;
    }

    // Utiliser une expression régulière pour une recherche plus flexible
    QRegularExpression regex(searchText, QRegularExpression::CaseInsensitiveOption);
    proxyModel->setFilterRegularExpression(regex);

    qDebug() << "🔍 Recherche dynamique:" << searchText
             << "- Résultats:" << proxyModel->rowCount() << "/" << modelEmploye->rowCount();
}

// ==================== IMPLÉMENTATION DES TRIS ====================

void MainWindow::onTrierNomCroissant()
{
    if (proxyModel && proxyModel->rowCount() > 0) {
        // ✅ CONFIGURER LE PROXY MODEL POUR LE TRI INSENSIBLE
        proxyModel->setSortCaseSensitivity(Qt::CaseInsensitive);
        proxyModel->sort(1, Qt::AscendingOrder); // Colonne 1 = Nom

        // ✅ POUR LE MODÈLE D'AFFICHAGE, UTILISER setSortRole AVEC DES DONNÉES EN MINUSCULES
        // Le tri se fera automatiquement de manière insensible à la casse
        modelEmployeAfficher->sort(1, Qt::AscendingOrder);

        // Mettre à jour les indicateurs visuels
        ui->tableViewemployes->horizontalHeader()->setSortIndicator(1, Qt::AscendingOrder);
        ui->tableview_employe_2->horizontalHeader()->setSortIndicator(1, Qt::AscendingOrder);

        qDebug() << "📈 Tri par nom croissant (insensible à la casse) appliqué";
        qDebug() << "   - Exemple: 'alice' avant 'Bob' avant 'caroline'";

        QMessageBox::information(this, "Tri",
                                 QString("Tri par nom (A-Z) appliqué avec succès!\n\n"
                                         "Le tri est insensible à la casse.\n"
                                         "%1 employé(s) affiché(s)")
                                     .arg(proxyModel->rowCount()));
    } else {
        QMessageBox::warning(this, "Tri", "Aucune donnée à trier!");
    }
}

void MainWindow::onTrierNomDecroissant()
{
    if (proxyModel && proxyModel->rowCount() > 0) {
        // ✅ CONFIGURER LE PROXY MODEL POUR LE TRI INSENSIBLE
        proxyModel->setSortCaseSensitivity(Qt::CaseInsensitive);
        proxyModel->sort(1, Qt::DescendingOrder); // Colonne 1 = Nom

        // ✅ POUR LE MODÈLE D'AFFICHAGE, UTILISER setSortRole AVEC DES DONNÉES EN MINUSCULES
        modelEmployeAfficher->sort(1, Qt::DescendingOrder);

        // Mettre à jour les indicateurs visuels
        ui->tableViewemployes->horizontalHeader()->setSortIndicator(1, Qt::DescendingOrder);
        ui->tableview_employe_2->horizontalHeader()->setSortIndicator(1, Qt::DescendingOrder);

        qDebug() << "📉 Tri par nom décroissant (insensible à la casse) appliqué";
        qDebug() << "   - Exemple: 'caroline' avant 'Bob' avant 'alice'";

        QMessageBox::information(this, "Tri",
                                 QString("Tri par nom (Z-A) appliqué avec succès!\n\n"
                                         "Le tri est insensible à la casse.\n"
                                         "%1 employé(s) affiché(s)")
                                     .arg(proxyModel->rowCount()));
    } else {
        QMessageBox::warning(this, "Tri", "Aucune donnée à trier!");
    }
}
void MainWindow::onAppliquerFiltres()
{
    QString roleFiltre = ui->comboBox_2->currentData().toString();
    QString searchText = ui->lineEdit_recherche_employe_2->text().trimmed();

    qDebug() << "🎛️ Application des filtres - Rôle:" << roleFiltre << "Recherche:" << searchText;

    // Réinitialiser d'abord tous les filtres
    proxyModel->setFilterFixedString("");
    proxyModel->setFilterKeyColumn(-1);

    // Appliquer le filtre par rôle si spécifié
    if (!roleFiltre.isEmpty()) {
        proxyModel->setFilterKeyColumn(2); // Colonne rôle (index 2)
        proxyModel->setFilterFixedString(roleFiltre);
        qDebug() << "🎯 Filtre rôle appliqué:" << roleFiltre;
    }

    // Si on a une recherche texte ET un filtre rôle, on doit combiner les deux
    if (!searchText.isEmpty() && !roleFiltre.isEmpty()) {
        proxyModel->setFilterKeyColumn(-1);
        QRegularExpression regex(searchText, QRegularExpression::CaseInsensitiveOption);
        proxyModel->setFilterRegularExpression(regex);
        qDebug() << "🔍 Recherche texte appliquée avec filtre rôle";
    }
    // Si seulement recherche texte sans filtre rôle
    else if (!searchText.isEmpty() && roleFiltre.isEmpty()) {
        proxyModel->setFilterKeyColumn(-1);
        QRegularExpression regex(searchText, QRegularExpression::CaseInsensitiveOption);
        proxyModel->setFilterRegularExpression(regex);
        qDebug() << "🔍 Recherche texte seule appliquée";
    }

    qDebug() << "✅ Filtres appliqués - Résultats:" << proxyModel->rowCount() << "/" << modelEmploye->rowCount();

    // Afficher un message informatif
    QString message;
    if (proxyModel->rowCount() == 0) {
        message = "Aucun employé ne correspond aux critères de recherche.";
        QMessageBox::information(this, "Filtres", message);
    } else {
        message = QString("%1 employé(s) correspond(ent) aux critères.").arg(proxyModel->rowCount());
        QMessageBox::information(this, "Filtres appliqués", message);
    }
}

void MainWindow::onReinitialiserFiltres()
{
    // Réinitialiser tous les filtres
    proxyModel->setFilterFixedString("");
    proxyModel->setFilterKeyColumn(-1); // Retour à la recherche sur toutes les colonnes

    // Réinitialiser l'interface
    ui->lineEdit_recherche_employe_2->clear();
    ui->comboBox_2->setCurrentIndex(0); // "Tous les rôles"

    // Réinitialiser le tri sur les DEUX tableaux
    proxyModel->sort(-1); // Pas de tri
    modelEmployeAfficher->sort(-1); // Pas de tri

    // Réinitialiser les indicateurs visuels de tri
    ui->tableViewemployes->horizontalHeader()->setSortIndicator(-1, Qt::AscendingOrder);
    ui->tableview_employe_2->horizontalHeader()->setSortIndicator(-1, Qt::AscendingOrder);

    qDebug() << "🔄 Filtres et tris réinitialisés - Affichage de tous les employés";

    QMessageBox::information(this, "Filtres réinitialisés",
                             "Tous les filtres et tris ont été réinitialisés.\n" +
                                 QString("Affichage de tous les %1 employés.").arg(modelEmploye->rowCount()));
}



// ==================== MÉTHODES MODIFIÉES POUR LA RECHERCHE ====================

void MainWindow::actualiserAffichageEmploye()
{
    qDebug() << "=== ACTUALISATION AFFICHAGE EMPLOYÉS ===";
    qDebug() << "Nombre d'employés à afficher:" << employes.size();

    // Sauvegarder l'état du tri actuel avant de tout effacer
    int sortColumn = ui->tableViewemployes->horizontalHeader()->sortIndicatorSection();
    Qt::SortOrder sortOrder = ui->tableViewemployes->horizontalHeader()->sortIndicatorOrder();

    qDebug() << "État du tri sauvegardé - Colonne:" << sortColumn << "Ordre:" << sortOrder;

    // Recréer les deux modèles
    if (modelEmploye) {
        modelEmploye->clear();
    }
    if (modelEmployeAfficher) {
        modelEmployeAfficher->clear();
    }

    // Configurer les deux modèles avec les mêmes colonnes
    modelEmploye->setColumnCount(5);
    modelEmploye->setHorizontalHeaderLabels({"ID", "Nom", "Rôle", "Email", "Password"});

    modelEmployeAfficher->setColumnCount(5);
    modelEmployeAfficher->setHorizontalHeaderLabels({"ID", "Nom", "Rôle", "Email", "Password"});

    // Remplir les deux modèles avec les mêmes données
    for (const Employe &employe : employes) {
        QList<QStandardItem*> rowItems;
        rowItems << new QStandardItem(QString::number(employe.id));
        rowItems << new QStandardItem(employe.nom);
        rowItems << new QStandardItem(employe.role);
        rowItems << new QStandardItem(employe.email);
        rowItems << new QStandardItem(employe.password);

        modelEmploye->appendRow(rowItems);

        // Dupliquer pour l'affichage
        QList<QStandardItem*> rowItemsAfficher;
        rowItemsAfficher << new QStandardItem(QString::number(employe.id));
        rowItemsAfficher << new QStandardItem(employe.nom);
        rowItemsAfficher << new QStandardItem(employe.role);
        rowItemsAfficher << new QStandardItem(employe.email);
        rowItemsAfficher << new QStandardItem(employe.password);

        modelEmployeAfficher->appendRow(rowItemsAfficher);
    }

    // Mettre à jour le proxy model (pour la recherche/tri)
    proxyModel->setSourceModel(modelEmploye);

    // RESTAURER LE TRI SI NÉCESSAIRE
    if (sortColumn >= 0) {
        qDebug() << "🔄 Restauration du tri - Colonne:" << sortColumn << "Ordre:" << sortOrder;

        // Appliquer le tri sur le proxy model (pour la recherche/tri)
        proxyModel->sort(sortColumn, sortOrder);
        ui->tableViewemployes->horizontalHeader()->setSortIndicator(sortColumn, sortOrder);

        // Appliquer le même tri sur le modèle d'affichage
        modelEmployeAfficher->sort(sortColumn, sortOrder);
        ui->tableview_employe_2->horizontalHeader()->setSortIndicator(sortColumn, sortOrder);
    } else {
        qDebug() << "🔍 Aucun tri à restaurer";
    }

    // Configuration de l'affichage pour les DEUX tableaux

    // 1. Tableau d'AFFICHAGE (onglet "afficher")
    QTableView *tableViewAfficher = ui->tableview_employe_2;
    tableViewAfficher->resizeColumnsToContents();
    tableViewAfficher->horizontalHeader()->setStretchLastSection(true);
    tableViewAfficher->setSortingEnabled(true);

    // 2. Tableau de RECHERCHE/TRI (onglet "rechercher/tri")
    QTableView *tableViewRecherche = ui->tableViewemployes;
    tableViewRecherche->resizeColumnsToContents();
    tableViewRecherche->horizontalHeader()->setStretchLastSection(true);
    tableViewRecherche->setSortingEnabled(true);

    qDebug() << "✅ Tableaux employés actualisés:";
    qDebug() << "   - Modèle principal:" << modelEmploye->rowCount() << "lignes";
    qDebug() << "   - Modèle affichage:" << modelEmployeAfficher->rowCount() << "lignes";
    qDebug() << "   - Proxy model:" << proxyModel->rowCount() << "lignes filtrées";
    qDebug() << "   - Tri restauré:" << (sortColumn >= 0 ? "Oui" : "Non");
}

// ==================== NAVIGATION ====================

void MainWindow::onEmployeClicked()
{
    ui->employer_2->setVisible(true);
    ui->employer_2->setCurrentIndex(2); // Forcer l'onglet "afficher" (index 2)
    actualiserAffichageEmploye();

    qDebug() << "🎯 Navigation vers l'onglet afficher";
}

// ==================== MÉTHODES EMPLOYÉS CRUD ====================

void MainWindow::onAjouterEmployeClicked()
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
void MainWindow::updateEmployeInDB(int employeId, const Employe &employe)
{
    qDebug() << "=== MISE À JOUR EMPLOYÉ ID" << employeId << "DANS ORACLE ===";

    if (!testConnection()) {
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

    // UTILISER system.EMPLOYES
    QString sql = "UPDATE system.EMPLOYES SET NOM = :nom, ROLE = :role, EMAIL = :email, PASSWORD = :password WHERE ID_EMPLOYEE = :id";
    query.prepare(sql);
    query.bindValue(":nom", employe.nom);
    query.bindValue(":role", employe.role);
    query.bindValue(":email", employe.email);
    query.bindValue(":password", employe.password);
    query.bindValue(":id", employeId);

    qDebug() << "📝 Exécution de la requête UPDATE pour l'employé ID:" << employeId;
    qDebug() << "Nouvelles données:" << employe.nom << employe.role << employe.email << employe.password;

    if (query.exec()) {
        if (db.commit()) {
            qDebug() << "✅✅✅ COMMIT RÉUSSI - Employé ID" << employeId << "modifié dans system.EMPLOYES!";
            QMessageBox::information(this, "Succès",
                                     QString("Employé ID %1 modifié avec succès!").arg(employeId));

            // FORCER LE RECHARGEMENT
            loadEmployesFromDB();
        } else {
            qDebug() << "❌ ERREUR COMMIT:" << db.lastError().text();
            db.rollback();
            QMessageBox::critical(this, "Erreur",
                                  "Erreur lors de la modification: " + db.lastError().text());
        }
    } else {
        qDebug() << "❌ ERREUR UPDATE:" << query.lastError().text();
        db.rollback();
        QMessageBox::critical(this, "Erreur",
                              "Erreur lors de la modification: " + query.lastError().text());
    }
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
    QMessageBox::information(this, "Actualisation",
                             QString("Liste des employés actualisée!\n\n"
                                     "Total: %1 employé(s)").arg(modelEmployeAfficher->rowCount()));
}

// ==================== NETTOYAGE DES CHAMPS ====================

void MainWindow::viderChampsAjoutEmploye()
{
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

    // RÉCUPÉRER L'ID SAISI DANS L'INTERFACE
    QString idText = ui->id_employer_2->text().trimmed(); // AJOUTEZ CE CHAMP DANS VOTRE UI
    bool isNumeric;
    int idSaisi = idText.toInt(&isNumeric);

    QString sql;

    if (isNumeric && idSaisi > 0) {
        // UTILISER L'ID SAISI PAR L'UTILISATEUR
        sql = "INSERT INTO system.EMPLOYES (ID_EMPLOYEE, NOM, ROLE, EMAIL, PASSWORD) "
              "VALUES (:id, :nom, :role, :email, :password)";
        query.prepare(sql);
        query.bindValue(":id", idSaisi);
        qDebug() << "📝 Utilisation de l'ID saisi:" << idSaisi;
    } else {
        // UTILISER LA SÉQUENCE SI AUCUN ID N'EST SAISI
        sql = "INSERT INTO system.EMPLOYES (ID_EMPLOYEE, NOM, ROLE, EMAIL, PASSWORD) "
              "VALUES (system.seq_employes.NEXTVAL, :nom, :role, :email, :password)";
        query.prepare(sql);
        qDebug() << "📝 Utilisation de l'ID automatique (séquence)";
    }

    query.bindValue(":nom", employe.nom);
    query.bindValue(":role", employe.role);
    query.bindValue(":email", employe.email);
    query.bindValue(":password", employe.password);

    qDebug() << "📝 Exécution de la requête INSERT...";
    qDebug() << "Données:" << employe.nom << employe.role << employe.email << employe.password;

    if (query.exec()) {
        if (db.commit()) {
            qDebug() << "✅✅✅ COMMIT RÉUSSI - Employé sauvegardé dans system.EMPLOYES!";

            // Récupérer l'ID final (soit celui saisi, soit celui généré)
            int finalId;
            if (isNumeric && idSaisi > 0) {
                finalId = idSaisi;
            } else {
                QSqlQuery idQuery(db);
                if (idQuery.exec("SELECT system.seq_employes.CURRVAL FROM DUAL") && idQuery.next()) {
                    finalId = idQuery.value(0).toInt();
                } else {
                    finalId = -1; // ID inconnu
                }
            }

            qDebug() << "🆕 ID final de l'employé:" << finalId;

            QMessageBox::information(this, "Succès",
                                     QString("Employé ajouté avec succès!\nID: %1").arg(finalId));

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

        // Vérifier si c'est une erreur de contrainte d'unicité (ID déjà existant)
        if (query.lastError().text().contains("unique constraint")) {
            QMessageBox::critical(this, "Erreur",
                                  "Erreur : L'ID " + idText + " existe déjà dans la base de données!\n"
                                                              "Veuillez utiliser un ID différent ou laisser le champ vide pour un ID automatique.");
        } else {
            QMessageBox::critical(this, "Erreur",
                                  "Erreur d'insertion: " + query.lastError().text());
        }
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
    // Style pour la vue graphique des statistiques - FOND NOIR
    QString graphicsViewStyle =
        "QGraphicsView {"
        "    background: #000000;"  // NOIR PUR
        "    border: 2px solid #00ffff;"
        "    border-radius: 15px;"
        "    padding: 10px;"
        "}";

    ui->graphicView_stats_cercle->setStyleSheet(graphicsViewStyle);
    // STYLE POUR TOUS LES MESSAGEBOX
    QString msgStyle =
        "QMessageBox { background-color: #001f3f; color: white; border: 2px solid #003366; border-radius: 10px; }"
        "QMessageBox QLabel { color: white; background-color: transparent; }"
        "QMessageBox QPushButton { background-color: #002b55; color: white; border: 1px solid #003366; border-radius: 5px; padding: 8px 15px; }"
        "QMessageBox QPushButton:hover { background-color: #003366; }";

    this->setStyleSheet(this->styleSheet() + msgStyle);
}
// ==================== MÉTHODES DE VALIDATION IMPLÉMENTATION ====================

void MainWindow::initialiserControlesSaisieEmploye()
{
    qDebug() << "=== INITIALISATION CONTROLES DE SAISIE ===";

    // Validateur pour les IDs (nombres uniquement)
    QIntValidator *idValidator = new QIntValidator(1, 999999, this);
    ui->recherche_id_employer_2->setValidator(idValidator);
    ui->supp_id_employer_2->setValidator(idValidator);

    qDebug() << "✅ Contrôles de saisie initialisés";
}

bool MainWindow::validerEmail(const QString &email)
{
    if (email.isEmpty()) return false;

    // Expression régulière pour validation d'email simple
    QRegularExpression regex(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    QRegularExpressionMatch match = regex.match(email);

    return match.hasMatch();
}

bool MainWindow::validerNom(const QString &nom)
{
    if (nom.isEmpty()) return false;

    // Autorise lettres, espaces, apostrophes et tirets
    QRegularExpression regex(R"(^[a-zA-ZÀ-ÿ\s'-]+$)");
    QRegularExpressionMatch match = regex.match(nom);

    return match.hasMatch() && nom.length() >= 2;
}

bool MainWindow::validerPassword(const QString &password)
{
    // Mot de passe doit avoir au moins 3 caractères
    return password.length() >= 3;
}

bool MainWindow::validerID(const QString &id)
{
    if (id.isEmpty()) return false;

    bool ok;
    int idValue = id.toInt(&ok);

    return ok && idValue > 0;
}

bool MainWindow::validerRole(const QString &role)
{
    if (role.isEmpty()) return false;

    // Autorise lettres, espaces, apostrophes, tirets et chiffres
    QRegularExpression regex(R"(^[a-zA-ZÀ-ÿ0-9\s'-]+$)");
    QRegularExpressionMatch match = regex.match(role);

    return match.hasMatch() && role.length() >= 2;
}

bool MainWindow::validerTelephone(const QString &telephone)
{
    if (telephone.isEmpty()) return false;

    // Validation de téléphone simple (chiffres, espaces, parenthèses, tirets)
    QRegularExpression regex(R"(^[\+\d\s\-\(\)]+$)");
    QRegularExpressionMatch match = regex.match(telephone);

    return match.hasMatch() && telephone.length() >= 8;
}

bool MainWindow::validerFormulaireAjoutEmploye(QStringList &erreurs)
{
    QString nom = ui->nom_employer_2->text().trimmed();
    QString role = ui->role_employer_2->currentText().trimmed(); // ← CORRECTION ICI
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
// ==================== MÉTHODES UTILITAIRES IMPLÉMENTATION ====================

void MainWindow::forcerAffichageEmployes()
{
    qDebug() << "=== FORCAGE AFFICHAGE EMPLOYÉS ===";

    // Forcer le rechargement depuis la base de données
    loadEmployesFromDB();

    // Forcer l'affichage de l'onglet employés
    ui->employer_2->setVisible(true);
    ui->employer_2->setCurrentIndex(2); // Onglet "afficher"

    qDebug() << "✅ Affichage des employés forcé";
}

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
}

void MainWindow::diagnostiquerBaseDonnees()
{
    qDebug() << "=== DIAGNOSTIC BASE DE DONNÉES ===";

    if (!testConnection()) {
        qDebug() << "❌ Connexion à la base de données échouée";
        return;
    }

    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);

    // Tester l'accès à la table EMPLOYES
    if (query.exec("SELECT COUNT(*) as total, "
                   "COUNT(CASE WHEN NOM IS NULL OR TRIM(NOM) = '' THEN 1 END) as noms_vides, "
                   "COUNT(CASE WHEN EMAIL IS NULL OR TRIM(EMAIL) = '' THEN 1 END) as emails_vides "
                   "FROM system.EMPLOYES")) {
        if (query.next()) {
            int total = query.value(0).toInt();
            int nomsVides = query.value(1).toInt();
            int emailsVides = query.value(2).toInt();

            qDebug() << "📊 Diagnostic table EMPLOYES:";
            qDebug() << "   - Total enregistrements:" << total;
            qDebug() << "   - Noms vides/invalides:" << nomsVides;
            qDebug() << "   - Emails vides/invalides:" << emailsVides;
        }
    } else {
        qDebug() << "❌ Impossible d'exécuter le diagnostic:" << query.lastError().text();
    }
}


// ==================== STATISTIQUES PAR RÔLE
// ==================== STATISTIQUES PAR RÔLE ====================

void MainWindow::onActualiserStatsClicked()
{
    qDebug() << "=== GÉNÉRATION STATISTIQUES PAR RÔLE ===";

    if (!testConnection()) {
        QMessageBox::warning(this, "Erreur", "Connexion à la base de données perdue!");
        return;
    }

    // 1. Récupérer les données depuis la base
    QMap<QString, int> statsParRole;
    int totalEmployes = 0;

    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);

    QString sql = "SELECT ROLE, COUNT(*) as nombre "
                  "FROM system.EMPLOYES "
                  "GROUP BY ROLE "
                  "ORDER BY COUNT(*) DESC"; // Tri par effectif décroissant

    qDebug() << "🔍 Requête statistiques:" << sql;

    if (query.exec(sql)) {
        while (query.next()) {
            QString role = query.value(0).toString();
            int nombre = query.value(1).toInt();
            statsParRole[role] = nombre;
            totalEmployes += nombre;

            qDebug() << "📊 Role:" << role << "- Effectif:" << nombre;
        }
    } else {
        qDebug() << "❌ Erreur requête statistiques:" << query.lastError().text();
        QMessageBox::critical(this, "Erreur",
                              "Erreur lors de la récupération des statistiques: " +
                                  query.lastError().text());
        return;
    }

    // 2. Générer le graphique circulaire
    genererGraphiqueCirculaire(statsParRole, totalEmployes);

    // 3. Afficher un résumé textuel
    afficherResumeStats(statsParRole, totalEmployes);

    qDebug() << "✅ Statistiques générées avec succès - Total:" << totalEmployes << "employés";
}

void MainWindow::genererGraphiqueCirculaire(const QMap<QString, int>& stats, int total)
{
    qDebug() << "🎨 Génération du graphique circulaire...";

    // Nettoyer la scène existante
    if (ui->graphicView_stats_cercle->scene()) {
        delete ui->graphicView_stats_cercle->scene();
    }

    // Créer une nouvelle scène pour le graphique
    QGraphicsScene *scene = new QGraphicsScene(this);
    ui->graphicView_stats_cercle->setScene(scene);
    ui->graphicView_stats_cercle->setRenderHint(QPainter::Antialiasing);

    // Vérifier s'il y a des données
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

    // ✅ PALETTE DE COULEURS FIXE ET COHÉRENTE
    QMap<QString, QColor> roleColors;

    // Couleurs fixes pour chaque rôle - TOUJOURS LES MÊMES
    roleColors["Administrateur"] = QColor("#FF6B6B"); // Rouge
    roleColors["Admin"] = QColor("#FF6B6B");          // Variante
    roleColors["Réparateur"] = QColor("#4ECDC4");     // Turquoise
    roleColors["Reparateur"] = QColor("#4ECDC4");     // Variante
    roleColors["RH"] = QColor("#45B7D1");             // Bleu
    roleColors["Réf"] = QColor("#96CEB4");            // Vert

    // Palette de secours pour rôles inconnus
    QVector<QColor> fallbackColors = {
        QColor("#FFEAA7"), QColor("#DDA0DD"), QColor("#98D8C8"),
        QColor("#F7DC6F"), QColor("#BB8FCE"), QColor("#FFA07A")
    };

    // Dessiner le graphique circulaire
    double startAngle = 0;
    int legendIndex = 0;

    // ✅ PARCOURS DÉTERMINÉ POUR GARANTIR LA COHÉRENCE
    for (auto it = stats.begin(); it != stats.end(); ++it) {
        QString role = it.key();
        int count = it.value();

        if (count == 0) continue;

        // Calculer l'angle pour ce segment
        double angle = (count * 360.0) / total;
        double percentage = (count * 100.0) / total;

        // ✅ TOUJOURS LA MÊME COULEUR POUR LE MÊME RÔLE
        QColor color;
        if (roleColors.contains(role)) {
            color = roleColors[role];
            qDebug() << "🎨 Couleur fixe pour" << role << ":" << color.name();
        } else {
            // Pour les rôles inconnus, utiliser une couleur basée sur le hash
            uint hash = qHash(role);
            color = fallbackColors[hash % fallbackColors.size()];
            roleColors[role] = color; // Mémoriser pour la cohérence
            qDebug() << "🎨 Couleur générée pour" << role << ":" << color.name();
        }

        QBrush brush(color);
        QPen pen(Qt::white, 2);

        // Créer le segment
        QGraphicsEllipseItem *segment = new QGraphicsEllipseItem(x, y, diameter, diameter);
        segment->setStartAngle(startAngle * 16);
        segment->setSpanAngle(angle * 16);
        segment->setBrush(brush);
        segment->setPen(pen);
        scene->addItem(segment);

        // Ajouter le pourcentage au centre du segment

ajouterPourcentageAuCercle(scene, startAngle, angle, percentage, diameter, x, y, color);
        // Ajouter une légende
        ajouterLegende(scene, role, count, percentage, color, legendIndex);

        startAngle += angle;
        legendIndex++;
    }

    // Ajouter un titre
    QGraphicsTextItem *title = new QGraphicsTextItem("Répartition des employés par rôle");
    title->setDefaultTextColor(Qt::white);
    title->setFont(QFont("Arial", 12, QFont::Bold));
    title->setPos(x + diameter/2 - title->boundingRect().width()/2, 10);
    scene->addItem(title);

    // Ajouter le total au centre du cercle
    ajouterTotalAuCentre(scene, total, diameter, x, y);

    // Ajuster la vue
    ui->graphicView_stats_cercle->fitInView(scene->itemsBoundingRect(), Qt::KeepAspectRatio);

    qDebug() << "✅ Graphique circulaire généré avec" << stats.size() << "segments";
}
void MainWindow::ajouterPourcentageAuCercle(QGraphicsScene *scene, double startAngle, double angle,
                                            double percentage, int diameter, int x, int y, const QColor& segmentColor)
{
    // Ne pas afficher les pourcentages trop petits
    if (percentage < 2.5) {
        return;
    }

    // Calculer la position du texte au milieu du segment
    double middleAngle = startAngle + angle / 2;
    double radian = qDegreesToRadians(middleAngle);

    int radius = diameter / 2;
    int centerX = x + radius;
    int centerY = y + radius;

    // Position optimale pour le centrage
    double textDistance;

    if (percentage > 40) {
        textDistance = radius * 0.3;  // Très proche du centre pour les grands segments
    } else if (percentage > 25) {
        textDistance = radius * 0.4;  // Proche du centre
    } else if (percentage > 15) {
        textDistance = radius * 0.5;  // Distance moyenne
    } else if (percentage > 5) {
        textDistance = radius * 0.6;  // Un peu plus éloigné
    } else {
        textDistance = radius * 0.7;  // Éloigné pour les très petits segments
    }

    // Position finale
    int textX = centerX + textDistance * qCos(radian);
    int textY = centerY + textDistance * qSin(radian);

    // Format du texte
    QString percentageText = QString("%1%").arg(percentage, 0, 'f', (percentage < 10) ? 1 : 0);

    // Créer le texte
    QGraphicsTextItem *percentageItem = new QGraphicsTextItem(percentageText);

    // Style adaptatif
    int fontSize = (percentage > 15) ? 11 : ((percentage > 8) ? 10 : 9);
    QFont textFont("Arial", fontSize, QFont::Bold);
    percentageItem->setFont(textFont);

    // Couleur de texte pour contraste optimal
    double lightness = segmentColor.lightnessF();
    QColor textColor = (lightness > 0.6) ? Qt::black : Qt::white;
    percentageItem->setDefaultTextColor(textColor);

    // Centrage parfait
    QRectF textRect = percentageItem->boundingRect();
    textX -= textRect.width() / 2;
    textY -= textRect.height() / 2;

    // Fond semi-transparent pour lisibilité
    QGraphicsRectItem *background = new QGraphicsRectItem();
    background->setRect(textX - 3, textY - 2, textRect.width() + 6, textRect.height() + 4);

    QColor bgColor = (lightness > 0.6) ? QColor(0, 0, 0, 80) : QColor(255, 255, 255, 80);
    background->setBrush(QBrush(bgColor));
    background->setPen(QPen(Qt::NoPen));
    background->setZValue(1);

    // Ajouter les éléments à la scène
    percentageItem->setPos(textX, textY);
    percentageItem->setZValue(2);

    scene->addItem(background);
    scene->addItem(percentageItem);
}

void MainWindow::ajouterLegende(QGraphicsScene *scene, const QString& role, int count,
                                double percentage, const QColor& color, int index)
{
    int legendX = 320;
    int legendY = 50 + index * 25;

    // Carré de couleur (MÊME COULEUR QUE LE SEGMENT)
    QGraphicsRectItem *colorBox = new QGraphicsRectItem(legendX, legendY, 15, 15);
    colorBox->setBrush(QBrush(color));
    colorBox->setPen(QPen(Qt::white, 1));
    scene->addItem(colorBox);

    // Texte de la légende
    QString legendText = QString("%1: %2 (%3%)")
                             .arg(role)
                             .arg(count)
                             .arg(percentage, 0, 'f', 1);

    QGraphicsTextItem *legend = new QGraphicsTextItem(legendText);
    legend->setDefaultTextColor(Qt::white);
    legend->setFont(QFont("Arial", 8));
    legend->setPos(legendX + 20, legendY - 2);
    scene->addItem(legend);
}

void MainWindow::afficherResumeStats(const QMap<QString, int>& stats, int total)
{
    qDebug() << "📋 Génération du résumé statistique...";

    if (total == 0) {
        QMessageBox::information(this, "Statistiques", "Aucun employé trouvé dans la base de données.");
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
    QMessageBox::information(this, "Résumé Statistiques", resume);

    qDebug() << "✅ Résumé statistique affiché";
}

void MainWindow::ajouterTotalAuCentre(QGraphicsScene *scene, int total, int diameter, int x, int y)
{
    int centerX = x + diameter / 2;
    int centerY = y + diameter / 2;

    // Créer un cercle blanc au centre
    QGraphicsEllipseItem *centerCircle = new QGraphicsEllipseItem(centerX - 30, centerY - 30, 60, 60);
    centerCircle->setBrush(QBrush(Qt::white));
    centerCircle->setPen(QPen(Qt::darkGray, 1));
    scene->addItem(centerCircle);

    // Ajouter le texte du total
    QGraphicsTextItem *totalItem = new QGraphicsTextItem(QString::number(total));
    totalItem->setDefaultTextColor(Qt::black);
    totalItem->setFont(QFont("Arial", 10, QFont::Bold));

    QRectF totalRect = totalItem->boundingRect();
    totalItem->setPos(centerX - totalRect.width()/2, centerY - totalRect.height()/2);
    scene->addItem(totalItem);

    // Ajouter le label "Total"
    QGraphicsTextItem *totalLabel = new QGraphicsTextItem("Total");
    totalLabel->setDefaultTextColor(Qt::black);
    totalLabel->setFont(QFont("Arial", 7));

    QRectF labelRect = totalLabel->boundingRect();
    totalLabel->setPos(centerX - labelRect.width()/2, centerY + 15);
    scene->addItem(totalLabel);
}
// ==================== MÉTHODES EXPORT EXCEL/CSV ====================
// ==================== MÉTHODES EXPORT EXCEL/CSV ====================

void MainWindow::onExporterExcelClicked()
{
    qDebug() << "=== DÉBUT EXPORT EXCEL/CSV ===";

    if (employes.isEmpty()) {
        QMessageBox::warning(this, "Export", "Aucun employé à exporter!");
        return;
    }

    // Demander le type d'export
    QMessageBox msgBox(this);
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
void MainWindow::exporterVersPDF()
{
    qDebug() << "💾 Début de l'export PDF avec espacement de 15cm et fond blanc";

    QString fileName = QFileDialog::getSaveFileName(
        this,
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
    pdfWriter.setTitle("Liste des Employés - Système de Gestion");
    pdfWriter.setCreator("Système de Gestion des Employés");

    QPainter painter(&pdfWriter);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::TextAntialiasing, true);

    QFont titleFont("Arial", 20, QFont::Bold);
    QFont headerFont("Arial", 12, QFont::Bold);
    QFont dataFont("Arial", 10);
    QFont statsFont("Arial", 11, QFont::Normal);
    QFont smallFont("Arial", 8);

    int margin = 40;
    int y = margin;
    int contentWidth = pdfWriter.width() - 2 * margin;

    // ESPACEMENT UNIFORME DE 15CM PARTOUT
    int espacementUniforme = 1225;

    // ==================== FOND BLANC SIMPLE ====================
    painter.fillRect(0, 0, pdfWriter.width(), pdfWriter.height(), Qt::white);

    // ==================== TITRE PRINCIPAL ====================
    painter.setFont(titleFont);
    painter.setPen(Qt::black);
    painter.drawText(margin, y, "📊 LISTE DES EMPLOYÉS");
    y += espacementUniforme;

    // ==================== INFORMATIONS DE GÉNÉRATION ====================
    painter.setFont(statsFont);
    painter.setPen(Qt::darkGray);
    painter.drawText(margin, y, "Généré le: " + QDateTime::currentDateTime().toString("dd/MM/yyyy à HH:mm"));
    y += espacementUniforme;

    // ==================== TABLEAU ====================
    painter.setFont(headerFont);
    QStringList headers = {"ID", "Nom", "Rôle", "Email", "Mot de Passe"};

    int largeurColonne = 200;
    QVector<int> largeursColonnes = {largeurColonne, largeurColonne, largeurColonne, largeurColonne, largeurColonne};
    QVector<int> positionsColonnes;

    int positionActuelle = margin;
    for (int i = 0; i < largeursColonnes.size(); ++i) {
        positionsColonnes.append(positionActuelle);
        positionActuelle += largeursColonnes[i] + espacementUniforme;
    }

    int largeurTotale = positionsColonnes.last() + largeursColonnes.last() - margin;

    // Header du tableau
    painter.setBrush(QColor(0, 123, 255));
    painter.setPen(QPen(QColor(0, 86, 179), 2));
    painter.drawRect(margin, y, largeurTotale, 40);

    painter.setPen(Qt::white);
    for (int i = 0; i < headers.size(); ++i) {
        painter.drawText(positionsColonnes[i] + 15, y + 25, headers[i]);
    }
    y += 50 + espacementUniforme;

    // Données des employés
    painter.setFont(dataFont);
    int hauteurLigne = 30;
    int pageHeight = pdfWriter.height() - margin;
    int rowCount = 0;

    for (const Employe& emp : employes) {
        if (y + hauteurLigne + espacementUniforme > pageHeight) {
            pdfWriter.newPage();
            painter.fillRect(0, 0, pdfWriter.width(), pdfWriter.height(), Qt::white);
            y = margin;

            painter.setFont(headerFont);
            painter.setBrush(QColor(0, 123, 255));
            painter.setPen(QPen(QColor(0, 86, 179), 2));
            painter.drawRect(margin, y, largeurTotale, 40);

            painter.setPen(Qt::white);
            for (int i = 0; i < headers.size(); ++i) {
                painter.drawText(positionsColonnes[i] + 15, y + 25, headers[i]);
            }
            y += 50 + espacementUniforme;
            painter.setFont(dataFont);
        }

        QColor rowColor = (rowCount % 2 == 0) ? QColor(248, 249, 250) : QColor(233, 236, 239);
        painter.setBrush(rowColor);
        painter.setPen(QPen(QColor(222, 226, 230), 1));
        painter.drawRect(margin, y, largeurTotale, hauteurLigne);

        painter.setPen(Qt::black);
        painter.drawText(positionsColonnes[0] + 15, y + 20, QString::number(emp.id));
        painter.drawText(positionsColonnes[1] + 15, y + 20, emp.nom);
        painter.drawText(positionsColonnes[2] + 15, y + 20, emp.role);
        painter.drawText(positionsColonnes[3] + 15, y + 20, emp.email);
        painter.drawText(positionsColonnes[4] + 15, y + 20, emp.password);

        y += hauteurLigne + espacementUniforme;
        rowCount++;
    }

    // ==================== STATISTIQUES ====================
    // ESPACEMENT UNIFORME AVANT LES STATS
    y += espacementUniforme;

    // DÉCLARER statsParRole AVANT de l'utiliser
    QMap<QString, int> statsParRole;
    for (const Employe& emp : employes) {
        statsParRole[emp.role]++;
    }

    // ESPACEMENT DE 10CM ENTRE LES LIGNES DES STATISTIQUES
    int espacementLignesStats = 683; // 10cm en pixels (425 * 10/15 ≈ 283)

    // Calculer le nombre de lignes pour les statistiques
    int nombreLignesStats = 3 + statsParRole.size() + 1; // Titre + total + "Répartition" + rôles + rôle majoritaire
    int hauteurBoiteStats = 50 + (nombreLignesStats * espacementLignesStats);

    painter.setBrush(QColor(248, 249, 250));
    painter.setPen(QPen(QColor(0, 123, 255), 2));
    painter.drawRect(margin, y, contentWidth, hauteurBoiteStats);

    int statsY = y + 40;

    // Titre STATISTIQUES
    painter.setPen(QColor(0, 123, 255));
    painter.setFont(headerFont);
    painter.drawText(margin + 20, statsY, "📈 STATISTIQUES");
    statsY += espacementLignesStats; // 10cm après le titre

    // Total des employés
    painter.setPen(Qt::black);
    painter.setFont(statsFont);
    painter.drawText(margin + 20, statsY, QString("👥 Total des employés: %1").arg(employes.size()));
    statsY += espacementLignesStats; // 10cm après le total

    // Titre "Répartition par rôle"
    painter.drawText(margin + 20, statsY, "Répartition par rôle:");
    statsY += espacementLignesStats; // 10cm après le titre répartition

    // Liste des rôles avec 10cm entre chaque
    for (auto it = statsParRole.begin(); it != statsParRole.end(); ++it) {
        double percentage = (it.value() * 100.0) / employes.size();
        QString roleText = QString("• %1: %2 employé(s) (%3%)")
                               .arg(it.key())
                               .arg(it.value())
                               .arg(percentage, 0, 'f', 1);
        painter.drawText(margin + 40, statsY, roleText);
        statsY += espacementLignesStats; // 10cm après chaque rôle
    }

    // Rôle majoritaire avec 10cm d'espacement
    if (!statsParRole.isEmpty()) {
        QString majorRole;
        int maxCount = 0;
        for (auto it = statsParRole.begin(); it != statsParRole.end(); ++it) {
            if (it.value() > maxCount) {
                maxCount = it.value();
                majorRole = it.key();
            }
        }
        double majorPercentage = (maxCount * 100.0) / employes.size();

        statsY += espacementLignesStats; // 10cm avant le rôle majoritaire

        painter.setPen(QColor(220, 53, 69));
        painter.setFont(QFont("Arial", 11, QFont::Bold));
        painter.drawText(margin + 20, statsY,
                         QString("🏆 Rôle majoritaire: %1 (%2%)")
                             .arg(majorRole)
                             .arg(majorPercentage, 0, 'f', 1));
    }

    // ==================== PIED DE PAGE ====================
    // ESPACEMENT UNIFORME AVANT LE PIED DE PAGE
    y = pdfWriter.height() - 30 - espacementUniforme;

    painter.setPen(Qt::darkGray);
    painter.setFont(smallFont);
    painter.drawText(margin, y, "Document généré automatiquement par le système de gestion des employés");

    painter.end();

    qDebug() << "✅ Export PDF réussi avec 10cm entre les lignes des stats:" << fileName;

    QMessageBox successBox(this);
    successBox.setWindowTitle("✅ Export réussi - PDF");
    successBox.setText(QString("<html><body style='color: #00ffff;'>"
                               "<h3>📊 Fichier PDF créé avec succès!</h3>"
                               "<p><b>Emplacement:</b> %1</p>"
                               "<p><b>Employés exportés:</b> %2</p>"
                               "<p><b>Espacement statistiques:</b> 10cm entre les lignes</p>"
                               "<p><b>Style:</b> Fond blanc moderne</p>"
                               "</body></html>")
                           .arg(fileName)
                           .arg(employes.size()));

    successBox.setStyleSheet(
        "QMessageBox {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #0c0c0c, stop:0.5 #1a1a2e, stop:1 #16213e);"
        "    color: #00ffff;"
        "}"
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "        stop:0 #00ffff, stop:1 #0080ff);"
        "    border: 2px solid #00ffff;"
        "    border-radius: 8px;"
        "    color: #000000;"
        "    font-weight: bold;"
        "    padding: 8px;"
        "    min-width: 100px;"
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "        stop:0 #0080ff, stop:1 #00ffff);"
        "}"
        );

    QPushButton *openButton = successBox.addButton("📂 Ouvrir le PDF", QMessageBox::ActionRole);
    QPushButton *folderButton = successBox.addButton("📁 Ouvrir le dossier", QMessageBox::ActionRole);
    successBox.addButton("Fermer", QMessageBox::AcceptRole);

    successBox.exec();

    if (successBox.clickedButton() == openButton) {
        QDesktopServices::openUrl(QUrl::fromLocalFile(fileName));
    } else if (successBox.clickedButton() == folderButton) {
        QDesktopServices::openUrl(QUrl::fromLocalFile(QFileInfo(fileName).absolutePath()));
    }
}
// ==================== MÉTHODES D'EXPORT ====================

void MainWindow::exporterVersCSV()
{
    qDebug() << "💾 Début de l'export CSV";

    // Proposer à l'utilisateur de choisir où sauvegarder
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Enregistrer le fichier CSV",
        QStandardPaths::writableLocation(QStandardPaths::DownloadLocation) + "/liste_employes.csv",
        "Fichiers CSV (*.csv);;Tous les fichiers (*.*)"
        );

    if (fileName.isEmpty()) {
        qDebug() << "❌ Export CSV annulé par l'utilisateur";
        return;
    }

    // S'assurer que l'extension .csv est ajoutée
    if (!fileName.endsWith(".csv", Qt::CaseInsensitive)) {
        fileName += ".csv";
    }

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Erreur", "Impossible de créer le fichier: " + fileName);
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

    // Message de confirmation avec option pour ouvrir le fichier
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Export réussi - CSV");
    msgBox.setText(QString("Fichier CSV créé avec succès!\n\n"
                           "Emplacement: %1\n"
                           "%2 employé(s) exporté(s)")
                       .arg(fileName)
                       .arg(employes.size()));

    QPushButton *openButton = msgBox.addButton("Ouvrir le fichier", QMessageBox::ActionRole);
    msgBox.addButton("Fermer", QMessageBox::AcceptRole);

    msgBox.exec();

    if (msgBox.clickedButton() == openButton) {
        QDesktopServices::openUrl(QUrl::fromLocalFile(fileName));
    }
}

// ==================== MÉTHODES CALENDRIER ====================

void MainWindow::initialiserCalendrier()
{
    qDebug() << "=== INITIALISATION CALENDRIER ===";

    // Configuration du calendrier
    ui->calendarWidget_employes->setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
    ui->calendarWidget_employes->setGridVisible(true);

    // Style moderne pour le calendrier
    ui->calendarWidget_employes->setStyleSheet(
        "QCalendarWidget {"
        "    background: #1a1a2e;"
        "    color: #00ffff;"
        "    border: 2px solid #00ffff;"
        "    border-radius: 10px;"
        "    font-weight: bold;"
        "}"
        "QCalendarWidget QToolButton {"
        "    color: #00ffff;"
        "    background: #2d2d2d;"
        "    border: 1px solid #00ffff;"
        "    border-radius: 5px;"
        "    font-weight: bold;"
        "    padding: 5px;"
        "}"
        "QCalendarWidget QToolButton:hover {"
        "    background: #0080ff;"
        "    color: #000000;"
        "}"
        "QCalendarWidget QMenu {"
        "    background: #1a1a2e;"
        "    color: #00ffff;"
        "    border: 1px solid #00ffff;"
        "    font-weight: bold;"
        "}"
        "QCalendarWidget QSpinBox {"
        "    background: #1a1a2e;"
        "    color: #00ffff;"
        "    border: 1px solid #00ffff;"
        "    border-radius: 5px;"
        "    padding: 2px;"
        "    font-weight: bold;"
        "    min-width: 60px;"
        "}"
        "QCalendarWidget QWidget#qt_calendar_navigationbar {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #00ffff, stop:1 #0080ff);"
        "    border-radius: 8px;"
        "    margin: 2px;"
        "}"
        "QCalendarWidget QAbstractItemView:enabled {"
        "    background: #1a1a2e;"
        "    color: #00ffff;"
        "    selection-background-color: #0080ff;"
        "    selection-color: #000000;"
        "    border: 1px solid #00ffff;"
        "    outline: 0;"
        "    font-weight: bold;"
        "}"
        "QCalendarWidget QAbstractItemView:disabled {"
        "    color: #666666;"
        "}"
        );

    // Style pour la liste d'événements
    ui->listWidget_events_2->setStyleSheet(
        "QListWidget {"
        "    background: #1a1a2e;"
        "    border: 2px solid #00ffff;"
        "    border-radius: 10px;"
        "    color: #ffffff;"
        "    font-weight: bold;"
        "    padding: 5px;"
        "}"
        "QListWidget::item {"
        "    padding: 8px;"
        "    border-bottom: 1px solid #00ffff;"
        "    background: #2d2d2d;"
        "    margin: 2px;"
        "    border-radius: 5px;"
        "}"
        "QListWidget::item:selected {"
        "    background: #0080ff;"
        "    color: #000000;"
        "}"
        "QListWidget::item:hover {"
        "    background: #0080ff;"
        "    color: #000000;"
        "}"
        );

    // Style pour le champ de saisie
    ui->lineEdit_nouvel_event->setStyleSheet(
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
        );

    // Style pour le bouton d'ajout
    ui->pushButton_ajouter_event->setStyleSheet(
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
        );

    // Connexions pour le calendrier
    connect(ui->pushButton_ajouter_event, &QPushButton::clicked,
            this, &MainWindow::onAjouterEventClicked);

    connect(ui->calendarWidget_employes, &QCalendarWidget::selectionChanged,
            this, &MainWindow::onDateSelectionChanged);

    connect(ui->listWidget_events_2, &QListWidget::itemDoubleClicked,
            this, &MainWindow::onDoubleClickEvent);

    // Charger les événements existants
    chargerEvents();

    // Afficher les événements du jour actuel
    onDateSelectionChanged();

    qDebug() << "✅ Calendrier initialisé";
}

void MainWindow::onAjouterEventClicked()
{
    QString eventText = ui->lineEdit_nouvel_event->text().trimmed();
    QDate selectedDate = ui->calendarWidget_employes->selectedDate();

    if (eventText.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un événement!");
        ui->lineEdit_nouvel_event->setFocus();
        return;
    }

    if (!selectedDate.isValid()) {
        QMessageBox::warning(this, "Erreur", "Date invalide!");
        return;
    }

    // Vérifier si la date est dans le futur ou aujourd'hui
    if (selectedDate < QDate::currentDate()) {
        QMessageBox::StandardButton reply = QMessageBox::question(
            this, "Confirmation",
            "Vous ajoutez un événement à une date passée. Continuer?",
            QMessageBox::Yes | QMessageBox::No
            );

        if (reply == QMessageBox::No) {
            return;
        }
    }

    // Ajouter l'événement
    if (!eventsMap.contains(selectedDate)) {
        eventsMap[selectedDate] = QStringList();
    }

    // Vérifier si l'événement existe déjà
    if (eventsMap[selectedDate].contains(eventText)) {
        QMessageBox::information(this, "Information", "Cet événement existe déjà pour cette date!");
        return;
    }

    eventsMap[selectedDate].append(eventText);

    // Sauvegarder dans la base de données
    sauvegarderEvent(selectedDate, eventText);

    // Mettre à jour l'affichage
    onDateSelectionChanged();

    // Vider le champ de saisie
    ui->lineEdit_nouvel_event->clear();

    qDebug() << "✅ Événement ajouté:" << eventText << "pour le" << selectedDate.toString("dd/MM/yyyy");

    QMessageBox::information(this, "Succès",
                             QString("Événement ajouté avec succès!\n\n"
                                     "📅 Date: %1\n"
                                     "📝 Événement: %2")
                                 .arg(selectedDate.toString("dd/MM/yyyy"))
                                 .arg(eventText));
}

void MainWindow::onDateSelectionChanged()
{
    QDate selectedDate = ui->calendarWidget_employes->selectedDate();

    // Mettre à jour le label du mois/année
    ui->label_mois_annee->setText(
        QString("Événements du %1")
            .arg(selectedDate.toString("dddd dd MMMM yyyy"))
        );

    // Afficher les événements de la date sélectionnée
    ui->listWidget_events_2->clear();

    if (eventsMap.contains(selectedDate)) {
        const QStringList& events = eventsMap[selectedDate];

        for (const QString& event : events) {
            QListWidgetItem* item = new QListWidgetItem(
                QString("• %1").arg(event)
                );

            // Style pour les éléments de la liste
            item->setForeground(Qt::white);
            item->setBackground(QColor(42, 42, 62));
            item->setFlags(item->flags() | Qt::ItemIsEnabled | Qt::ItemIsSelectable);

            ui->listWidget_events_2->addItem(item);
        }
    } else {
        QListWidgetItem* item = new QListWidgetItem("Aucun événement pour cette date");
        item->setForeground(Qt::gray);
        item->setBackground(QColor(42, 42, 62));
        item->setFlags(item->flags() & ~Qt::ItemIsSelectable);
        ui->listWidget_events_2->addItem(item);
    }

    // Mettre en évidence les dates avec événements
    highlightEventDates();

    qDebug() << "🔍 Affichage des événements pour:" << selectedDate.toString("dd/MM/yyyy");
}

void MainWindow::onDoubleClickEvent()
{
    QListWidgetItem* item = ui->listWidget_events_2->currentItem();
    if (!item || item->text() == "Aucun événement pour cette date") {
        return;
    }

    QDate selectedDate = ui->calendarWidget_employes->selectedDate();
    QString eventText = item->text().mid(2); // Enlever le "• "

    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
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

void MainWindow::chargerEvents()
{
    qDebug() << "=== CHARGEMENT DES ÉVÉNEMENTS ===";

    eventsMap.clear();

    if (!testConnection()) {
        qDebug() << "⚠️ Mode hors ligne pour le calendrier";
        return;
    }

    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);

    // Créer la table si elle n'existe pas
    QString createTableSQL =
        "BEGIN "
        "   EXECUTE IMMEDIATE 'CREATE TABLE system.EVENTS_EMPLOYES ("
        "       ID_EVENT NUMBER PRIMARY KEY,"
        "       DATE_EVENT DATE NOT NULL,"
        "       DESCRIPTION_EVENT VARCHAR2(500) NOT NULL,"
        "       DATE_CREATION DATE DEFAULT SYSDATE"
        "   )';"
        "EXCEPTION "
        "   WHEN OTHERS THEN "
        "       IF SQLCODE != -955 THEN "
        "           RAISE; "
        "       END IF; "
        "END;";

    QSqlQuery createQuery(db);
    if (!createQuery.exec(createTableSQL)) {
        qDebug() << "ℹ️ Table EVENTS_EMPLOYES existe déjà ou erreur:" << createQuery.lastError().text();
    }

    // Créer la séquence si elle n'existe pas
    QString createSeqSQL =
        "BEGIN "
        "   EXECUTE IMMEDIATE 'CREATE SEQUENCE system.seq_events START WITH 1 INCREMENT BY 1';"
        "EXCEPTION "
        "   WHEN OTHERS THEN "
        "       IF SQLCODE != -955 THEN "
        "           RAISE; "
        "       END IF; "
        "END;";

    QSqlQuery seqQuery(db);
    if (!seqQuery.exec(createSeqSQL)) {
        qDebug() << "ℹ️ Séquence seq_events existe déjà ou erreur:" << seqQuery.lastError().text();
    }

    // Charger les événements
    QString sql =
        "SELECT DATE_EVENT, DESCRIPTION_EVENT "
        "FROM system.EVENTS_EMPLOYES "
        "ORDER BY DATE_EVENT, ID_EVENT";

    if (query.exec(sql)) {
        int count = 0;
        while (query.next()) {
            QDate date = query.value(0).toDate();
            QString description = query.value(1).toString();

            if (date.isValid() && !description.isEmpty()) {
                if (!eventsMap.contains(date)) {
                    eventsMap[date] = QStringList();
                }
                eventsMap[date].append(description);
                count++;
            }
        }
        qDebug() << "✅" << count << "événements chargés depuis la base de données";
    } else {
        qDebug() << "❌ Erreur chargement événements:" << query.lastError().text();
    }

    // Mettre en évidence les dates avec événements
    highlightEventDates();
}

void MainWindow::sauvegarderEvent(const QDate& date, const QString& event)
{
    if (!testConnection()) {
        qDebug() << "⚠️ Impossible de sauvegarder l'événement - connexion perdue";
        return;
    }

    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);

    QString sql =
        "INSERT INTO system.EVENTS_EMPLOYES (ID_EVENT, DATE_EVENT, DESCRIPTION_EVENT) "
        "VALUES (system.seq_events.NEXTVAL, :date_event, :description)";

    query.prepare(sql);
    query.bindValue(":date_event", date);
    query.bindValue(":description", event);

    if (query.exec()) {
        qDebug() << "✅ Événement sauvegardé dans la base de données:" << date.toString("dd/MM/yyyy") << event;
    } else {
        qDebug() << "❌ Erreur sauvegarde événement:" << query.lastError().text();
    }
}

void MainWindow::supprimerEvent(const QDate& date, const QString& event)
{
    if (!testConnection()) {
        qDebug() << "⚠️ Impossible de supprimer l'événement - connexion perdue";
        // Supprimer quand même de la mémoire
        if (eventsMap.contains(date)) {
            eventsMap[date].removeAll(event);
            if (eventsMap[date].isEmpty()) {
                eventsMap.remove(date);
            }
        }
        return;
    }

    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);

    QString sql =
        "DELETE FROM system.EVENTS_EMPLOYES "
        "WHERE DATE_EVENT = :date_event AND DESCRIPTION_EVENT = :description";

    query.prepare(sql);
    query.bindValue(":date_event", date);
    query.bindValue(":description", event);

    if (query.exec()) {
        // Supprimer de la mémoire
        if (eventsMap.contains(date)) {
            eventsMap[date].removeAll(event);
            if (eventsMap[date].isEmpty()) {
                eventsMap.remove(date);
            }
        }
        qDebug() << "✅ Événement supprimé de la base de données:" << date.toString("dd/MM/yyyy") << event;

        QMessageBox::information(this, "Succès", "Événement supprimé avec succès!");
    } else {
        qDebug() << "❌ Erreur suppression événement:" << query.lastError().text();
        QMessageBox::critical(this, "Erreur", "Erreur lors de la suppression de l'événement!");
    }
}

void MainWindow::highlightEventDates()
{
    // Cette méthode met en évidence les dates qui ont des événements
    // En Qt, nous devons utiliser un QTextCharFormat pour styliser les dates

    QTextCharFormat eventFormat;
    eventFormat.setBackground(QColor(0, 255, 255, 50)); // Cyan transparent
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

    // Mettre en évidence la date actuelle
    QTextCharFormat todayFormat;
    todayFormat.setBackground(QColor(255, 255, 0, 50)); // Jaune transparent
    todayFormat.setForeground(Qt::white);
    todayFormat.setFontWeight(QFont::Bold);
    ui->calendarWidget_employes->setDateTextFormat(QDate::currentDate(), todayFormat);
}
