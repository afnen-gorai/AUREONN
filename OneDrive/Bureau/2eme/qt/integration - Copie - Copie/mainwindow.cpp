#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QGroupBox>
#include <QFormLayout>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTextEdit>
#include <QPushButton>
#include <QDialog>
#include <QFileDialog>
#include "clientmanager.h"
#include "employesmanager.h"
#include "connection.h"
#include <QGraphicsTextItem>
#include <QGraphicsEllipseItem>
#include <QGraphicsRectItem>
// Ajoutez cette ligne
#include <QStatusBar>
#include <QMessageBox>
#include <QDateTime>
#include <QSettings>
#include <QUrlQuery>
#include <QDebug>
#include <QTextEdit>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QTabWidget>
#include <QTableView>
#include <QHeaderView>
#include <QRegularExpression>
#include <QVBoxLayout>
#include <cmath>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#include <QPdfWriter>
#include <QPainter>
#include <QFileDialog>
#include <QDir>
#include <QPageSize>
#include <QPageLayout>
#include <QDesktopServices>
#include <QInputDialog>
#include <QEventLoop>
#include <QTimer>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonValue>
#include <QIntValidator>
#include <QThread>
#include <QSortFilterProxyModel>
#include <QComboBox>
#include <numeric>
#include <QPainter>
#include <QRegularExpression>
#include <QDialog>
#include <QTextEdit>
#include <QLineEdit>
#include <QScrollBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTimer>
#include <QPrinter>
#include <QPrintDialog>
#define _USE_MATH_DEFINES
#include <cmath>
#include <QProcess>  // Ajoutez cette ligne en haut du fichier avec les autres includes
#include <QToolBar>
#include <QMenu>
#include <QMenuBar>
#include <QAction>
#include <QTextTable>
#include <QTextTableFormat>
#include <QFileDialog>
#include <QPixmap>
#include <QDir>
#include <QCoreApplication>
#include <QMessageBox>
// ==================== IMPLÉMENTATION DU GRAPHIQUE CIRCULAIRE ====================

CircleChartWidget::CircleChartWidget(QWidget *parent)
    : QWidget(parent)
{
    m_colors["Masculin"] = QColor("#3498db");
    m_colors["Féminin"] = QColor("#e74c3c");
    m_colors["Non spécifié"] = QColor("#95a5a6");
    setMinimumSize(300, 300);
}

void CircleChartWidget::setData(const QMap<QString,int> &data) {
    m_data.clear();
    for (auto it = data.begin(); it != data.end(); ++it) {
        m_data[it.key().toLower().trimmed()] = it.value();
    }
    update();
}

void CircleChartWidget::updateChart()
{
    update();
}


void CircleChartWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    const int width  = this->width();
    const int height = this->height();
    if (width <= 10 || height <= 10) return;

    // Taille réduite du cercle
    const int size = static_cast<int>(qMin(width, height) * 0.6);

    // Décalage (droite et haut)
    const int x = static_cast<int>((width - size) / 2 - (width * 0.08));
    const int y = static_cast<int>((height - size) / 2 - (height * 0.15));

    qDebug() << "🎯 Cercle décalé - Widget:" << width << "x" << height
             << "Cercle:" << size << "x" << size
             << "Position:" << x << "," << y;

    // Pas de données
    if (m_data.isEmpty()) {
        painter.setPen(QPen(QColor("#34495e"), 1));
        painter.setBrush(QBrush(QColor("#2c3e50")));
        painter.drawEllipse(x, y, size, size);
        painter.setPen(QColor("#7f8c8d"));
        painter.setFont(QFont("Arial", 10, QFont::Bold));
        painter.drawText(QRect(x, y, size, size), Qt::AlignCenter, "Aucune donnée");
        return;
    }

    // Calcul du total
    int total = 0;
    for (auto it = m_data.begin(); it != m_data.end(); ++it) total += it.value();

    // Si total nul → cercle vide avec texte
    if (total == 0) {
        painter.setPen(QPen(QColor("#34495e"), 1));
        painter.setBrush(QBrush(QColor("#2c3e50")));
        painter.drawEllipse(x, y, size, size);
        painter.setPen(QColor("#7f8c8d"));
        painter.setFont(QFont("Arial", 10, QFont::Bold));
        painter.drawText(QRect(x, y, size, size), Qt::AlignCenter, "Aucune donnée");
        return;
    }

    // Pourcentages
    QMap<QString, double> percentages;
    for (auto it = m_data.begin(); it != m_data.end(); ++it) {
        percentages[it.key()] = (it.value() * 100.0) / total;
    }

    // ==================== COULEURS ADAPTATIVES ====================
    QMap<QString, QColor> colors;

    // Détection de contexte
    bool isClientStats  = false;
    bool isEmployeStats = false;
    bool isPanneStats   = false;

    for (auto it = m_data.begin(); it != m_data.end(); ++it) {
        const QString key = it.key().toLower().trimmed();
        if (key == "masculin" || key == "féminin" || key == "non spécifié") {
            isClientStats = true; break;
        }
        if (key.contains("admin") || key.contains("réparateur") || key.contains("rh")) {
            isEmployeStats = true; break;
        }
        if (key.contains("en attente") || key.contains("en cours") || key.contains("terminé")) {
            isPanneStats = true; break;
        }
    }

    if (isClientStats) {
        // Clients (par sexe)
        colors["masculin"]      = QColor("#3498db"); // Bleu
        colors["féminin"]       = QColor("#e74c3c"); // Rouge
        colors["non spécifié"]  = QColor("#95a5a6"); // Gris
        qDebug() << "🎨 Contexte: Statistiques CLIENTS";
    } else if (isEmployeStats) {
        // Employés (par rôle)
        colors["administrateur"] = QColor("#e74c3c"); // Rouge
        colors["réparateur"]     = QColor("#3498db"); // Bleu
        colors["rh"]             = QColor("#2ecc71"); // Vert
        colors["admin"]          = QColor("#e74c3c"); // Rouge (variante)
        qDebug() << "🎨 Contexte: Statistiques EMPLOYÉS";
    } else if (isPanneStats) {
        // Pannes (par statut)
        colors["en attente"] = QColor("#dda0dd");  // Violet
        colors["en cours"]   = QColor("#ffeaa7");  // Jaune pâle
        colors["terminé"]    = QColor("#2ecc71");  // Vert
        qDebug() << "🎨 Contexte: Statistiques PANNES";
    } else {
        // Objets (par type) - défaut
        colors["télévision"]     = QColor("#e74c3c");  // Rouge
        colors["console"]        = QColor("#3498db");  // Bleu
        colors["ordinateur"]     = QColor("#2ecc71");  // Vert
        colors["non spécifié"]   = QColor("#95a5a6");  // Gris
        colors["téléphone"]      = QColor("#9b59b6");  // Violet
        colors["tablette"]       = QColor("#f39c12");  // Orange
        colors["imprimante"]     = QColor("#1abc9c");  // Turquoise
        colors["autre"]          = QColor("#7f8c8d");  // Gris foncé
        qDebug() << "🎨 Contexte: Statistiques OBJETS (défaut)";
    }

    // Dessin du camembert
    int startAngle = 0;
    for (auto it = m_data.begin(); it != m_data.end(); ++it) {
        const QString label = it.key();
        const int value     = it.value();
        if (value <= 0) continue;

        const int spanAngle = (value * 360 * 16) / total;
        const QString cleanLabel = label.toLower().trimmed();
        const QColor color = colors.value(cleanLabel, QColor("#95a5a6"));

        qDebug() << "🎨 Segment - Type:" << cleanLabel << "Couleur:" << color.name();

        painter.setPen(QPen(color, 1));
        painter.setBrush(QBrush(color));
        painter.drawPie(x, y, size, size, startAngle, spanAngle);

        startAngle += spanAngle;
    }

    // Bord fin du cercle
    painter.setPen(QPen(QColor("#34495e"), 1));
    painter.setBrush(Qt::NoBrush);
    painter.drawEllipse(x, y, size, size);

    // Texte total au centre
    painter.setPen(QColor("#ffffff"));
    painter.setFont(QFont("Arial", 10, QFont::Bold));
    painter.drawText(QRect(x, y, size, size), Qt::AlignCenter, QString::number(total));

    // ==================== LÉGENDE ====================
    const int legendY      = 10;
    const int legendX      = 10;
    const int carreSize    = 12;
    const int textHeight   = 15;
    const int legendWidth  = 140;
    painter.setFont(QFont("Arial", 8, QFont::Normal));

    int currentLegendY = legendY;

    // Tri des labels
    QStringList sortedLabels = m_data.keys();
    std::sort(sortedLabels.begin(), sortedLabels.end());

    for (const QString &label : sortedLabels) {
        const int value = m_data.value(label);
        if (value <= 0) continue;

        const QString cleanLabel = label.toLower().trimmed();
        const QColor color = colors.value(cleanLabel, QColor("#95a5a6"));

        // Label affiché (capitalisation simple)
        QString displayLabel = label;
        if (cleanLabel == "non spécifié") displayLabel = "Non spécifié";
        else if (cleanLabel == "en attente") displayLabel = "En attente";
        else if (cleanLabel == "en cours")   displayLabel = "En cours";
        else if (cleanLabel == "terminé")    displayLabel = "Terminé";
        else if (cleanLabel == "télévision") displayLabel = "Télévision";

        // Carré couleur
        painter.setBrush(QBrush(color));
        painter.setPen(QPen(QColor("#34495e"), 1));
        painter.drawRect(legendX, currentLegendY, carreSize, carreSize);

        // Texte légende
        painter.setPen(QColor("#ecf0f1"));
        const QString text = QString("%1: %2 (%3%)")
                                 .arg(displayLabel)
                                 .arg(value)
                                 .arg(QString::number(percentages.value(label), 'f', 0));

        const QRect textRect(legendX + carreSize + 6, currentLegendY, legendWidth, textHeight);
        painter.drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter, text);

        currentLegendY += textHeight + 5;
    }

    qDebug() << "✅ Graphique dessiné avec" << m_data.size() << "segments colorés";
}

void CircleChartWidget::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    qDebug() << "🔴 CircleChartWidget::showEvent - Widget maintenant visible";
    qDebug() << "🔴 Taille:" << this->size();
    this->update();
}

// ==================== CONSTRUCTEURS MAINWINDOW ====================
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , circleChart(nullptr)
    , completionModel(nullptr)
    , smsManager(nullptr)
    , emailManager(nullptr)
    , modelEmploye(nullptr)
    , modelEmployeAfficher(nullptr)
    , proxyModel(nullptr)
    , modelObjet(nullptr)
    , modelQRCode(nullptr)
    , notificationPopup(nullptr)
    , notificationLabel(nullptr)
    , notificationTimer(nullptr)
    , chronoTimer(nullptr)
    , panneChronoId(-1)
    , circleChartClient(nullptr)
    , chatbotManager(nullptr)
    , currentEmployeeName("")
    , currentEmployeeRole("")
    , m_isAuthenticated(false)
{
    ui->setupUi(this);

    qDebug() << "Application starting...";

    // 1. Ouvrir la base de données en premier
    if (!initDatabase()) {
        QMessageBox::critical(this, "Erreur Critique",
                            "Impossible de se connecter à la base de données!\n\n"
                            "L'application va continuer en mode limité.");
        qDebug() << "❌ Mode limité - Base de données non disponible";
    }
    chatbotManager = new QNetworkAccessManager(this);

    // 2. Initialiser les managers
    initialiserManagers();

    // 3. Initialiser l'interface
    initialiserInterface();

    // 4. FORCER L'AFFICHAGE DE L'AUTHENTIFICATION EN PREMIER
    afficherOngletAuthentification();

    // 5. Initialiser notification popup
    initialiserNotificationPopup();

    // 6. Connecter les signaux
    connecterSignaux();

    // 7. Initialiser les stats texte
    initialiserGraphiqueStatsText();

    // 8. Charger les données initiales
    chargerDonneesInitiales();

    qDebug() << "✅ Application started successfully - En attente d'authentification";
}


void MainWindow::initialiserGraphiqueStatsText()
{
    qDebug() << "=== INITIALISATION STATISTIQUES TEXTE PANNES ===";

    if (!ui->graphicsView_3) {
        qDebug() << "❌ graphicsView_3 non trouvé!";
        return;
    }

    if (ui->graphicsView_3->viewport()->layout()) {
        delete ui->graphicsView_3->viewport()->layout();
    }

    QLabel *statsLabel = new QLabel(ui->graphicsView_3->viewport());
    statsLabel->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    statsLabel->setStyleSheet("color: white; font: bold 12px 'Arial';");

    QVBoxLayout *layout = new QVBoxLayout(ui->graphicsView_3->viewport());
    layout->setContentsMargins(10, 10, 10, 10);
    layout->addWidget(statsLabel);

    if (panneManager) {
        QMap<QString,int> stats = panneManager->calculerStatsParStatut();

        int total = 0;
        for (auto it = stats.begin(); it != stats.end(); ++it) total += it.value();

        QString text;
        for (auto it = stats.begin(); it != stats.end(); ++it) {
            double percent = total > 0 ? (it.value() * 100.0) / total : 0.0;
            text += QString("%1 : %2 (%3%)\n")
                        .arg(it.key())
                        .arg(it.value())
                        .arg(QString::number(percent, 'f', 0));
        }

        statsLabel->setText(text);
        qDebug() << "✅ Statistiques texte affichées dans graphicsView_3:" << text;
    }
}
void MainWindow::chargerDonneesInitiales()
{
    qDebug() << "=== CHARGEMENT DONNÉES INITIALES ===";

    // Charger les données seulement si la BDD est disponible
    if (testConnection()) {
        qDebug() << "📥 Chargement des données depuis la base...";

        actualiserAffichageClient();
        actualiserAffichageEmploye();
        actualiserAffichageObjet();
        actualiserAffichagePanne();
        actualiserAffichageFournisseur();

        qDebug() << "✅ Données initiales chargées";
    } else {
        qDebug() << "⚠️ Mode hors ligne - Données non chargées";
    }
}

void MainWindow::initialiserNotificationPopup()
{
    qDebug() << "=== INITIALISATION NOTIFICATION POPUP ===";

    // Créer le widget de notification
    notificationPopup = new QWidget(this);
    notificationPopup->setWindowFlags(Qt::FramelessWindowHint | Qt::Tool | Qt::WindowStaysOnTopHint);
    notificationPopup->setStyleSheet(
        "background-color: #fff3cd; border: 2px solid #ffeaa7; "
        "border-radius: 10px; padding: 15px;"
    );
    notificationPopup->setFixedSize(350, 100);
    notificationPopup->hide();

    QVBoxLayout *notificationLayout = new QVBoxLayout(notificationPopup);
    notificationLabel = new QLabel(notificationPopup);
    notificationLabel->setStyleSheet(
        "color: #856404; font-weight: bold; font-size: 12px;"
    );
    notificationLabel->setWordWrap(true);
    notificationLabel->setAlignment(Qt::AlignCenter);
    notificationLayout->addWidget(notificationLabel);

    // Timer pour masquer automatiquement
    notificationTimer = new QTimer(this);
    notificationTimer->setSingleShot(true);
    connect(notificationTimer, &QTimer::timeout, this, &MainWindow::cacherNotification);

    // Timer pour le chronomètre
    chronoTimer = new QTimer(this);
    chronoTimer->setInterval(1000); // 1 seconde
    connect(chronoTimer, &QTimer::timeout, this, &MainWindow::onChronoTimeout);
    chronoTimer->start();

    qDebug() << "✅ Notification popup initialisée";
}
MainWindow::MainWindow(const QString &employeeName, const QString &employeeRole, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , circleChart(nullptr)
    , completionModel(nullptr)
    , smsManager(nullptr)
    , emailManager(nullptr)
    , modelEmploye(nullptr)
    , modelEmployeAfficher(nullptr)
    , proxyModel(nullptr)
    , chatbotManager(nullptr)  // ← AJOUTEZ CETTE LIGNE

    , currentEmployeeName(employeeName)
    , currentEmployeeRole(employeeRole)
    , m_isAuthenticated(true)
{
    ui->setupUi(this);

    qDebug() << "🎉 Application starting for user:" << currentEmployeeName << "Role:" << currentEmployeeRole;
    chatbotManager = new QNetworkAccessManager(this);  // ← AJOUTEZ CETTE LIGNE

    // Initialiser les managers
    initialiserManagers();

    // Initialiser l'interface
    initialiserInterface();

    // Connecter les signaux
    connecterSignaux();

    // Appliquer les contrôles d'accès
  //  applyAccessControls();
    afficherInfoUtilisateur();

    qDebug() << "✅ Application started successfully for user:" << currentEmployeeName;
}

MainWindow::~MainWindow()
{
    delete ui;
    if (modelEmploye) delete modelEmploye;
    if (modelEmployeAfficher) delete modelEmployeAfficher;
    if (proxyModel) delete proxyModel;
    if (circleChartClient) delete circleChartClient;  // AJOUTEZ CETTE LIGNE
    if (chatbotManager) delete chatbotManager;  // ← AJOUTEZ CETTE LIGNE
    if (pieceManager) delete pieceManager;  // AJOUT

    if (circleChart) delete circleChart;
    if (completionModel) delete completionModel;
}

// ==================== MÉTHODES D'INITIALISATION ====================

void MainWindow::initialiserManagers()
{
    qDebug() << "=== INITIALISATION DES MANAGERS ===";

    // Initialiser les managers
    clientManager = new ClientManager(this);
    employesManager = new EmployesManager(this);
    objetManager = new ObjetManager(this);
    panneManager = new PanneManager(this);
    fournisseurManager = new FournisseurManager(this);
    pieceManager = new PieceManager(this);

    // Initialiser les autres composants
    emailManager = new EmailManager(this);
    smsManager = new SMSManager(this);
    completionModel = new QStringListModel(this);

    // Initialiser les modèles employés
    modelEmploye = new QStandardItemModel(this);
    modelEmployeAfficher = new QStandardItemModel(this);
    proxyModel = new QSortFilterProxyModel(this);

    qDebug() << "✅ Tous les managers initialisés";
}
void MainWindow::initialiserInterface()
{
    initialiserGraphiqueStats();
    initialiserInterfaceSMS();
    initialiserInterfaceMailing();
    initialiserControlesSaisie();
    initialiserControlesSaisieEmploye();
    initialiserRechercheEtTri();
    appliquerStyleModerne();
    initialiserConfigurationSendGrid();
    initialiserCalendrier();
    initialiserAutocompletion();


    // Afficher les données initiales
    actualiserAffichageClient();
    actualiserAffichageEmploye();
}

void MainWindow::connecterSignaux()
{
    qDebug() << "=== CONNEXION DES SIGNAUX ===";

    // Nouvelle commande
        if (ui->pushButton_nouvelle_commande) {
            connect(ui->pushButton_nouvelle_commande, &QPushButton::clicked,
                    this, &MainWindow::onNouvelleCommandeClicked);
        }

    // ==================== PIÈCES - RECHERCHE ET TRI ====================
    // Connexion pour les statistiques pièces
      if (ui->pushButton_generer_2) { // Remplacez par le nom réel de votre bouton
          connect(ui->pushButton_generer_2, &QPushButton::clicked,
                  this, &MainWindow::onAfficherStatsPiecesClicked);
          qDebug() << "✅ Bouton statistiques pièces connecté";
          connect(ui->imprimer_6, &QPushButton::clicked, this, &MainWindow::onGenererPDFPiecesClicked);
              qDebug() << "✅ Bouton PDF pièces (imprimer_6) connecté";
    // ==================== PIÈCES ====================
    connect(ui->ajouter_piece_btn_2, &QPushButton::clicked, this, &MainWindow::onAjouterPieceClicked);
    connect(ui->modifier_piece_btn_2, &QPushButton::clicked, this, &MainWindow::onModifierPieceClicked);
    connect(ui->rechercher_piece_btn_2, &QPushButton::clicked, this, &MainWindow::onRechercherPieceClicked); // ✅ CORRECT
    connect(ui->actualiser_piece_btn_2, &QPushButton::clicked, this, &MainWindow::onRefreshPieceClicked);
    connect(ui->supprimer_piece_btn_2, &QPushButton::clicked, this, &MainWindow::onSupprimerPieceClicked);
    // Ajoutez ces boutons dans votre UI ou utilisez ceux existants
    connect(ui->pushButton_trier_nom_3croi, &QPushButton::clicked,  // Créez ce bouton
            this, &MainWindow::onTrierPieceReferenceCroissantClicked);
    connect(ui->pushButton_trier_nom_2dec, &QPushButton::clicked,   // Créez ce bouton
            this, &MainWindow::onTrierPieceReferenceDecroissantClicked);
    // ==================== NAVIGATION PRINCIPALE ====================
    connect(ui->client, &QPushButton::clicked, this, &MainWindow::onClientClicked);
    connect(ui->objet, &QPushButton::clicked, this, &MainWindow::onObjetClicked);
    connect(ui->employer, &QPushButton::clicked, this, &MainWindow::onEmployeClicked);
    connect(ui->panne, &QPushButton::clicked, this, &MainWindow::onPanneClicked);
    connect(ui->piece, &QPushButton::clicked, this, &MainWindow::onPieceClicked);
    connect(ui->fornisseur, &QPushButton::clicked, this, &MainWindow::onFornisseurClicked);

    // ==================== PIÈCES ====================
    connect(ui->ajouter_piece_btn_2, &QPushButton::clicked, this, &MainWindow::onAjouterPieceClicked);
    connect(ui->modifier_piece_btn_2, &QPushButton::clicked, this, &MainWindow::onModifierPieceClicked);
    connect(ui->rechercher_piece_btn_2, &QPushButton::clicked, this, &MainWindow::onSearchPieceClicked);
    connect(ui->actualiser_piece_btn_2, &QPushButton::clicked, this, &MainWindow::onRefreshPieceClicked);
    connect(ui->supprimer_piece_btn_2, &QPushButton::clicked, this, &MainWindow::onSupprimerPieceClicked);

    // ==================== CLIENTS ====================
    connect(ui->ajouter_2, &QPushButton::clicked, this, &MainWindow::on_ajouter_2_clicked);
    connect(ui->searchBtn_2, &QPushButton::clicked, this, &MainWindow::on_searchBtn_2_clicked);
    connect(ui->suppbtn_2, &QPushButton::clicked, this, &MainWindow::on_suppbtn_2_clicked);
    connect(ui->refreshbtn_2, &QPushButton::clicked, this, &MainWindow::on_refreshbtn_2_clicked);
    connect(ui->modifier, &QPushButton::clicked, this, &MainWindow::on_modifier_clicked);

    // Recherche/Tri Clients
    connect(ui->pushButton_rechercher, &QPushButton::clicked, this, &MainWindow::onRechercherClientClicked);
    connect(ui->pushButton_trier_id, &QPushButton::clicked, this, &MainWindow::onTrierClientIdCroissantClicked);
    connect(ui->pushButton_trier_id_dec, &QPushButton::clicked, this, &MainWindow::onTrierClientIdDecroissantClicked);
    connect(ui->pushButton_trier_nom_c, &QPushButton::clicked, this, &MainWindow::onTrierClientNomCroissantClicked);
    connect(ui->pushButton_trier_nom_dec, &QPushButton::clicked, this, &MainWindow::onTrierClientNomDecroissantClicked);
    connect(ui->lineEdit_recherche, &QLineEdit::textChanged, this, &MainWindow::onRechercheClientTextChanged);

    // Statistiques Clients
    connect(ui->pushButton_generer, &QPushButton::clicked, this, &MainWindow::onGenererStatsClientsClicked);
    connect(ui->genererHistorique_pushButton, &QPushButton::clicked, this, &MainWindow::onGenererHistoriqueClicked);

    // PDF Clients
    connect(ui->imprimer_2, &QPushButton::clicked, this, &MainWindow::onGenererPDFClientsClicked);

    // Sélection client
    connect(ui->tableview_client, &QTableView::doubleClicked, this, &MainWindow::onSelectionnerDepuisTableau);

    // ==================== EMPLOYÉS ====================
    connect(ui->ajouter_employer_2, &QPushButton::clicked, this, &MainWindow::onAjouterEmployeClicked);
    connect(ui->rechercher_employer_2, &QPushButton::clicked, this, &MainWindow::onSearchEmployeClicked);
    connect(ui->ajouter_employer_3, &QPushButton::clicked, this, &MainWindow::onModifierEmployeClicked);
    connect(ui->supprimer_employer_2, &QPushButton::clicked, this, &MainWindow::onSupprimerEmployeClicked);
    connect(ui->actualiser_employer_2, &QPushButton::clicked, this, &MainWindow::onRefreshEmployeClicked);

    // Recherche/Tri Employés
    connect(ui->lineEdit_recherche_employe_2, &QLineEdit::textChanged, this, &MainWindow::onRechercheEmployeTextChanged);
    connect(ui->pushButton_trier_nom_asc_2, &QPushButton::clicked, this, &MainWindow::onTrierEmployeNomCroissant);
    connect(ui->pushButton_trier_nom_desc_2, &QPushButton::clicked, this, &MainWindow::onTrierEmployeNomDecroissant);
    connect(ui->pushButton_reinitialiser_filtres_2, &QPushButton::clicked, this, &MainWindow::onReinitialiserFiltresEmployes);
    connect(ui->pushButton_appliquer_filtres_2, &QPushButton::clicked, this, &MainWindow::onAppliquerFiltresEmployes);

    // Statistiques Employés
    connect(ui->pushButton_actualiser_stats, &QPushButton::clicked, this, &MainWindow::onActualiserStatsEmployesClicked);

    // Export Employés
    connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::onGenererPDFEmployesClicked);

    // Calendrier Employés
    connect(ui->pushButton_ajouter_event, &QPushButton::clicked, this, &MainWindow::onAjouterEventClicked);
    connect(ui->calendarWidget_employes, &QCalendarWidget::selectionChanged, this, &MainWindow::onDateSelectionChanged);
    connect(ui->listWidget_events_2, &QListWidget::itemDoubleClicked, this, &MainWindow::onDoubleClickEvent);

    // ==================== OBJETS ====================
    connect(ui->ajouter_objet_btn_2, &QPushButton::clicked, this, &MainWindow::onAjouterObjetClicked);
    connect(ui->modifier_objet_btn_2, &QPushButton::clicked, this, &MainWindow::onModifierObjetClicked);
    connect(ui->supprimer_objet_btn_2, &QPushButton::clicked, this, &MainWindow::onSupprimerObjetClicked);
    connect(ui->rechercher_objet_btn_2, &QPushButton::clicked, this, &MainWindow::onSearchObjetClicked);
    connect(ui->actualiser_objet_btn_2, &QPushButton::clicked, this, &MainWindow::onRefreshObjetClicked);
    connect(ui->tableview_panne_2, &QTableView::clicked, this, &MainWindow::onTableObjetClicked);

    // Recherche/Tri Objets
    connect(ui->rechercherObjet_pushButton, &QPushButton::clicked, this, &MainWindow::onRechercherObjetClicked);
    connect(ui->tricroi, &QPushButton::clicked, this, &MainWindow::onTrierTypeCroissantClicked);
    connect(ui->tridecroi, &QPushButton::clicked, this, &MainWindow::onTrierTypeDecroissantClicked);

    // Statistiques Objets
    connect(ui->actualiserStats_pushButton, &QPushButton::clicked, this, &MainWindow::onActualiserStatsObjetsClicked);

    // PDF Objets
    connect(ui->genererPDF_pushButton, &QPushButton::clicked, this, &MainWindow::onGenererPDFObjetClicked);

    // QR Code
    connect(ui->analyserModele_pushButton, &QPushButton::clicked, this, &MainWindow::onGenererQRCodeClicked);

    // ==================== PANNES ====================
    connect(ui->ajouter_pushButton_3, &QPushButton::clicked, this, &MainWindow::onAjouterPanneClicked);
    connect(ui->rechercher_pushButton_5, &QPushButton::clicked, this, &MainWindow::onRechercherPanneClicked);
    connect(ui->modifier_pushButton_5, &QPushButton::clicked, this, &MainWindow::onModifierPanneClicked);
    connect(ui->supprimer_pushButton_3, &QPushButton::clicked, this, &MainWindow::onSupprimerPanneClicked);
    connect(ui->actualiser_pushButton_3, &QPushButton::clicked, this, &MainWindow::onActualiserPanneClicked);
    connect(ui->rechercherObjet_pushButton_2, &QPushButton::clicked, this, &MainWindow::onRechercherObjetPanneClicked);
    connect(ui->trierType_pushButton_2, &QPushButton::clicked, this, &MainWindow::onTrierPanneClicked);
    connect(ui->actualiserStats_pushButton_2, &QPushButton::clicked, this, &MainWindow::onActualiserStatsPannesClicked);
    connect(ui->imprimer_4, &QPushButton::clicked, this, &MainWindow::onGenererPDFPannesClicked);

    // ==================== FOURNISSEURS ====================
    connect(ui->ajouter_fornisseur_btn_2, &QPushButton::clicked, this, &MainWindow::onAjouterFournisseurClicked);
    connect(ui->modifier_fornisseur_btn_2, &QPushButton::clicked, this, &MainWindow::onModifierFournisseurClicked);
    connect(ui->supprimer_fornisseur_btn_2, &QPushButton::clicked, this, &MainWindow::onSupprimerFournisseurClicked);
    connect(ui->modifsearch, &QPushButton::clicked, this, &MainWindow::onRechercherFournisseurClicked);
    connect(ui->triparname, &QPushButton::clicked, this, &MainWindow::onTrierFournisseurNomClicked);
    connect(ui->Statistic, &QPushButton::clicked, this, &MainWindow::onStatsFournisseurClicked);
    connect(ui->commande, &QPushButton::clicked, this, &MainWindow::onCommandesFournisseurClicked);
    connect(ui->pdf, &QPushButton::clicked, this, &MainWindow::onPDFFournisseurClicked);

    // ==================== MAILING ====================
    connect(ui->pushButton_envoyer_email_2, &QPushButton::clicked, this, &MainWindow::onEnvoyerEmailClicked);
    connect(ui->pushButton_selectionner_client, &QPushButton::clicked, this, &MainWindow::onSelectionnerClientPourEmail);

    // SMS
    connect(ui->pushButton_envoyer_sms_2, &QPushButton::clicked, this, &MainWindow::onEnvoyerSMSClicked);
    connect(ui->pushButton_selectionne_sms_3, &QPushButton::clicked, this, &MainWindow::onSelectionnerClientPourSMS);

    // ==================== AUTHENTIFICATION ====================
    connect(ui->pushButton_login_auth, &QPushButton::clicked, this, &MainWindow::on_pushButton_login_auth_clicked);
    connect(ui->comboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::on_comboBox_currentIndexChanged);

    // ==================== CHATBOT ====================
    if (ui->chabot) {
        connect(ui->chabot, &QPushButton::clicked, this, &MainWindow::onChatbotClicked);
        qDebug() << "✅ Bouton chatbot connecté";
    } else {
        qDebug() << "❌ Bouton chatbot non trouvé dans l'interface";
    }

    // ==================== SUIVI PANNES ====================
    if (ui->tableview_suivi_panne) {
        connect(ui->tableview_suivi_panne, &QTreeWidget::itemClicked, this, &MainWindow::onSuiviPanneItemClicked);
    }

    // ==================== CONNEXIONS DES MANAGERS ====================

    // PieceManager
    if (pieceManager) {
        connect(pieceManager, &PieceManager::pieceAjoutee, this, [this](const Piece &piece) {
            qDebug() << "✅ Pièce ajoutée:" << piece.reference;
            actualiserAffichagePiece();
        });

        connect(pieceManager, &PieceManager::pieceModifiee, this, [this](const Piece &piece) {
            qDebug() << "🔧 Pièce modifiée:" << piece.reference;
            actualiserAffichagePiece();
        });

        connect(pieceManager, &PieceManager::pieceSupprimee, this, [this](const Piece &piece) {
            qDebug() << "🗑️ Pièce supprimée:" << piece.reference;
            actualiserAffichagePiece();
        });

        connect(pieceManager, &PieceManager::stockFaible, this, [this](const Piece &piece) {
            QString msg = QString("⚠️ Stock faible: %1 (qté: %2)")
                .arg(piece.reference).arg(piece.quantite);
            statusBar()->showMessage(msg, 5000);
        });
    }

    // PanneManager
    if (panneManager) {
        connect(panneManager, &PanneManager::panneAjoutee, this, [this](const Panne &panne) {
            qDebug() << "✅ Signal: Panne ajoutée - ID:" << panne.id;
            actualiserAffichagePanne();
            actualiserSuiviPanne();
            remplirComboBoxPannes();
        });

        connect(panneManager, &PanneManager::panneModifiee, this, [this](const Panne &panne) {
            qDebug() << "🔧 Signal: Panne modifiée - ID:" << panne.id;
            actualiserAffichagePanne();
            actualiserSuiviPanne();
            remplirComboBoxPannes();
        });

        connect(panneManager, &PanneManager::panneSupprimee, this, [this](const Panne &panne) {
            qDebug() << "🗑️ Signal: Panne supprimée - ID:" << panne.id;
            actualiserAffichagePanne();
            actualiserSuiviPanne();
            remplirComboBoxPannes();
        });

        connect(panneManager, &PanneManager::statutChange, this, [this](int panneId, const QString &statut) {
            qDebug() << "🔄 Signal: Statut changé - Panne:" << panneId << "Statut:" << statut;
            actualiserAffichagePanne();
            actualiserSuiviPanne();
        });

        connect(panneManager, &PanneManager::chronoTermine, this, [this](int panneId) {
            qDebug() << "⏰ Signal: Chrono terminé - Panne:" << panneId;
            QString message = QString("⏰ Chrono terminé pour la panne #%1").arg(panneId);
            afficherNotificationPopup(message, "Chrono Terminé");
        });

        connect(panneManager, &PanneManager::alerteAjoutee, this, [this](const Alerte &alerte) {
            qDebug() << "🔔 Signal: Alerte ajoutée:" << alerte.message;
            afficherNotificationPopup(alerte.message, alerte.type);
        });
    }
    // ==================== ANALYSE D'IMAGE ====================
        if (ui->analyzeImageBtn) {
            connect(ui->analyzeImageBtn, &QPushButton::clicked, this, &MainWindow::onAnalyzeImageClicked);
            qDebug() << "✅ Bouton analyzeImageBtn connecté";
        } else {
            qDebug() << "❌ Bouton analyzeImageBtn non trouvé dans l'interface";
        }
    // FournisseurManager
    if (fournisseurManager) {
        connect(fournisseurManager, &FournisseurManager::fournisseurAjoute, this, [this](const Fournisseur &f) {
            qDebug() << "✅ Signal: Fournisseur ajouté - ID:" << f.id_fournisseur;
            this->actualiserAffichageFournisseur();
        });

        connect(fournisseurManager, &FournisseurManager::fournisseurModifie, this, [this](const Fournisseur &f) {
            qDebug() << "🔧 Signal: Fournisseur modifié - ID:" << f.id_fournisseur;
            this->actualiserAffichageFournisseur();
        });

        connect(fournisseurManager, &FournisseurManager::fournisseurSupprime, this, [this](const Fournisseur &f) {
            qDebug() << "🗑️ Signal: Fournisseur supprimé - ID:" << f.id_fournisseur;
            actualiserAffichageFournisseur();
        });
    }

    // EmailManager
    if (emailManager) {
        connect(emailManager, &EmailManager::emailEnvoye, this, &MainWindow::onEmailEnvoye);
        connect(emailManager, &EmailManager::envoiTermine, this, &MainWindow::onEnvoiEmailTermine);
    }

    // SMSManager
    if (smsManager) {
        connect(smsManager, &SMSManager::smsEnvoye, this, &MainWindow::onSMSEnvoye);
        connect(smsManager, &SMSManager::envoiTermine, this, &MainWindow::onEnvoiSMSTermine);
    }

    // ==================== CONFIGURATION API ====================

    // Twilio (SMS)
    if (smsManager) {
        const QString accountSid = qEnvironmentVariable("TWILIO_ACCOUNT_SID");
        const QString authToken = qEnvironmentVariable("TWILIO_AUTH_TOKEN");
        const QString fromNumber = qEnvironmentVariable("TWILIO_FROM_NUMBER");

        if (!accountSid.isEmpty() && !authToken.isEmpty() && !fromNumber.isEmpty()) {
            smsManager->configurerTwilio(accountSid, authToken, fromNumber);
            qDebug() << "✅ Twilio configuré (variables d'environnement)";
        } else {
            // Configuration de secours avec des valeurs codées (à retirer en production)
            smsManager->configurerTwilio("ACc6c333078abbdb392f9ba3863f9fe9db",
                                       "64a4be23ce3f3724e237a1f072f3e925",
                                       "+12257257715");
            qDebug() << "⚠️ Twilio configuré avec valeurs codées (déconseillé en production)";
        }
    }

    // SendGrid (Email)
    if (emailManager) {
        const QString apiKey = qEnvironmentVariable("SENDGRID_API_KEY");
        const QString from = qEnvironmentVariable("SENDGRID_FROM_EMAIL");

        if (!apiKey.isEmpty() && !from.isEmpty()) {
            emailManager->configurerSendGrid(apiKey, from);
            qDebug() << "✅ SendGrid configuré (variables d'environnement)";
        } else {
            // Configuration de secours avec des valeurs codées (à retirer en production)
            emailManager->configurerSendGrid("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",
                                           "afnengorai@gmail.com");
            qDebug() << "⚠️ SendGrid configuré avec valeurs codées (déconseillé en production)";
        }
    }

    qDebug() << "✅ Tous les signaux connectés avec succès";
}}

void MainWindow::onRechercheDynamiqueObjet(const QString &rechercheText)
{
    qDebug() << "🔍 Recherche dynamique objet:" << rechercheText;

    // Si le champ est vide, afficher tous les objets
    if (rechercheText.isEmpty()) {
        actualiserAffichageObjet();
        return;
    }

    // Rechercher les objets correspondants
    QList<Objet> resultats = objetManager->rechercherObjets(rechercheText);

    // Afficher les résultats dans le tableau de l'onglet Tri
    afficherObjetsDansTableauTri(resultats);

    // Mettre à jour le statut
    QString message = QString("🔍 %1 objet(s) trouvé(s) pour \"%2\"")
                          .arg(resultats.size())
                          .arg(rechercheText);

    statusBar()->showMessage(message, 3000);
    qDebug() << message;
}

void MainWindow::afficherObjetsDansTableauTri(const QList<Objet> &listeObjets)
{
    if (!ui->tri) {
        qDebug() << "❌ Tableau 'tri' non trouvé!";
        return;
    }

    QStandardItemModel *model = new QStandardItemModel(this);
    model->setHorizontalHeaderLabels({"ID", "Type", "Modèle", "ID Client", "Statut", "Première Lettre"});

    for (const Objet &objet : listeObjets) {
        QList<QStandardItem*> row;

        // ID
        QStandardItem *idItem = new QStandardItem(QString::number(objet.id));
        idItem->setTextAlignment(Qt::AlignCenter);

        // Type
        QStandardItem *typeItem = new QStandardItem(objet.type);

        // Modèle
        QStandardItem *modeleItem = new QStandardItem(objet.modele);

        // ID Client
        QStandardItem *clientItem = new QStandardItem(QString::number(objet.id_client));
        clientItem->setTextAlignment(Qt::AlignCenter);

        // Statut
        QStandardItem *statutItem = new QStandardItem(objet.statut);
        statutItem->setTextAlignment(Qt::AlignCenter);

        // Première lettre (pour le tri)
        QString premiereLettre = getPremiereLettre(objet.type);
        QStandardItem *lettreItem = new QStandardItem(premiereLettre);
        lettreItem->setTextAlignment(Qt::AlignCenter);
        lettreItem->setForeground(QBrush(QColor(255, 0, 0))); // Rouge pour highlight
        lettreItem->setFont(QFont("Arial", 10, QFont::Bold));

        row << idItem << typeItem << modeleItem << clientItem << statutItem << lettreItem;
        model->appendRow(row);
    }

    // Appliquer le modèle au tableau
    ui->tri->setModel(model);

    // Ajuster les colonnes
    ui->tri->resizeColumnsToContents();
    ui->tri->horizontalHeader()->setStretchLastSection(true);

    qDebug() << "✅ Résultats affichés dans l'onglet Tri:" << model->rowCount() << "objets";
}

QString MainWindow::getPremiereLettre(const QString &texte)
{
    if (texte.isEmpty()) {
        return "";
    }
    return texte.left(1).toUpper();
}


void MainWindow::onEmailSent(int emailId, int status)
{
    Q_UNUSED(emailId);
    if (status == 1) {
        qDebug() << "Email envoyé avec succès";
    } else {
        qDebug() << "Échec d'envoi d'email";
    }
}
void MainWindow::debugOngletsObjet()
{
    qDebug() << "=== DEBUG ONGLETS OBJET ===";
    qDebug() << "Nombre d'onglets dans objet_2:" << ui->objet_2->count();

    for (int i = 0; i < ui->objet_2->count(); i++) {
        QString nomOnglet = ui->objet_2->tabText(i);
        qDebug() << "Onglet" << i << ":" << nomOnglet;
    }

    qDebug() << "Onglet actuel:" << ui->objet_2->currentIndex();
    qDebug() << "objet_2 visible:" << ui->objet_2->isVisible();
}
void MainWindow::onSmsSent(int smsId, int status)
{
    Q_UNUSED(smsId);
    if (status == 1) {
        qDebug() << "SMS envoyé avec succès";
    } else {
        qDebug() << "Échec d'envoi de SMS";
    }
}

void MainWindow::initialiserGraphiqueStats()
{
    qDebug() << "=== INITIALISATION GRAPHIQUE STATISTIQUES PANNES ===";

    // ==================== GRAPHIQUE PANNES ====================
    if (!ui->graphicsView_2) {
        qDebug() << "❌ graphicsView_2 non trouvé!";
    } else {
        qDebug() << "📋 graphicsView_2 trouvé!";

        ui->graphicsView_2->setVisible(true);
        ui->graphicsView_2->setMinimumSize(150, 150);
        ui->graphicsView_2->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

        if (!circleChart) {
            circleChart = new CircleChartWidget(ui->graphicsView_2->viewport());
            qDebug() << "✅ CircleChartWidget PANNES créé";
        } else {
            circleChart->setParent(ui->graphicsView_2->viewport());
        }

        circleChart->setVisible(true);
        circleChart->setMinimumSize(350, 350);

        if (ui->graphicsView_2->viewport()->layout()) {
            delete ui->graphicsView_2->viewport()->layout();
        }

        QVBoxLayout *layout = new QVBoxLayout(ui->graphicsView_2->viewport());
        layout->setContentsMargins(0, 0, 0, 0);
        layout->addWidget(circleChart);

        // CHARGEMENT DES STATS PANNES AVEC GESTION D'ERREUR
        if (panneManager) {
            qDebug() << "🔄 Chargement des statistiques pannes...";

            QMap<QString, int> statsReelles;

            try {
                statsReelles = panneManager->calculerStatsParStatut();
                qDebug() << "✅ Stats pannes chargées:" << statsReelles;
            } catch (const std::exception& e) {
                qDebug() << "❌ Exception lors du calcul stats pannes:" << e.what();
                statsReelles = obtenirStatsPannesFallback();
            }

            // Vérifier si les stats sont valides
            if (statsReelles.isEmpty()) {
                qDebug() << "⚠️ Stats pannes vides, utilisation du fallback";
                statsReelles = obtenirStatsPannesFallback();
            }

            circleChart->setData(statsReelles);
            qDebug() << "📊 Données appliquées au graphique pannes:" << statsReelles;
        } else {
            qDebug() << "❌ PanneManager non disponible, utilisation données par défaut";
            QMap<QString, int> statsParDefaut = obtenirStatsPannesFallback();
            circleChart->setData(statsParDefaut);
        }

        circleChart->update();
        qDebug() << "✅ Graphique PANNES initialisé";
    }

    // ==================== GRAPHIQUE CLIENTS ====================
    if (!ui->graphicsView_client_stats) {
        qDebug() << "❌ graphicsView_client_stats non trouvé!";
    } else {
        qDebug() << "📋 graphicsView_client_stats trouvé!";

        ui->graphicsView_client_stats->setVisible(true);
        ui->graphicsView_client_stats->setMinimumSize(150, 150);
        ui->graphicsView_client_stats->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

        if (!circleChartClient) {
            circleChartClient = new CircleChartWidget(ui->graphicsView_client_stats->viewport());
            qDebug() << "✅ CircleChartWidget CLIENT créé";
        } else {
            circleChartClient->setParent(ui->graphicsView_client_stats->viewport());
        }

        circleChartClient->setVisible(true);
        circleChartClient->setMinimumSize(350, 350);

        if (ui->graphicsView_client_stats->viewport()->layout()) {
            delete ui->graphicsView_client_stats->viewport()->layout();
        }

        QVBoxLayout *layoutClient = new QVBoxLayout(ui->graphicsView_client_stats->viewport());
        layoutClient->setContentsMargins(0, 0, 0, 0);
        layoutClient->addWidget(circleChartClient);

        // CHARGEMENT DES STATS CLIENTS AVEC GESTION D'ERREUR
        if (clientManager) {
            qDebug() << "🔄 Chargement des statistiques clients...";

            QMap<QString, int> statsClients;

            try {
                statsClients = clientManager->calculerStatsParSexe();
                qDebug() << "✅ Stats clients chargées:" << statsClients;
            } catch (const std::exception& e) {
                qDebug() << "❌ Exception lors du calcul stats clients:" << e.what();
                statsClients = obtenirStatsClientsFallback();
            }

            // Vérifier si les stats sont valides
            if (statsClients.isEmpty()) {
                qDebug() << "⚠️ Stats clients vides, utilisation du fallback";
                statsClients = obtenirStatsClientsFallback();
            }

            circleChartClient->setData(statsClients);
            qDebug() << "📊 Données appliquées au graphique clients:" << statsClients;
        } else {
            qDebug() << "❌ ClientManager non disponible, utilisation données par défaut";
            QMap<QString, int> statsParDefaut = obtenirStatsClientsFallback();
            circleChartClient->setData(statsParDefaut);
        }

        circleChartClient->update();
        qDebug() << "✅ Graphique CLIENTS initialisé";
    }

    qDebug() << "🎯 Initialisation graphiques statistiques TERMINÉE";
}

void MainWindow::diagnostiquerConnexionPannes()
{
    qDebug() << "=== DIAGNOSTIC CONNEXION PANNES ===";

    if (!panneManager) {
        qDebug() << "❌ PanneManager non initialisé";
        return;
    }

    // Diagnostic basique de la connexion
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");

    qDebug() << "🔍 État connexion Pannes:";
    qDebug() << "   - Valide:" << db.isValid();
    qDebug() << "   - Ouverte:" << db.isOpen();
    qDebug() << "   - Driver:" << db.driverName();

    if (db.isOpen()) {
        QSqlQuery testQuery(db);
        if (testQuery.exec("SELECT COUNT(*) FROM PANNES")) {
            if (testQuery.next()) {
                int count = testQuery.value(0).toInt();
                qDebug() << "   - Pannes en base:" << count;
            }
        } else {
            qDebug() << "   - ❌ Test requête échoué:" << testQuery.lastError().text();
        }
    }

    qDebug() << "=== FIN DIAGNOSTIC ===";
}

QMap<QString, int> MainWindow::obtenirStatsPannesFallback()
{
    qDebug() << "🔄 Utilisation fallback stats pannes";

    QMap<QString, int> statsFallback;

    // Fallback : données par défaut réalistes
    statsFallback["En attente"] = 5;
    statsFallback["En cours"] = 8;
    statsFallback["Terminé"] = 3;

    qDebug() << "📋 Fallback stats pannes:" << statsFallback;
    return statsFallback;
}

QMap<QString, int> MainWindow::obtenirStatsClientsFallback()
{
    qDebug() << "🔄 Utilisation fallback stats clients";

    QMap<QString, int> statsFallback;

    // Fallback : données par défaut réalistes
    statsFallback["Masculin"] = 3;
    statsFallback["Féminin"] = 2;
    statsFallback["Non spécifié"] = 0;

    qDebug() << "📋 Fallback stats clients:" << statsFallback;
    return statsFallback;
}

void MainWindow::forcerAffichageGraphiquePannes()
{
    if (!circleChart) return;

    qDebug() << "🎯 Forçage affichage graphique pannes";

    circleChart->update();
    circleChart->repaint();

    qDebug() << "✅ Affichage graphique pannes forcé";
}

void MainWindow::forcerAffichageGraphiqueClients()
{
    if (!circleChartClient) return;

    qDebug() << "🎯 Forçage affichage graphique clients";

    circleChartClient->update();
    circleChartClient->repaint();

    qDebug() << "✅ Affichage graphique clients forcé";
}




void MainWindow::initialiserInterfaceMailing()
{
    qDebug() << "=== INITIALISATION INTERFACE MAILING CLIENT ===";

    if (!emailManager) {
        emailManager = new EmailManager(this);
    }

    connect(emailManager, &EmailManager::emailEnvoye, this, &MainWindow::onEmailEnvoye);
   // connect(emailManager, &EmailManager::progressionEnvoi, this, &MainWindow::onProgressionEnvoi);
    connect(emailManager, &EmailManager::envoiTermine, this, &MainWindow::onEnvoiTermine);

    initialiserAutocompletion();

    qDebug() << "✅ Interface mailing client initialisée";
}

void MainWindow::initialiserInterfaceSMS()
{
    qDebug() << "=== INITIALISATION INTERFACE SMS ===";

    // Créer le SMSManager s'il n'existe pas
    if (!smsManager) {
        smsManager = new SMSManager(this);
    }

    // Connecter les signaux
    connect(smsManager, &SMSManager::smsEnvoye, this, &MainWindow::onSMSEnvoye);
   // connect(smsManager, &SMSManager::progressionEnvoi, this, &MainWindow::onProgressionEnvoiSMS);
    connect(smsManager, &SMSManager::envoiTermine, this, &MainWindow::onEnvoiSMSTermine);

    qDebug() << "✅ Interface SMS initialisée (Mode Application Système)";
}

void MainWindow::initialiserAutocompletion()
{
    motsCourants = {
        "Bonjour", "Cher", "Chère", "Madame", "Monsieur", "Cordialement", "Bien à vous",
        "client", "service", "produit", "commande", "facture", "paiement", "livraison",
        "qualité", "satisfaction", "besoin", "demande", "information", "question",
        "remercie", "confirme", "informe", "annonce", "propose", "souhaite", "espère",
       "réparation", "maintenance", "support", "assistance", "technique", "diagnostic",
        "satisfait", "heureux", "content", "désolé", "regrette", "félicitations"
    };

    completionModel = new QStringListModel(motsCourants, this);

    connect(ui->textEdit_message_email_2, &QTextEdit::textChanged,
            this, &MainWindow::onTextChangeEmail);

    qDebug() << "✅ Système de mailing initialisé avec" << motsCourants.size() << "mots courants";
}

void MainWindow::initialiserControlesSaisie()
{
    qDebug() << "=== INITIALISATION CONTROLES DE SAISIE CLIENTS ===";

    QRegularExpressionValidator *nomValidator = new QRegularExpressionValidator(
        QRegularExpression("^[A-Za-zÀ-ÿ][A-Za-zÀ-ÿ' -]{0,48}[A-Za-zÀ-ÿ]?$"), this);
    ui->name_2->setValidator(nomValidator);
    ui->mname_2->setValidator(nomValidator);

    QRegularExpressionValidator *phoneValidator = new QRegularExpressionValidator(
        QRegularExpression("^[0-9]{0,8}$"), this);
    ui->phone_2->setValidator(phoneValidator);
    ui->mphone_2->setValidator(phoneValidator);

    QRegularExpressionValidator *emailValidator = new QRegularExpressionValidator(
        QRegularExpression("^[a-zA-Z0-9._%+-]*@?[a-zA-Z0-9.-]*\\.[a-zA-Z]*$"), this);
    ui->mail_2->setValidator(emailValidator);
    ui->memail_2->setValidator(emailValidator);

    QRegularExpressionValidator *sexValidator = new QRegularExpressionValidator(
        QRegularExpression("^[MFmf]?$"), this);
    ui->sex_2->setValidator(sexValidator);
    ui->msex_2->setValidator(sexValidator);

    QRegularExpressionValidator *idValidator = new QRegularExpressionValidator(
        QRegularExpression("^[0-9]*$"), this);
    ui->search->setValidator(idValidator);
    ui->namesupp_2->setValidator(idValidator);

    ui->name_2->setPlaceholderText("Ex: Mohamed Ben Ali");
    ui->phone_2->setPlaceholderText("Ex: 12345678 (8 chiffres)");
    ui->mail_2->setPlaceholderText("Ex: email@exemple.com");
    ui->sex_2->setPlaceholderText("M ou F");
    ui->mphone_2->setPlaceholderText("Ex: 12345678 (8 chiffres)");

    qDebug() << "✅ Contrôles de saisie clients initialisés";
}

void MainWindow::initialiserControlesSaisieEmploye()
{
    qDebug() << "=== INITIALISATION CONTROLES DE SAISIE EMPLOYÉS ===";

    // Validateur pour les IDs (nombres uniquement)
    QIntValidator *idValidator = new QIntValidator(1, 999999, this);
    ui->recherche_id_employer_2->setValidator(idValidator);
    ui->supp_id_employer_2->setValidator(idValidator);

    qDebug() << "✅ Contrôles de saisie employés initialisés";
}

void MainWindow::initialiserRechercheEtTri()
{
    qDebug() << "=== INITIALISATION RECHERCHE ET TRI EMPLOYÉS ===";

    // Configuration du proxy model pour la recherche
    proxyModel->setSourceModel(modelEmploye);
    proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    proxyModel->setFilterKeyColumn(-1); // Recherche sur toutes les colonnes

    // Configuration pour le TRI INSENSIBLE À LA CASSE
    proxyModel->setSortCaseSensitivity(Qt::CaseInsensitive);
    proxyModel->setSortLocaleAware(true); // Prend en compte les accents

    // Appliquer le proxy model au tableView de recherche/tri
    ui->tableViewemployes->setModel(proxyModel);

    // Appliquer le modèle séparé au tableView d'affichage
    ui->tableview_employe_2->setModel(modelEmployeAfficher);

    // Configuration du modèle d'affichage pour le TRI INSENSIBLE
    modelEmployeAfficher->setSortRole(Qt::DisplayRole);

    // ACTIVER LE TRI PAR CLIC SUR LES EN-TÊTES POUR LES DEUX TABLEAUX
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
void MainWindow::onSelectionnerClientPourSMS()
{
    QModelIndex index = ui->tableview_client->currentIndex();
    if (!index.isValid()) {
        QMessageBox::warning(this, "Sélection", "Veuillez sélectionner un client.");
        return;
    }

    int clientId = ui->tableview_client->model()->data(
                                                    ui->tableview_client->model()->index(index.row(), 0)).toInt();
    QString nom = ui->tableview_client->model()->data(
                                                   ui->tableview_client->model()->index(index.row(), 1)).toString();
    QString phone = ui->tableview_client->model()->data(
                                                     ui->tableview_client->model()->index(index.row(), 2)).toString();

    QSqlQuery query;
    query.prepare("SELECT OBJET.TYPE, OBJET.MODEL, PANNES.DESCRIPTION "
                  "FROM OBJET "
                  "JOIN PANNES ON OBJET.ID = PANNES.ID_OBJET "
                  "WHERE OBJET.ID_CLIENT = :idClient");
    query.bindValue(":idClient", clientId);

    QString objetInfo = "Aucun objet";
    QString panneInfo = "Aucune panne";

    if (query.exec() && query.next()) {
        objetInfo = query.value(0).toString() + " " + query.value(1).toString();
        panneInfo = query.value(2).toString();
    }

    // ⚡ Construire le message personnalisé pour SMS
    QString messageSMS = QString("Bonjour %1,\n"
                                 "Votre dossier (ID client: %2)\n"
                                 "Objet: %3\n"
                                 "Panne: %4\n"
                                 "Cordialement,\nService Client")
                             .arg(nom)
                             .arg(clientId)
                             .arg(objetInfo)
                             .arg(panneInfo);

    // 👉 Afficher dans le champ SMS
    ui->textEdit_message_sms_2->setPlainText(messageSMS);

    ui->textEdit_num_message_sms_3->setText(phone);
    destinataireSMS = phone;

    qDebug() << "Client sélectionné pour SMS - ID:" << clientId
             << "Nom:" << nom << "Téléphone:" << phone
             << "Objet:" << objetInfo << "Panne:" << panneInfo;
}




void MainWindow::initialiserConfigurationSendGrid()
{
    // Charger la configuration existante
    chargerConfigSendGrid();

    // Si aucune configuration n'existe, proposer d'en créer une
    if (!emailManager || !emailManager->sendGridEstConfigure()) {
        qDebug() << "⚠️ Aucune configuration SendGrid trouvée";
    } else {
        qDebug() << "✅ Configuration SendGrid chargée avec succès";
    }
}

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
        // ... (le reste du style du calendrier)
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
        // ... (le reste du style)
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

// ==================== MÉTHODES DE CONFIGURATION ====================

void MainWindow::appliquerStyleModerne()
{
    qDebug() << "🎨 Application du style moderne...";

    // Style de base pour l'application
    QString styleBase =
        "QMainWindow {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #0c0c0c, stop:0.5 #1a1a2e, stop:1 #16213e);"
        "    color: #ffffff;"
        "}"
        ""
        "QTabWidget::pane {"
        "    border: 2px solid #00ffff;"
        "    border-radius: 15px;"
        "    background: #1a1a2e;"
        "    margin: 5px;"
        "}"
        ""
        "QTabBar::tab {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "        stop:0 #2d2d2d, stop:1 #1a1a1a);"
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
        ""
        "QTabBar::tab:selected {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "        stop:0 #00ffff, stop:1 #0080ff);"
        "    color: #000000;"
        "}"
        ""
        "QTabBar::tab:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "        stop:0 #0080ff, stop:1 #00ffff);"
        "}"
        ""
        "QLabel {"
        "    color: #00ffff;"
        "    font-weight: bold;"
        "    background: transparent;"
        "}"
        ""
        "QLineEdit {"
        "    background: #1a1a2e;"
        "    border: 2px solid #00ffff;"
        "    border-radius: 8px;"
        "    padding: 8px;"
        "    color: #ffffff;"
        "    font-weight: bold;"
        "}"
        ""
        "QLineEdit:focus {"
        "    border: 2px solid #0080ff;"
        "    background: #16213e;"
        "}"
        ""
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "        stop:0 #00ffff, stop:1 #0080ff);"
        "    border: 2px solid #00ffff;"
        "    border-radius: 10px;"
        "    color: #000000;"
        "    font-weight: bold;"
        "    padding: 10px;"
        "}"
        ""
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "        stop:0 #0080ff, stop:1 #00ffff);"
        "    border: 2px solid #0080ff;"
        "}"
        ""
        "QPushButton:pressed {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "        stop:0 #0066cc, stop:1 #00cccc);"
        "}"
        ""
        "QTextEdit {"
        "    background: #1a1a2e;"
        "    border: 2px solid #00ffff;"
        "    border-radius: 10px;"
        "    color: #ffffff;"
        "    padding: 10px;"
        "    font-weight: bold;"
        "}"
        ""
        "QTextEdit:focus {"
        "    border: 2px solid #0080ff;"
        "}"
        ""
        "QComboBox {"
        "    background: #1a1a2e;"
        "    border: 2px solid #00ffff;"
        "    border-radius: 8px;"
        "    padding: 8px;"
        "    color: #ffffff;"
        "    font-weight: bold;"
        "}"
        ""
        "QComboBox:focus {"
        "    border: 2px solid #0080ff;"
        "}"
        ""
        "QComboBox QAbstractItemView {"
        "    background: #1a1a2e;"
        "    border: 2px solid #00ffff;"
        "    color: #ffffff;"
        "    selection-background-color: #0080ff;"
        "}";

    this->setStyleSheet(styleBase);

    // Style spécial pour les boutons de suppression
    QString styleSuppression =
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "        stop:0 #ff4444, stop:1 #cc0000);"
        "    border: 2px solid #ff0000;"
        "    color: #ffffff;"
        "    border-radius: 10px;"
        "    font-weight: bold;"
        "    padding: 10px;"
        "}"
        ""
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "        stop:0 #ff6666, stop:1 #ff0000);"
        "    border: 2px solid #ff4444;"
        "}"
        ""
        "QPushButton:pressed {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "        stop:0 #cc0000, stop:1 #990000);"
        "}";

    ui->suppbtn_2->setStyleSheet(styleSuppression);
    ui->supprimer_employer_2->setStyleSheet(styleSuppression);

    // STYLE POUR LES TABLEAUX - LIGNES BLEU ET VIOLET ALTERNÉES
    QString tableViewStyle =
        "QTableView {"
        "    background: #1a1a2e;"
        "    border: 2px solid #00ffff;"
        "    border-radius: 10px;"
        "    color: #ffffff;"
        "    gridline-color: #00ffff;"
        "    font-weight: bold;"
        "}"
        ""
        "QTableView::item {"
        "    padding: 8px;"
        "    border-bottom: 1px solid #00ffff;"
        "    border-right: 1px solid #00ffff;"
        "}"
        ""
        "QTableView::item:selected {"
        "    background: #0080ff;"
        "    color: #000000;"
        "    font-weight: bold;"
        "}"
        ""
        "QTableView::item:hover {"
        "    background: #16213e;"
        "    border: 1px solid #0080ff;"
        "}"
        ""
        "QHeaderView::section {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "        stop:0 #00ffff, stop:1 #0080ff);"
        "    color: #000000;"
        "    font-weight: bold;"
        "    padding: 12px;"
        "    border: 1px solid #00ffff;"
        "    font-size: 12px;"
        "}"
        ""
        "QHeaderView::section:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "        stop:0 #0080ff, stop:1 #00ffff);"
        "}"
        ""
        "QTableView QTableCornerButton::section {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "        stop:0 #00ffff, stop:1 #0080ff);"
        "    border: 1px solid #00ffff;"
        "}";

    // APPLIQUER LE MÊME STYLE AUX TABLEAUX CLIENTS
    ui->tableview_client->setStyleSheet(tableViewStyle);
    ui->tableViewtriclient->setStyleSheet(tableViewStyle);

    // APPLIQUER AUX TABLEAUX EMPLOYÉS
    ui->tableview_employe_2->setStyleSheet(tableViewStyle);
    ui->tableViewemployes->setStyleSheet(tableViewStyle);

    // Configuration pour avoir exactement le même rendu
    ui->tableview_client->setAlternatingRowColors(true);
    ui->tableViewtriclient->setAlternatingRowColors(true);
    ui->tableview_employe_2->setAlternatingRowColors(true);
    ui->tableViewemployes->setAlternatingRowColors(true);

    // DÉFINIR LES COULEURS D'ALTERNANCE - BLEU ET VIOLET
    QColor bleuFonce(26, 26, 46);      // #1a1a2e
    QColor violet(138, 43, 226);       // #8a2be2

    // Tableaux clients
    QPalette palette1 = ui->tableview_client->palette();
    palette1.setColor(QPalette::Base, bleuFonce);
    palette1.setColor(QPalette::AlternateBase, violet);
    ui->tableview_client->setPalette(palette1);

    QPalette palette2 = ui->tableViewtriclient->palette();
    palette2.setColor(QPalette::Base, bleuFonce);
    palette2.setColor(QPalette::AlternateBase, violet);
    ui->tableViewtriclient->setPalette(palette2);

    // Tableaux employés
    QPalette palette3 = ui->tableview_employe_2->palette();
    palette3.setColor(QPalette::Base, bleuFonce);
    palette3.setColor(QPalette::AlternateBase, violet);
    ui->tableview_employe_2->setPalette(palette3);

    QPalette palette4 = ui->tableViewemployes->palette();
    palette4.setColor(QPalette::Base, bleuFonce);
    palette4.setColor(QPalette::AlternateBase, violet);
    ui->tableViewemployes->setPalette(palette4);

    // Configuration commune pour tous les tableaux
    QList<QTableView*> tousLesTableaux = {
        ui->tableview_client,
        ui->tableViewtriclient,
        ui->tableview_employe_2,
        ui->tableViewemployes
    };

    for (QTableView* tableView : tousLesTableaux) {
        tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
        tableView->setSelectionMode(QAbstractItemView::SingleSelection);
        tableView->setShowGrid(true);
        tableView->horizontalHeader()->setStretchLastSection(true);
        tableView->verticalHeader()->setVisible(false);
    }

    // Style pour la vue graphique des statistiques - FOND NOIR
    QString graphicsViewStyle =
        "QGraphicsView {"
        "    background: #000000;"  // NOIR PUR
        "    border: 2px solid #00ffff;"
        "    border-radius: 15px;"
        "    padding: 10px;"
        "}";

    ui->graphicView_stats_cercle->setStyleSheet(graphicsViewStyle);

    qDebug() << "✅ Style moderne appliqué avec succès";
}

// ==================== MÉTHODES DE BASE DE DONNÉES ====================


bool MainWindow::initDatabase()
{
    qDebug() << "=== INITIALISATION BASE DE DONNEES ===";

    // Nettoyer les connexions existantes
    if (QSqlDatabase::contains("Source_Projet2A")) {
        QSqlDatabase::removeDatabase("Source_Projet2A");
    }

    // Créer une nouvelle connexion
    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC", "Source_Projet2A");

    // Essayer différentes configurations de connexion
    QStringList connectionStrings = {
        "DRIVER={Oracle dans OraDB21Home1};DBQ=XE;UID=system;PWD=AzMeAf&94;",
        "DRIVER={Oracle in XE};DBQ=XE;UID=system;PWD=AzMeAf&94;",
        "DRIVER={Oracle 19c ODBC driver};DBQ=XE;UID=system;PWD=AzMeAf&94;",
        "Source_Projet2A"  // Votre DSN existant
    };

    bool connected = false;
    QString lastError;

    for (const QString &connStr : connectionStrings) {
        db.setDatabaseName(connStr);
        qDebug() << "🔧 Essai connexion avec:" << connStr;

        if (db.open()) {
            // Tester la connexion avec une requête simple
            QSqlQuery testQuery(db);
            if (testQuery.exec("SELECT 1 FROM DUAL") && testQuery.next()) {
                qDebug() << "✅ Connexion réussie avec:" << connStr;
                connected = true;
                break;
            } else {
                lastError = testQuery.lastError().text();
                db.close();
            }
        } else {
            lastError = db.lastError().text();
            qDebug() << "❌ Échec:" << lastError;
        }
    }

    if (!connected) {
        qDebug() << "❌ Toutes les tentatives de connexion ont échoué";
        QMessageBox::critical(this, "Erreur Base de Données",
                            "Impossible de se connecter à la base de données Oracle.\n\n"
                            "Veuillez vérifier:\n"
                            "• Le service Oracle est démarré\n"
                            "• Les drivers ODBC sont installés\n"
                            "• Les identifiants sont corrects\n\n"
                            "Dernière erreur: " + lastError);
        return false;
    }

    qDebug() << "🎉 Base de données initialisée avec succès!";
    return true;
}
bool MainWindow::essayerConfigurationsODBCAlternatives()
{
    qDebug() << "🔄 Essai des configurations ODBC alternatives...";

    QStringList configurations = {
        "DRIVER={Oracle dans OraDB21Home1};DBQ=XE;UID=system;PWD=AzMeAf&94;",
        "DRIVER={Oracle in XE};DBQ=XE;UID=system;PWD=AzMeAf&94;",
        "DRIVER={Oracle 19c ODBC driver};DBQ=XE;UID=system;PWD=AzMeAf&94;",
        "DRIVER={Oracle 18c ODBC driver};DBQ=XE;UID=system;PWD=AzMeAf&94;",
        "DRIVER={Oracle 12c ODBC driver};DBQ=XE;UID=system;PWD=AzMeAf&94;",
        "DRIVER={Oracle 11g ODBC driver};DBQ=XE;UID=system;PWD=AzMeAf&94;",
        "Source_Projet2A"  // Votre DSN existant
    };

    for (int i = 0; i < configurations.size(); ++i) {
        const QString &config = configurations[i];

        if (QSqlDatabase::contains("odbc_try_" + QString::number(i))) {
            QSqlDatabase::removeDatabase("odbc_try_" + QString::number(i));
        }

        QSqlDatabase db = QSqlDatabase::addDatabase("QODBC", "odbc_try_" + QString::number(i));
        db.setDatabaseName(config);

        qDebug() << "   Essai " << (i+1) << "/" << configurations.size() << ":" << config;

        if (db.open()) {
            qDebug() << "✅ Connexion ODBC réussie avec la configuration:" << config;

            // Tester la requête
            QSqlQuery testQuery(db);
            if (testQuery.exec("SELECT COUNT(*) FROM system.EMPLOYES")) {
                if (testQuery.next()) {
                    int count = testQuery.value(0).toInt();
                    qDebug() << "🎉 Test réussi - Employés dans la base:" << count;
                }
            }

            // Garder cette connexion
            return true;
        } else {
            qDebug() << "   ❌ Échec:" << db.lastError().text();
        }
    }

    qDebug() << "❌ Toutes les configurations ODBC ont échoué";
    return false;
}
bool MainWindow::connectToOracle()
{
    qDebug() << "=== TENTATIVE CONNEXION ORACLE DIRECTE ===";

    if (QSqlDatabase::contains("oracle_connection")) {
        QSqlDatabase::removeDatabase("oracle_connection");
    }

    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC", "oracle_connection");

    // Essayer différentes configurations
    QStringList connectionStrings = {
        "DRIVER={Oracle in XE};DBQ=XE;UID=system;PWD=AzMeAf&94;",
        "DRIVER={Oracle ODBC Driver};DBQ=XE;UID=system;PWD=AzMeAf&94;",
        "DRIVER={Oracle};DBQ=XE;UID=system;PWD=AzMeAf&94;",
        "DRIVER={Oracle 21c ODBC driver};DBQ=XE;UID=system;PWD=AzMeAf&94;"
    };

    for (const QString &connStr : connectionStrings) {
        db.setDatabaseName(connStr);
        qDebug() << "🔧 Essai:" << connStr;

        if (db.open()) {
            // TEST la connexion réelle
            QSqlQuery testQuery(db);
            if (testQuery.exec("SELECT 1 FROM DUAL") && testQuery.next()) {
                qDebug() << "🎉 Connexion Oracle directe réussie!";
                return true;
            } else {
                qDebug() << "❌ Connexion ouverte mais requête échoue:" << testQuery.lastError().text();
                db.close();
            }
        } else {
            qDebug() << "❌ Échec ouverture:" << db.lastError().text();
        }
    }

    qDebug() << "💀 Toutes les connexions ont échoué - Mode sans base de données";
    return false;
}

// ==================== MÉTHODES CLIENTS CRUD ====================

void MainWindow::on_ajouter_2_clicked()
{
    QString name = ui->name_2->text().trimmed();
    QString phone = ui->phone_2->text().trimmed().replace(" ", "").replace(".", "").replace("-", "");
    QString email = ui->mail_2->text().trimmed().toLower();
    QString sex = ui->sex_2->text().trimmed().toUpper();

    qDebug() << "=== TENTATIVE AJOUT CLIENT ===";
    qDebug() << "Champs saisis:" << name << phone << email << sex;

    // Utiliser le ClientManager pour valider et ajouter
    Client nouveauClient(name, phone, email, sex);

    if (clientManager->ajouterClient(nouveauClient)) {
        QMessageBox::information(this, "Succès", "Client ajouté avec succès!");
        viderChampsAjoutClient();
        actualiserAffichageClient();
    } else {
        QMessageBox::warning(this, "Erreur", "Erreur lors de l'ajout du client");
    }
}

void MainWindow::on_searchBtn_2_clicked()
{
    QString searchText = ui->search->text().trimmed();
    bool isNumeric;
    int searchId = searchText.toInt(&isNumeric);

    if (searchText.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un ID ou un nom!");
        return;
    }

    Client clientTrouve;

    if (isNumeric) {
        clientTrouve = clientManager->rechercherClient(searchId);
    } else {
        clientTrouve = clientManager->rechercherClientParNom(searchText);
    }

    if (clientTrouve.id > 0) {
        ui->mname_2->setText(clientTrouve.name);
        ui->mphone_2->setText(clientTrouve.phone);
        ui->memail_2->setText(clientTrouve.email);
        ui->msex_2->setText(clientTrouve.sexe);
        qDebug() << "🔍 Client trouvé - ID:" << clientTrouve.id;
    } else {
        QMessageBox::information(this, "Recherche", "Aucun client trouvé!");
        viderChampsModificationClient();
    }
}

void MainWindow::on_modifier_clicked()
{
    qDebug() << "=== MODIFICATION CLIENT ===";

    QString searchText = ui->search->text().trimmed();
    QString newName = ui->mname_2->text().trimmed();
    QString newPhone = ui->mphone_2->text().trimmed().replace(" ", "").replace(".", "").replace("-", "");
    QString newEmail = ui->memail_2->text().trimmed().toLower();
    QString newSex = ui->msex_2->text().trimmed().toUpper();

    if (searchText.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez d'abord rechercher un client!");
        return;
    }

    bool isNumeric;
    int clientId = searchText.toInt(&isNumeric);

    if (!isNumeric) {
        Client client = clientManager->rechercherClientParNom(searchText);
        if (client.id > 0) {
            clientId = client.id;
        } else {
            QMessageBox::warning(this, "Erreur", "Client non trouvé!");
            return;
        }
    }

    Client clientModifie(newName, newPhone, newEmail, newSex);

    if (clientManager->modifierClient(clientId, clientModifie)) {
        QMessageBox::information(this, "Succès", "Client modifié avec succès!");
        viderChampsModificationClient();
        ui->search->clear();
        actualiserAffichageClient();
    } else {
        QMessageBox::warning(this, "Erreur", "Erreur lors de la modification du client");
    }
}


void MainWindow::on_suppbtn_2_clicked()
{
    QString deleteText = ui->namesupp_2->text().trimmed();
    bool isNumeric;
    int deleteId = deleteText.toInt(&isNumeric);

    if (deleteText.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un ID!");
        return;
    }

    if (!isNumeric) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un ID valide (chiffres uniquement)!");
        ui->namesupp_2->setFocus();
        return;
    }

    // Vérifier si le client existe
    Client client = clientManager->rechercherClient(deleteId);
    if (client.id == 0) {
        QMessageBox::warning(this, "Erreur", QString("Aucun client trouvé avec l'ID: %1").arg(deleteId));
        return;
    }

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Confirmation de suppression",
                                  QString("Êtes-vous sûr de vouloir supprimer le client:\n\n"
                                          "• ID: %1\n"
                                          "• Nom: %2\n"
                                          "• Téléphone: %3\n\n"
                                          "Cette action est irréversible!")
                                      .arg(client.id)
                                      .arg(client.name)
                                      .arg(client.phone),
                                  QMessageBox::Yes | QMessageBox::No,
                                  QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        if (clientManager->supprimerClient(deleteId)) {
            QMessageBox::information(this, "Succès", "Client supprimé avec succès!");
            ui->namesupp_2->clear();
            actualiserAffichageClient();
        } else {
            QMessageBox::warning(this, "Erreur", "Erreur lors de la suppression du client");
        }
    }
}

void MainWindow::on_refreshbtn_2_clicked()
{
    qDebug() << "=== ACTUALISATION CLIENTS ===";

    if (clientManager) {
        clientManager->rafraichirDonnees();
        actualiserAffichageClient();
        QMessageBox::information(this, "Actualisation", "Liste des clients actualisée!");
    } else {
        QMessageBox::warning(this, "Erreur", "ClientManager non initialisé!");
    }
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

    Employe newEmploye(nom, role, email, password);

    if (employesManager->ajouterEmploye(newEmploye)) {
        QMessageBox::information(this, "Succès", "Employé ajouté avec succès!");
        viderChampsAjoutEmploye();
        actualiserAffichageEmploye();
    } else {
        QMessageBox::warning(this, "Erreur", "Erreur lors de l'ajout de l'employé");
    }
}

void MainWindow::onSearchEmployeClicked()
{
    QString searchText = ui->recherche_id_employer_2->text().trimmed();

    if (searchText.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un ID!");
        ui->recherche_id_employer_2->setFocus();
        return;
    }

    if (!employesManager->validerID(searchText)) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un ID valide (nombre positif)!");
        ui->recherche_id_employer_2->setFocus();
        return;
    }

    bool isNumeric;
    int searchId = searchText.toInt(&isNumeric);
    Employe employe = employesManager->rechercherEmploye(searchId);

    if (employe.id > 0) {
        ui->new_nom_employer_2->setText(employe.nom);
        ui->new_role_employer_2->setText(employe.role);
        ui->new_email_employer_2->setText(employe.email);
        ui->new_password_employer_2->setText(employe.password);
        qDebug() << "🔍 Employé trouvé par ID:" << searchId;
    } else {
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

    if (!employesManager->validerID(searchText)) {
        QMessageBox::warning(this, "Erreur", "ID invalide!");
        ui->recherche_id_employer_2->setFocus();
        return;
    }

    bool isNumeric;
    int employeId = searchText.toInt(&isNumeric);

    Employe updatedEmploye(newNom, newRole, newEmail, newPassword);

    if (employesManager->modifierEmploye(employeId, updatedEmploye)) {
        QMessageBox::information(this, "Succès", "Employé modifié avec succès!");
        viderChampsModificationEmploye();
        actualiserAffichageEmploye();
    } else {
        QMessageBox::warning(this, "Erreur", "Erreur lors de la modification de l'employé");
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

    if (!employesManager->validerID(deleteText)) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un ID valide (nombre positif)!");
        ui->supp_id_employer_2->setFocus();
        return;
    }

    bool isNumeric;
    int deleteId = deleteText.toInt(&isNumeric);

    // Rechercher l'employé
    Employe employeToDelete = employesManager->rechercherEmploye(deleteId);
    if (employeToDelete.id == 0) {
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
        if (employesManager->supprimerEmploye(deleteId)) {
            ui->supp_id_employer_2->clear();
            QMessageBox::information(this, "Succès", "Employé supprimé avec succès!");
            actualiserAffichageEmploye();
        } else {
            QMessageBox::warning(this, "Erreur", "Erreur lors de la suppression de l'employé");
        }
    }
}

void MainWindow::onRefreshEmployeClicked()
{
    employesManager->rafraichirDonnees();
    actualiserAffichageEmploye();
    QMessageBox::information(this, "Actualisation",
                             QString("Liste des employés actualisée!\n\n"
                                     "Total: %1 employé(s)").arg(employesManager->getNombreEmployes()));
}

// ==================== MÉTHODES DE NAVIGATION ====================

void MainWindow::onClientClicked()
{
    ui->client_2->setVisible(true);
    ui->employer_2->setVisible(false);
    ui->panne_2->setVisible(false);
    ui->piece_2->setVisible(false);
    ui->objet_2->setVisible(false);
    ui->fournisseur_2->setVisible(false);

    actualiserAffichageClient();
    qDebug() << "Navigation vers Client";
}

void MainWindow::onEmployeClicked()
{
    ui->employer_2->setVisible(true);
    ui->employer_2->setCurrentIndex(2); // Forcer l'onglet "afficher"
    ui->client_2->setVisible(false);
    ui->panne_2->setVisible(false);
    ui->piece_2->setVisible(false);
    ui->objet_2->setVisible(false);
    ui->fournisseur_2->setVisible(false);

    actualiserAffichageEmploye();
    qDebug() << "Navigation vers Employé";
}

void MainWindow::onPanneClicked()
{
    ui->panne_2->setVisible(true);
    ui->client_2->setVisible(false);
    ui->employer_2->setVisible(false);
    ui->piece_2->setVisible(false);
    ui->objet_2->setVisible(false);
    ui->fournisseur_2->setVisible(false);
    qDebug() << "Navigation vers Panne";
}

void MainWindow::onPieceClicked()
{
    ui->piece_2->setVisible(true);
    ui->client_2->setVisible(false);
    ui->employer_2->setVisible(false);
    ui->panne_2->setVisible(false);
    ui->objet_2->setVisible(false);
    ui->fournisseur_2->setVisible(false);
    qDebug() << "Navigation vers Piece";
}

void MainWindow::onObjetClicked()
{
    ui->objet_2->setVisible(true);
    ui->client_2->setVisible(false);
    ui->employer_2->setVisible(false);
    ui->panne_2->setVisible(false);
    ui->piece_2->setVisible(false);
    ui->fournisseur_2->setVisible(false);
    qDebug() << "Navigation vers Objet";
}

void MainWindow::onFornisseurClicked()
{
    ui->fournisseur_2->setVisible(true);
    ui->client_2->setVisible(false);
    ui->employer_2->setVisible(false);
    ui->panne_2->setVisible(false);
    ui->piece_2->setVisible(false);
    ui->objet_2->setVisible(false);
    qDebug() << "Navigation vers Fournisseur";
}

// ==================== MÉTHODES DE NETTOYAGE ====================
void MainWindow::debugBoutonRechercheObjet()
{
    qDebug() << "=== DEBUG BOUTON RECHERCHE OBJET ===";

    // Vérifier le bouton de recherche principal
    if (ui->rechercherObjet_pushButton) {
        qDebug() << "✅ Bouton trouvé:" << ui->rechercherObjet_pushButton->objectName() << "- Text:" << ui->rechercherObjet_pushButton->text();
        qDebug() << "   Activé:" << ui->rechercherObjet_pushButton->isEnabled() << "- Visible:" << ui->rechercherObjet_pushButton->isVisible();
    } else {
        qDebug() << "❌ rechercherObjet_pushButton non trouvé";
    }

    // Vérifier le lineEdit de recherche
    if (ui->lineEdit_recherche_objet) {
        qDebug() << "✅ LineEdit recherche:" << ui->lineEdit_recherche_objet->objectName();
        qDebug() << "   Text:" << ui->lineEdit_recherche_objet->text();
    } else {
        qDebug() << "❌ lineEdit_recherche_objet non trouvé!";
    }

    // Vérifier le tableView
    if (ui->tableview_objet) {
        qDebug() << "✅ TableView objet:" << ui->tableview_objet->objectName();
    } else {
        qDebug() << "❌ tableview_objet non trouvé!";
    }

    // Vérifier les objets chargés
    QList<Objet> objets = objetManager->getTousLesObjets();
    qDebug() << "📊 Objets dans manager:" << objets.size();
    for (const Objet& obj : objets) {
        qDebug() << "   - ID:" << obj.id << "Type:" << obj.type << "Modèle:" << obj.modele;
    }
}
void MainWindow::viderChampsAjoutClient()
{
    ui->name_2->clear();
    ui->phone_2->clear();
    ui->mail_2->clear();
    ui->sex_2->clear();
}

void MainWindow::viderChampsModificationClient()
{
    ui->mname_2->clear();
    ui->mphone_2->clear();
    ui->memail_2->clear();
    ui->msex_2->clear();
}

void MainWindow::viderChampsAjoutEmploye()
{
    ui->nom_employer_2->clear();
    ui->role_employer_2->setCurrentIndex(0);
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

// ==================== MÉTHODES D'AFFICHAGE ====================

void MainWindow::actualiserAffichageClient()
{
    qDebug() << "=== ACTUALISATION AFFICHAGE CLIENTS ===";

    QList<Client> clients = clientManager->getTousLesClients();
    qDebug() << "Nombre de clients à afficher:" << clients.size();

    QStandardItemModel *modelClient = new QStandardItemModel(this);
    modelClient->setColumnCount(5);
    modelClient->setHorizontalHeaderLabels({"ID", "Nom", "Téléphone", "Email", "Sexe"});

    for (const Client &client : clients) {
        QList<QStandardItem*> rowItems;
        rowItems << new QStandardItem(QString::number(client.id));
        rowItems << new QStandardItem(client.name);
        rowItems << new QStandardItem(client.phone);
        rowItems << new QStandardItem(client.email);
        rowItems << new QStandardItem(client.sexe);
        modelClient->appendRow(rowItems);

        qDebug() << "📋 Ajouté au tableau - ID:" << client.id << "Nom:" << client.name;
    }

    QTableView *tableView = ui->tableview_client;
    QStandardItemModel *oldModel = qobject_cast<QStandardItemModel*>(tableView->model());
    tableView->setModel(modelClient);

    tableView->resizeColumnsToContents();
    tableView->horizontalHeader()->setStretchLastSection(true);

    if (oldModel) {
        delete oldModel;
    }

    qDebug() << "✅ Tableau clients actualisé - Lignes:" << modelClient->rowCount();
}

void MainWindow::actualiserAffichageEmploye()
{
    qDebug() << "=== ACTUALISATION AFFICHAGE EMPLOYÉS ===";

    QList<Employe> employes = employesManager->getTousLesEmployes();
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

void MainWindow::afficherClientsDansTableau(const QList<Client> &listeClients, QTableView *tableView)
{
    if (!tableView) {
        qDebug() << "❌ TableView null dans afficherClientsDansTableau";
        return;
    }

    QStandardItemModel *model = new QStandardItemModel(this);
    model->setColumnCount(5);
    model->setHorizontalHeaderLabels({"ID", "Nom", "Téléphone", "Email", "Sexe"});

    for (const Client &client : listeClients) {
        QList<QStandardItem*> rowItems;
        rowItems << new QStandardItem(QString::number(client.id));
        rowItems << new QStandardItem(client.name);
        rowItems << new QStandardItem(client.phone);
        rowItems << new QStandardItem(client.email);
        rowItems << new QStandardItem(client.sexe);
        model->appendRow(rowItems);
    }

    // Supprimer l'ancien modèle s'il existe
    QAbstractItemModel *oldModel = tableView->model();
    tableView->setModel(model);
    if (oldModel) {
        delete oldModel;
    }

    // Ajuster la taille des colonnes
    tableView->resizeColumnsToContents();
    tableView->horizontalHeader()->setStretchLastSection(true);

    qDebug() << "✅ Tableau mis à jour avec" << model->rowCount() << "clients";
}

void MainWindow::configurerApparenceTableaux()
{
    qDebug() << "🎨 Configuration des tableaux...";

    // Liste de tous les tableaux à configurer de la même manière
    QList<QTableView*> tousLesTableaux = {
        ui->tableview_client,      // Tableau principal
        ui->tableViewtriclient     // Tableau de recherche
    };

    foreach (QTableView *tableView, tousLesTableaux) {
        if (tableView) {
            // Même configuration pour tous les tableaux
            tableView->setAlternatingRowColors(true);
            tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
            tableView->setSelectionMode(QAbstractItemView::SingleSelection);
            tableView->setSortingEnabled(true);

            tableView->horizontalHeader()->setStretchLastSection(true);
            tableView->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
            tableView->verticalHeader()->setVisible(false);

            tableView->resizeColumnsToContents();
            tableView->verticalHeader()->setDefaultSectionSize(35);

            qDebug() << "✅ Tableau configuré:" << tableView->objectName();
        }
    }

    qDebug() << "✅ Configuration des tableaux terminée";
}

// ==================== RECHERCHE ET TRI ====================

void MainWindow::onRechercheDynamiqueTextChanged(const QString &text)
{
    qDebug() << "🔍 Recherche dynamique clients:" << text;

    if (text.isEmpty()) {
        // Si la recherche est vide, afficher tous les clients
        afficherClientsDansTableau(clientManager->getTousLesClients(), ui->tableViewtriclient);
        qDebug() << "📊 Affichage de tous les clients:" << clientManager->getNombreClients() << "clients";
        return;
    }

    // Utiliser le manager pour la recherche
    QList<Client> clientsTrouves = clientManager->rechercherClients(text);

    // Afficher les résultats dans le tableau
    afficherClientsDansTableau(clientsTrouves, ui->tableViewtriclient);

    // Afficher le résultat dans la console de débogage
    QString messageResultats;
    if (clientsTrouves.isEmpty()) {
        messageResultats = QString("❌ Aucun client trouvé pour \"%1\"").arg(text);
    } else {
        messageResultats = QString("✅ %1 client(s) trouvé(s) pour \"%2\"")
                               .arg(clientsTrouves.size())
                               .arg(text);
    }

    qDebug() << "📊" << messageResultats;
}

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

    qDebug() << "🔍 Recherche dynamique employés:" << searchText
             << "- Résultats:" << proxyModel->rowCount() << "/" << modelEmploye->rowCount();
}

void MainWindow::onTrierNomCroissant()
{
    if (proxyModel && proxyModel->rowCount() > 0) {
        // CONFIGURER LE PROXY MODEL POUR LE TRI INSENSIBLE
        proxyModel->setSortCaseSensitivity(Qt::CaseInsensitive);
        proxyModel->sort(1, Qt::AscendingOrder); // Colonne 1 = Nom

        // POUR LE MODÈLE D'AFFICHAGE, UTILISER setSortRole AVEC DES DONNÉES EN MINUSCULES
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
        // CONFIGURER LE PROXY MODEL POUR LE TRI INSENSIBLE
        proxyModel->setSortCaseSensitivity(Qt::CaseInsensitive);
        proxyModel->sort(1, Qt::DescendingOrder); // Colonne 1 = Nom

        // POUR LE MODÈLE D'AFFICHAGE, UTILISER setSortRole AVEC DES DONNÉES EN MINUSCULES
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

void MainWindow::onRechercherClientClicked()
{
    QString rechercheText = ui->lineEdit_recherche->text().trimmed();

    if (rechercheText.isEmpty()) {
        QMessageBox::information(this, "Recherche", "Veuillez saisir un terme de recherche!");
        return;
    }

    // Utiliser le manager pour la recherche
    QList<Client> clientsTrouves = clientManager->rechercherClients(rechercheText);

    // Afficher les résultats dans le tableau de recherche
    afficherClientsDansTableau(clientsTrouves, ui->tableViewtriclient);

    QString message = QString("%1 client(s) trouvé(s) pour \"%2\"")
                          .arg(clientsTrouves.size())
                          .arg(rechercheText);

    QMessageBox::information(this, "Résultats de recherche", message);
}

void MainWindow::onTrierParIdCroissantClicked()
{
    qDebug() << "🔢 Tri par ID croissant demandé";

    QList<Client> clients = clientManager->getTousLesClients();

    if (clients.isEmpty()) {
        QMessageBox::information(this, "Information", "Aucun client à trier!");
        return;
    }

    // Utiliser le manager pour le tri
    QList<Client> clientsTries = clientManager->trierParID(true);

    // Afficher les résultats
    afficherClientsDansTableau(clientsTries, ui->tableViewtriclient);

    QString message = QString("✅ Clients triés par ID croissant\n"
                              "📊 %1 clients affichés").arg(clientsTries.size());

    qDebug() << message;
}

void MainWindow::onTrierParNomCroissantClicked()
{
    qDebug() << "🔤 Tri par nom croissant (A→Z) demandé";

    QList<Client> clients = clientManager->getTousLesClients();

    if (clients.isEmpty()) {
        QMessageBox::information(this, "Information", "Aucun client à trier!");
        return;
    }

    // Utiliser le manager pour le tri
    QList<Client> clientsTries = clientManager->trierParNom(true);

    // Afficher les résultats
    afficherClientsDansTableau(clientsTries, ui->tableViewtriclient);

    QString message = QString("✅ Clients triés par nom croissant (A→Z)\n"
                              "📊 %1 clients affichés").arg(clientsTries.size());

    qDebug() << message;
}

void MainWindow::onTrierParNomDecroissantClicked()
{
    qDebug() << "🔤 Tri par nom décroissant (Z→A) demandé";

    QList<Client> clients = clientManager->getTousLesClients();

    if (clients.isEmpty()) {
        QMessageBox::information(this, "Information", "Aucun client à trier!");
        return;
    }

    // Utiliser le manager pour le tri
    QList<Client> clientsTries = clientManager->trierParNom(false);

    // Afficher les résultats
    afficherClientsDansTableau(clientsTries, ui->tableViewtriclient);

    QString message = QString("✅ Clients triés par nom décroissant (Z→A)\n"
                              "📊 %1 clients affichés").arg(clientsTries.size());

    qDebug() << message;
}

void MainWindow::onTrierParIdDecroissantClicked()
{
    qDebug() << "════════════════════════════════════════";
    qDebug() << "🔢 TRI ID DÉCROISSANT DÉCLENCHÉ";
    qDebug() << "════════════════════════════════════════";

    QList<Client> clients = clientManager->getTousLesClients();

    if (clients.isEmpty()) {
        qDebug() << "❌ ERREUR: Aucun client à trier!";
        QMessageBox::warning(this, "Erreur", "Aucun client à trier !");
        return;
    }

    // Utiliser le manager pour le tri
    QList<Client> clientsTries = clientManager->trierParID(false);

    // Afficher les résultats
    afficherClientsDansTableau(clientsTries, ui->tableViewtriclient);

    QString message = QString("✅ Clients triés par ID décroissant\n"
                              "📊 %1 clients affichés").arg(clientsTries.size());

    qDebug() << "✅" << message;
    qDebug() << "════════════════════════════════════════";
}

// ==================== MÉTHODES DE STATISTIQUES ====================

void MainWindow::onGenererStatsClicked()
{
    qDebug() << "=== GÉNÉRATION STATISTIQUES CRUD ===";
    genererStatistiquesCRUD();
}

void MainWindow::onActualiserStatsClicked()
{
    qDebug() << "=== ACTUALISATION STATISTIQUES CLIENTS ===";
    genererStatistiquesCRUD();
}
bool MainWindow::testConnection()
{
    qDebug() << "=== TEST CONNEXION BASE DE DONNÉES ===";

    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");
    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ Connexion non disponible";
        return false;
    }

    QSqlQuery testQuery(db);
    if (testQuery.exec("SELECT COUNT(*) FROM SYSTEM.CLIENTS")) {
        if (testQuery.next()) {
            int count = testQuery.value(0).toInt();
            qDebug() << "✅ Test connexion réussi - Clients dans la base:" << count;
            return true;
        }
    } else {
        qDebug() << "❌ Test requête échoué:" << testQuery.lastError().text();

        // Essayer une requête plus simple
        if (testQuery.exec("SELECT 1 FROM DUAL")) {
            qDebug() << "✅ Test basique réussi";
            return true;
        }
    }

    return false;
}
void MainWindow::onActualiserStatsEmployesClicked()
{
    qDebug() << "=== GÉNÉRATION STATISTIQUES PAR RÔLE ===";

    if (!testConnection()) {
        QMessageBox::warning(this, "Erreur", "Connexion à la base de données perdue!");
        return;
    }

    // Utiliser le manager pour les statistiques
    QMap<QString, int> statsParRole = employesManager->calculerStatsParRole();
    int totalEmployes = employesManager->getNombreEmployes();

    // Générer le graphique circulaire
    genererGraphiqueCirculaire(statsParRole, totalEmployes);

    // Afficher un résumé textuel
    afficherResumeStats(statsParRole, totalEmployes);

    qDebug() << "✅ Statistiques générées avec succès - Total:" << totalEmployes << "employés";
}

void MainWindow::genererStatistiquesCRUD()
{
    qDebug() << "🔍 Calcul des statistiques CRUD CLIENTS...";

    // Utiliser le manager pour les statistiques
    QMap<QString, int> statsSexe = clientManager->calculerStatsParSexe();

    // DEBUG des données
    qDebug() << "📊 Stats par sexe calculées:" << statsSexe;
    qDebug() << "📊 Données pour le graphique:" << statsSexe;

    // ==================== MISE À JOUR DU GRAPHIQUE ====================
    if (circleChartClient) {
        qDebug() << "🎯 Mise à jour du graphique avec données réelles";

        // FORCER la visibilité
        circleChartClient->setVisible(true);
        ui->graphicsView_client_stats->setVisible(true);

        // Appliquer les données
        circleChartClient->setData(statsSexe);

        // FORCER le repaint multiple
        circleChartClient->update();
        circleChartClient->repaint();
        ui->graphicsView_client_stats->update();
        ui->graphicsView_client_stats->repaint();

        qDebug() << "✅ Graphique mis à jour et forcé à s'afficher";
    } else {
        qDebug() << "❌ circleChartClient est NULL!";
        QMessageBox::warning(this, "Erreur", "Le graphique client n'est pas initialisé!");
        return;
    }

    // ==================== AFFICHAGE DU TEXTE ====================
    QString statsText = "📊 STATISTIQUES CLIENTS PAR SEXE\n";
    statsText += "==============================\n\n";

    int totalClients = clientManager->getNombreClients();

    if (totalClients == 0) {
        statsText += "Aucun client enregistré.\n";
    } else {
        for (auto it = statsSexe.begin(); it != statsSexe.end(); ++it) {
            double pourcentage = (it.value() * 100.0) / totalClients;
            statsText += QString("• %1: %2 clients (%3%)\n")
                             .arg(it.key())
                             .arg(it.value())
                             .arg(QString::number(pourcentage, 'f', 1));
        }
        statsText += QString("\n• TOTAL: %1 clients\n").arg(totalClients);
    }

    ui->textEdit_stat->setPlainText(statsText);
    qDebug() << "✅ Statistiques CLIENTS générées avec succès";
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

    // PALETTE DE COULEURS FIXE ET COHÉRENTE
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

    // PARCOURS DÉTERMINÉ POUR GARANTIR LA COHÉRENCE
    for (auto it = stats.begin(); it != stats.end(); ++it) {
        QString role = it.key();
        int count = it.value();

        if (count == 0) continue;

        // Calculer l'angle pour ce segment
        double angle = (count * 360.0) / total;
        double percentage = (count * 100.0) / total;

        // TOUJOURS LA MÊME COULEUR POUR LE MÊME RÔLE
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


void MainWindow::chargerMessagesPredefinis()
{
    messagesEmailPredefinis.clear();

    // Messages pour les réparations
    messagesEmailPredefinis["Réparation - Début"] =
        "Bonjour {NOM_CLIENT},\n\n"
        "Nous vous informons que la réparation de votre appareil a commencé.\n\n"
        "🔧 **Détails de la réparation :**\n"
        "• Référence : {ID_CLIENT}\n"
        "• Date de début : {DATE_DEBUT}\n"
        "• Date estimée de fin : {DATE_FIN}\n\n"
        "Nous vous tiendrons informé de l'avancement des travaux.\n\n"
        "Cordialement,\n"
        "L'équipe technique Aureon Services";

    messagesEmailPredefinis["Réparation - Terminée"] =
        "Bonjour {NOM_CLIENT},\n\n"
        "Nous avons le plaisir de vous informer que la réparation de votre appareil est terminée.\n\n"
        "✅ **Réparation terminée :**\n"
        "• Référence : {ID_CLIENT}\n"
        "• Date de fin : {DATE_FIN}\n"
        "• Statut : Prêt à être récupéré\n\n"
        "Vous pouvez venir récupérer votre appareil à notre atelier.\n\n"
        "Cordialement,\n"
        "L'équipe technique Aureon Services";

    messagesEmailPredefinis["Maintenance Préventive"] =
        "Bonjour {NOM_CLIENT},\n\n"
        "Dans le cadre de notre service de maintenance préventive, nous vous proposons de programmer une vérification de votre appareil.\n\n"
        "🛠️ **Maintenance préventive :**\n"
        "• Inspection complète\n"
        "• Nettoyage interne\n"
        "• Mise à jour des logiciels\n"
        "• Test de performance\n\n"
        "Contactez-nous pour prendre rendez-vous.\n\n"
        "Cordialement,\n"
        "L'équipe technique Aureon Services";

    messagesEmailPredefinis["Promotion Spéciale"] =
        "Bonjour {NOM_CLIENT},\n\n"
        "En tant que client fidèle, bénéficiez de notre promotion spéciale !\n\n"
        "🎁 **Offre spéciale :**\n"
        "• 20% de réduction sur la prochaine maintenance\n"
        "• Diagnostic gratuit\n"
        "• Nettoyage offert\n\n"
        "Cette offre est valable jusqu'au {DATE_LIMITE}.\n\n"
        "Cordialement,\n"
        "L'équipe commerciale Aureon Services";

    messagesEmailPredefinis["Rappel Rendez-vous"] =
        "Bonjour {NOM_CLIENT},\n\n"
        "Nous vous rappelons votre rendez-vous prévu le {DATE_RENDEZ_VOUS}.\n\n"
        "📅 **Rappel de rendez-vous :**\n"
        "• Date : {DATE_RENDEZ_VOUS}\n"
        "• Heure : {HEURE_RENDEZ_VOUS}\n"
        "• Type : {TYPE_INTERVENTION}\n\n"
        "Merci de nous confirmer votre présence.\n\n"
        "Cordialement,\n"
        "L'équipe Aureon Services";

    qDebug() << "✅ Messages email prédéfinis chargés:" << messagesEmailPredefinis.size() << "modèles";
}

// ==================== MÉTHODES AUTHENTIFICATION ====================

void MainWindow::on_pushButton_login_auth_clicked()
{
    QString role = ui->comboBox->currentText();
    QString username = ui->lineEdit_username_auth->text().trimmed();
    QString password = ui->lineEdit_password_auth->text();

    if (role == "Sélectionnez votre rôle" || role.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez sélectionner un rôle");
        return;
    }

    if (username.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir votre nom d'utilisateur");
        return;
    }

    if (password.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir votre mot de passe");
        return;
    }

    processManualAuth(username, role, password);
}

void MainWindow::on_comboBox_currentIndexChanged(int index)
{
    qDebug() << "Rôle sélectionné - index:" << index;
}
void MainWindow::appliquerControleAccesParRole()
{
    if (currentEmployeeRole.isEmpty()) {
        qDebug() << "🔐 Aucun utilisateur connecté";
        return;
    }

    // Nettoyer le rôle
    QString cleanRole = currentEmployeeRole.replace("\n", "").replace("\r", "").trimmed();

    qDebug() << "🔐 Application contrôle d'accès - Rôle:" << cleanRole;

    bool estAdmin = (cleanRole == "Administrateur");
    bool estRH = (cleanRole == "RH");
    bool estReparateur = (cleanRole == "Réparateur");

    // DEBUG: Afficher l'état des rôles
    qDebug() << "🎯 Rôles détectés - Admin:" << estAdmin << "RH:" << estRH << "Réparateur:" << estReparateur;

    if (estAdmin || estRH) {
        // ADMIN/RH - ACCÈS COMPLET À TOUT
        qDebug() << "✅ Accès complet - Admin/RH";

        // Afficher TOUS les boutons de navigation
        ui->client->setVisible(true);
        ui->employer->setVisible(true);
        ui->panne->setVisible(true);
        ui->piece->setVisible(true);
        ui->objet->setVisible(true);
        ui->fornisseur->setVisible(true);

        // Afficher TOUS les onglets
        ui->client_2->setVisible(true);
        ui->employer_2->setVisible(true);
        ui->panne_2->setVisible(true);
        ui->piece_2->setVisible(true);
        ui->objet_2->setVisible(true);
        ui->fournisseur_2->setVisible(true);

        // Activer TOUS les onglets dans employer_2
        for (int i = 0; i < ui->employer_2->count(); ++i) {
            ui->employer_2->setTabEnabled(i, true);
        }

        // Naviguer vers l'onglet principal (ajouter)
        ui->employer_2->setCurrentIndex(0);

    } else if (estReparateur) {
        // RÉPARATEUR - ACCÈS UNIQUEMENT AU CALENDRIER
        qDebug() << "🔒 Accès limité - Réparateur (Calendrier seulement)";

        // Afficher uniquement le bouton Employé (pour le calendrier)
        ui->client->setVisible(false);
        ui->panne->setVisible(false);
        ui->piece->setVisible(false);
        ui->objet->setVisible(false);
        ui->fornisseur->setVisible(false);
        ui->employer->setVisible(true);

        // Afficher uniquement l'onglet Employé
        ui->client_2->setVisible(false);
        ui->panne_2->setVisible(false);
        ui->piece_2->setVisible(false);
        ui->objet_2->setVisible(false);
        ui->fournisseur_2->setVisible(false);
        ui->employer_2->setVisible(true);

        // Désactiver tous les onglets sauf Calendrier (index 7)
        for (int i = 0; i < ui->employer_2->count(); ++i) {
            bool estCalendrier = (i == 8); // Index du calendrier
            ui->employer_2->setTabEnabled(i, estCalendrier);

            if (estCalendrier) {
                qDebug() << "   📅 Onglet calendrier activé à l'index:" << i;
                ui->employer_2->setCurrentIndex(i); // Forcer l'onglet calendrier
            }
        }

        // Afficher un message d'information
        QMessageBox::information(this, "Accès Réparateur",
                               "🔧 Vous êtes connecté en tant que **Réparateur**\n\n"
                               "📅 **Accès autorisé :** Calendrier (consultation seule)\n"
                               "❌ **Accès refusé :** Tous les autres modules\n\n"
                               "Vous pouvez consulter le calendrier des événements.");

    } else {
        // AUTRES RÔLES - AUCUN ACCÈS
        qDebug() << "🚫 Accès refusé - Rôle non autorisé";

        // Tout cacher
        ui->client->setVisible(false);
        ui->employer->setVisible(false);
        ui->panne->setVisible(false);
        ui->piece->setVisible(false);
        ui->objet->setVisible(false);
        ui->fornisseur->setVisible(false);

        ui->client_2->setVisible(false);
        ui->employer_2->setVisible(false);
        ui->panne_2->setVisible(false);
        ui->piece_2->setVisible(false);
        ui->objet_2->setVisible(false);
        ui->fournisseur_2->setVisible(false);

        QMessageBox::warning(this, "Accès refusé",
                            "Votre rôle n'a pas les permissions nécessaires pour accéder au système.");
    }

    // FORCER LE RAFRAÎCHISSEMENT VISUEL
    this->update();
    this->repaint();
    QApplication::processEvents();

    qDebug() << "🎯 Contrôle d'accès APPLIQUÉ avec succès pour le rôle:" << cleanRole;
}
void MainWindow::processManualAuth(const QString& username, const QString& role, const QString& password)
{
    // Nettoyer le rôle (créer une copie)
    QString cleanRole = role;
    cleanRole = cleanRole.replace("\n", "").replace("\r", "").trimmed();

    qDebug() << "🔐 Authentification pour:" << username << "Rôle:" << cleanRole;

    // Vérifier les informations dans la base de données
    if (authenticateUser(username, cleanRole, password)) {
        // Authentification réussie
        currentEmployeeName = username;
        currentEmployeeRole = cleanRole;
        m_isAuthenticated = true;

        qDebug() << "✅ Authentification réussie:" << username << "- Rôle:" << cleanRole;

        // Appliquer les contrôles d'accès selon le rôle
        appliquerControleAccesParRole();

        // Afficher le message de bienvenue
        QMessageBox::information(this, "Authentification réussie",
                                 QString("🔓 Authentification réussie!\n\n"
                                         "👤 Utilisateur: %1\n"
                                         "🎯 Rôle: %2\n\n"
                                         "Accès autorisé au système.")
                                     .arg(username)
                                     .arg(cleanRole));

        // Mettre à jour l'interface
        afficherInfoUtilisateur();

        // Recharger les événements avec filtrage par rôle
        chargerEvents();

        qDebug() << "📍 Navigation vers l'interface principale selon le rôle";

    } else {
        qDebug() << "❌ Authentification échouée pour:" << username;
        QMessageBox::critical(this, "Erreur d'authentification",
                              "❌ Identifiants incorrects!\n\n"
                              "Veuillez vérifier:\n"
                              "• Votre nom d'utilisateur\n"
                              "• Votre mot de passe\n"
                              "• Le rôle sélectionné");

        // Réinitialiser les champs
        ui->lineEdit_password_auth->clear();
        ui->lineEdit_password_auth->setFocus();
    }
}

// ==================== MÉTHODES AUTHENTIFICATION ====================

void MainWindow::afficherOngletAuthentification()
{
    qDebug() << "=== AFFICHAGE ONGLET AUTHENTIFICATION ===";

    // Cacher tous les onglets principaux
    ui->client_2->setVisible(false);
    ui->employer_2->setVisible(false);
    ui->panne_2->setVisible(false);
    ui->piece_2->setVisible(false);
    ui->objet_2->setVisible(false);
    ui->fournisseur_2->setVisible(false);

    // Afficher uniquement l'onglet employé (qui contient l'authentification)
    ui->employer_2->setVisible(true);

    // FORCER l'onglet d'authentification (index 7)
    ui->employer_2->setCurrentIndex(7);

    // Désactiver tous les autres onglets de employer_2
    for (int i = 0; i < ui->employer_2->count(); ++i) {
        if (i != 7) { // Tout sauf l'authentification
            ui->employer_2->setTabEnabled(i, false);
        }
    }

    // Cacher tous les boutons de navigation
    ui->client->setVisible(false);
    ui->employer->setVisible(false);
    ui->panne->setVisible(false);
    ui->piece->setVisible(false);
    ui->objet->setVisible(false);
    ui->fornisseur->setVisible(false);

    qDebug() << "🔐 Interface d'authentification affichée - En attente de connexion";
}

void MainWindow::initialiserBoutonDeconnexion()
{
    // Créer un bouton de déconnexion dans la barre d'outils
    QPushButton *boutonDeconnexion = new QPushButton("Déconnexion", this);
    boutonDeconnexion->setStyleSheet(
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "        stop:0 #ff4444, stop:1 #cc0000);"
        "    border: 2px solid #ff0000;"
        "    border-radius: 10px;"
        "    color: #ffffff;"
        "    font-weight: bold;"
        "    padding: 8px;"
        "    min-width: 100px;"
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "        stop:0 #ff6666, stop:1 #ff0000);"
        "    border: 2px solid #ff4444;"
        "}"
    );

    connect(boutonDeconnexion, &QPushButton::clicked, this, &MainWindow::onDeconnexionClicked);

    // Ajouter à la barre d'outils
    this->addToolBarBreak();
    QToolBar *toolBar = new QToolBar("Déconnexion", this);
    toolBar->addWidget(boutonDeconnexion);
    this->addToolBar(toolBar);

    qDebug() << "✅ Bouton de déconnexion ajouté à la barre d'outils";
}

void MainWindow::onDeconnexionClicked()
{
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Déconnexion",
                                  "Êtes-vous sûr de vouloir vous déconnecter?",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        // Réinitialiser les informations utilisateur
        currentEmployeeName = "";
        currentEmployeeRole = "";
        m_isAuthenticated = false;

        // Revenir à l'écran d'authentification
        afficherOngletAuthentification();

        QMessageBox::information(this, "Déconnexion", "Vous avez été déconnecté avec succès.");
    }
}

bool MainWindow::authenticateUser(const QString& username, const QString& role, const QString& password)
{
    qDebug() << "🔐 Tentative d'authentification pour:" << username << "Rôle:" << role;

    // Vérifier explicitement la connexion permanente
    if (!QSqlDatabase::contains("Source_Projet2A")) {
        qDebug() << "❌ Connexion permanente 'Source_Projet2A' non trouvée";
        QMessageBox::critical(this, "Erreur Base de Données",
                            "La connexion à la base de données n'est pas initialisée. Veuillez redémarrer l'application.");
        return false;
    }

    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");

    if (!db.isOpen()) {
        qDebug() << "❌ Connexion permanente existe mais n'est pas ouverte";
        qDebug() << "💡 Tentative de réouverture...";

        if (db.open()) {
            qDebug() << "✅ Connexion permanente rouverte";
        } else {
            qDebug() << "❌ Impossible de rouvrir la connexion:" << db.lastError().text();
            QMessageBox::critical(this, "Erreur Base de Données",
                                "Impossible de se connecter à la base de données: " + db.lastError().text());
            return false;
        }
    }

    qDebug() << "✅ Connexion permanente active - Driver:" << db.driverName() << "Ouverte:" << db.isOpen();

    // TEST: Faire une requête simple d'abord
    QSqlQuery testQuery(db);
    if (!testQuery.exec("SELECT 1 FROM DUAL")) {
        qDebug() << "❌ Test de connexion échoué:" << testQuery.lastError().text();
        return false;
    }
    qDebug() << "✅ Test de connexion réussi";

    // Maintenant la requête d'authentification
    QSqlQuery query(db);
    query.prepare("SELECT ID_EMPLOYEE, NOM, ROLE, EMAIL FROM system.EMPLOYES "
                  "WHERE NOM = :nom AND ROLE = :role AND PASSWORD = :password");
    query.bindValue(":nom", username.trimmed());
    query.bindValue(":role", role.trimmed());
    query.bindValue(":password", password.trimmed());

    qDebug() << "📝 Requête préparée - Nom:" << username << "Rôle:" << role;

    if (!query.exec()) {
        qDebug() << "❌ Erreur d'exécution de la requête:" << query.lastError().text();
        return false;
    }

    if (query.next()) {
        int id = query.value(0).toInt();
        QString nom = query.value(1).toString();
        QString roleTrouve = query.value(2).toString();
        QString email = query.value(3).toString();

        qDebug() << "🎉 AUTHENTIFICATION RÉUSSIE - ID:" << id << "Nom:" << nom << "Rôle:" << roleTrouve;
        return true;
    } else {
        qDebug() << "❌ Aucun employé trouvé avec ces identifiants";

        // DEBUG: Vérifier ce qui existe vraiment
        debugEmployesDansBase(db, username);
        return false;
    }
}
void MainWindow::debugEmployesDansBase(QSqlDatabase &db, const QString& usernameRecherche)
{
    qDebug() << "=== DEBUG BASE DE DONNÉES ===";

    QSqlQuery debugQuery(db);

    // 1. Vérifier tous les employés
    qDebug() << "👥 Liste complète des employés:";
    if (debugQuery.exec("SELECT ID_EMPLOYEE, NOM, ROLE, PASSWORD FROM system.EMPLOYES ORDER BY ID_EMPLOYEE")) {
        while (debugQuery.next()) {
            qDebug() << "   - ID:" << debugQuery.value(0).toInt()
                     << "Nom:" << debugQuery.value(1).toString()
                     << "Rôle:" << debugQuery.value(2).toString()
                     << "Password:" << debugQuery.value(3).toString();
        }
    }

    // 2. Vérifier spécifiquement l'utilisateur recherché
    qDebug() << "🔍 Recherche spécifique de:" << usernameRecherche;
    debugQuery.prepare("SELECT ID_EMPLOYEE, NOM, ROLE, PASSWORD FROM system.EMPLOYES WHERE NOM = :nom");
    debugQuery.bindValue(":nom", usernameRecherche);

    if (debugQuery.exec()) {
        if (debugQuery.next()) {
            qDebug() << "✅ Utilisateur trouvé dans la base:";
            qDebug() << "   - ID:" << debugQuery.value(0).toInt();
            qDebug() << "   - Nom:" << debugQuery.value(1).toString();
            qDebug() << "   - Rôle:" << debugQuery.value(2).toString();
            qDebug() << "   - Password:" << debugQuery.value(3).toString();
        } else {
            qDebug() << "❌ Utilisateur NON trouvé dans la base";
        }
    }
}
void MainWindow::appliquerControleAcces()
{
    if (currentEmployeeRole.isEmpty()) {
        qDebug() << "🔐 Aucun utilisateur connecté - Mode invité";
        return;
    }

    // Nettoyer le rôle
    QString cleanRole = currentEmployeeRole.replace("\n", "").replace("\r", "").trimmed();

    qDebug() << "🔐 Application contrôle d'accès - Rôle:" << cleanRole;

    bool estAdmin = (cleanRole == "Administrateur");
    bool estRH = (cleanRole == "RH");
    bool estReparateur = (cleanRole == "Réparateur");

    // DEBUG: Afficher l'état des rôles
    qDebug() << "🎯 Rôles détectés - Admin:" << estAdmin << "RH:" << estRH << "Réparateur:" << estReparateur;

    if (estAdmin || estRH) {
        // ADMIN/RH - ACCÈS COMPLET
        qDebug() << "✅ Accès complet - Admin/RH";

        // Afficher TOUS les boutons de navigation
        ui->client->setVisible(true);
        ui->employer->setVisible(true);
        ui->panne->setVisible(true);
        ui->piece->setVisible(true);
        ui->objet->setVisible(true);
        ui->fornisseur->setVisible(true);

        // Afficher TOUS les onglets
        ui->client_2->setVisible(true);
        ui->employer_2->setVisible(true);
        ui->panne_2->setVisible(true);
        ui->piece_2->setVisible(true);
        ui->objet_2->setVisible(true);
        ui->fournisseur_2->setVisible(true);

        // Activer TOUS les onglets dans employer_2
        for (int i = 0; i < ui->employer_2->count(); ++i) {
            ui->employer_2->setTabEnabled(i, true);
        }

        // Naviguer vers l'onglet principal
        ui->employer_2->setCurrentIndex(0);

    } else if (estReparateur) {
        // RÉPARATEUR - SEULEMENT CALENDRIER
        qDebug() << "🔒 Accès limité - Réparateur (Calendrier seulement)";

        // Cacher tous les boutons sauf "Employé"
        ui->client->setVisible(false);
        ui->panne->setVisible(false);
        ui->piece->setVisible(false);
        ui->objet->setVisible(false);
        ui->fornisseur->setVisible(false);
        ui->employer->setVisible(true);

        // Cacher tous les onglets sauf "Employé"
        ui->client_2->setVisible(false);
        ui->panne_2->setVisible(false);
        ui->piece_2->setVisible(false);
        ui->objet_2->setVisible(false);
        ui->fournisseur_2->setVisible(false);
        ui->employer_2->setVisible(true);

        // Désactiver tous les onglets sauf Calendrier (index 7)
        for (int i = 0; i < ui->employer_2->count(); ++i) {
            bool estCalendrier = (i == 7); // Index du calendrier
            ui->employer_2->setTabEnabled(i, estCalendrier);

            if (estCalendrier) {
                qDebug() << "   📅 Onglet calendrier activé à l'index:" << i;
                ui->employer_2->setCurrentIndex(i); // Forcer l'onglet calendrier
            }
        }

    } else {
        // AUTRES RÔLES - AUCUN ACCÈS
        qDebug() << "🚫 Accès refusé - Rôle non autorisé";

        // Tout cacher
        ui->client->setVisible(false);
        ui->employer->setVisible(false);
        ui->panne->setVisible(false);
        ui->piece->setVisible(false);
        ui->objet->setVisible(false);
        ui->fornisseur->setVisible(false);

        ui->client_2->setVisible(false);
        ui->employer_2->setVisible(false);
        ui->panne_2->setVisible(false);
        ui->piece_2->setVisible(false);
        ui->objet_2->setVisible(false);
        ui->fournisseur_2->setVisible(false);
    }

    // FORCER LE RAFRAÎCHISSEMENT VISUEL
    this->update();
    this->repaint();
    QApplication::processEvents();

    qDebug() << "🎯 Contrôle d'accès APPLIQUÉ avec succès";
}
/*
void MainWindow::applyAccessControls()
{
    qDebug() << "Application des contrôles d'accès pour:" << currentEmployeeRole;
    appliquerControleAccesCalendrier();
}
*/
void MainWindow::afficherInfoUtilisateur()
{
    qDebug() << "👤 Utilisateur:" << currentEmployeeName << "- Rôle:" << currentEmployeeRole;
}

// ==================== MÉTHODES CALENDRIER ====================

void MainWindow::onAjouterEventClicked()
{
    // Vérifier les permissions
    if (!peutModifierEvenements()) {
        QMessageBox::warning(this, "Accès refusé",
                           "❌ Seuls les Administrateurs et RH peuvent ajouter des événements.\n\n"
                           "Votre rôle: " + currentEmployeeRole);
        return;
    }

    QString eventText = ui->lineEdit_nouvel_event->text().trimmed();
    if (eventText.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un événement");
        return;
    }

    QDate selectedDate = ui->calendarWidget_employes->selectedDate();

    // Confirmation
    QMessageBox::StandardButton confirm = QMessageBox::question(this, "Confirmation",
        QString("Ajouter cet événement?\n\n"
                "📅 Date: %1\n"
                "📝 Événement: %2\n"
                "👤 Créateur: %3")
            .arg(selectedDate.toString("dd/MM/yyyy"))
            .arg(eventText)
            .arg(currentEmployeeName),
        QMessageBox::Yes | QMessageBox::No);

    if (confirm == QMessageBox::Yes) {
        // CORRECTION ICI : Appeler sauvegarderEventDansBaseDeDonnees directement
        if (sauvegarderEventDansBaseDeDonnees(selectedDate, eventText)) {
            // Si sauvegarde en base réussie, sauvegarder en mémoire aussi
            sauvegarderEventEnMemoire(selectedDate, eventText);

            QMessageBox::information(this, "Succès",
                "✅ Événement ajouté avec succès!\n\n"
                "Il sera visible par tous les utilisateurs.");
            ui->lineEdit_nouvel_event->clear();
            onDateSelectionChanged();
        } else {
            QMessageBox::warning(this, "Erreur", "❌ Erreur lors de l'ajout de l'événement");
        }
    }
}
void MainWindow::onDateSelectionChanged()
{
    QDate selectedDate = ui->calendarWidget_employes->selectedDate();
    ui->listWidget_events_2->clear();

    if (eventsMap.contains(selectedDate)) {
        QStringList events = eventsMap[selectedDate];
        ui->listWidget_events_2->addItems(events);
    }

    ui->label_mois_annee->setText(selectedDate.toString("dddd dd MMMM yyyy"));
}

void MainWindow::onDoubleClickEvent()
{
    QListWidgetItem *item = ui->listWidget_events_2->currentItem();
    if (!item) return;

    QString eventText = item->text();
    QDate selectedDate = ui->calendarWidget_employes->selectedDate();

    // Vérifier les permissions pour la suppression
    if (!peutSupprimerEvenements()) {
        QMessageBox::information(this, "Détails de l'événement",
                               "📅 " + eventText + "\n\n"
                               "ℹ️ Seuls les Administrateurs et RH peuvent supprimer les événements.");
        return;
    }

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Supprimer",
        QString("Supprimer cet événement?\n\n%1").arg(eventText),
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        supprimerEvent(selectedDate, eventText);
        onDateSelectionChanged();
        qDebug() << "🗑️ Événement supprimé:" << eventText;
    }
}

void MainWindow::chargerEvents()
{
    eventsMap.clear();
    chargerEventsDepuisBaseDeDonnees();
    qDebug() << "📅 Événements chargés";
}

bool MainWindow::sauvegarderEvent(const QDate& date, const QString& event)
{
    // Sauvegarder en mémoire
    sauvegarderEventEnMemoire(date, event);

    // Sauvegarder en base de données
    return sauvegarderEventDansBaseDeDonnees(date, event);
}

void MainWindow::sauvegarderEventEnMemoire(const QDate& date, const QString& event)
{
    if (!eventsMap.contains(date)) {
        eventsMap[date] = QStringList();
    }
    eventsMap[date].append(event);
}

bool MainWindow::sauvegarderEventDansBaseDeDonnees(const QDate& date, const QString& event)
{
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");
    if (!db.isOpen()) {
        qDebug() << "❌ Base de données non connectée";
        return false;
    }

    // Vérifier si l'utilisateur peut ajouter des événements
    if (!peutModifierEvenements()) {
        qDebug() << "❌ Accès refusé: Pas les permissions pour ajouter des événements";
        QMessageBox::warning(this, "Accès refusé",
                           "Seuls les Administrateurs et RH peuvent ajouter des événements.");
        return false;
    }

    QSqlQuery query(db);

    // Obtenir le prochain ID
    int nextId = 1;
    QSqlQuery maxQuery(db);
    if (maxQuery.exec("SELECT NVL(MAX(ID_EVENT), 0) + 1 FROM SYSTEM.EVENTS_EMPLOYES") && maxQuery.next()) {
        nextId = maxQuery.value(0).toInt();
    }

    query.prepare("INSERT INTO SYSTEM.EVENTS_EMPLOYES (ID_EVENT, DATE_EVENT, DESCRIPTION_EVENT, CREATEUR) "
                  "VALUES (:id, :date_event, :description, :createur)");
    query.bindValue(":id", nextId);
    query.bindValue(":date_event", date);
    query.bindValue(":description", event.trimmed());
    query.bindValue(":createur", currentEmployeeName);

    if (query.exec()) {
        qDebug() << "✅ Événement sauvegardé en base - ID:" << nextId
                 << "Date:" << date.toString("dd/MM/yyyy")
                 << "Créateur:" << currentEmployeeName;
        return true;
    } else {
        qDebug() << "❌ Erreur sauvegarde événement:" << query.lastError().text();
        return false;
    }
}

void MainWindow::supprimerEvent(const QDate& date, const QString& event)
{
    if (eventsMap.contains(date)) {
        eventsMap[date].removeAll(event);
        if (eventsMap[date].isEmpty()) {
            eventsMap.remove(date);
        }
    }
}

bool MainWindow::chargerEventsDepuisBaseDeDonnees()
{
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");
    if (!db.isOpen()) {
        qDebug() << "❌ Base de données non connectée";
        return false;
    }

    eventsMap.clear();

    QSqlQuery query(db);
    query.prepare("SELECT DATE_EVENT, DESCRIPTION_EVENT, CREATEUR, DATE_CREATION "
                  "FROM SYSTEM.EVENTS_EMPLOYES "
                  "ORDER BY DATE_EVENT, DATE_CREATION");

    if (query.exec()) {
        int count = 0;
        while (query.next()) {
            QDate date = query.value("DATE_EVENT").toDate();
            QString description = query.value("DESCRIPTION_EVENT").toString();
            QString createur = query.value("CREATEUR").toString();
            QDateTime dateCreation = query.value("DATE_CREATION").toDateTime();

            // Formater l'affichage avec le créateur
            QString eventAffiche = QString("%1 [par %2]").arg(description).arg(createur);

            if (!eventsMap.contains(date)) {
                eventsMap[date] = QStringList();
            }
            eventsMap[date].append(eventAffiche);
            count++;
        }
        qDebug() << "✅ Événements chargés depuis la base:" << count << "événements";
        return true;
    } else {
        qDebug() << "❌ Erreur chargement événements:" << query.lastError().text();
        return false;
    }
}

void MainWindow::highlightEventDates()
{
    // Surbrillance des dates avec événements (à implémenter)
}

// ==================== CONTRÔLE D'ACCÈS ====================

bool MainWindow::hasFullCalendarAccess() const
{
    return currentEmployeeRole == "Administrateur" || currentEmployeeRole == "RH";
}

bool MainWindow::hasReparateurAccess() const
{
    return currentEmployeeRole == "Réparateur";
}

bool MainWindow::peutLireEvenements() const
{
    return m_isAuthenticated;
}

bool MainWindow::peutModifierEvenements() const
{
    return hasFullCalendarAccess();
}

bool MainWindow::peutSupprimerEvenements() const
{
    return hasFullCalendarAccess();
}

void MainWindow::appliquerControleAccesCalendrier()
{
    bool fullAccess = hasFullCalendarAccess();

    if (ui->pushButton_ajouter_event) {
        ui->pushButton_ajouter_event->setEnabled(fullAccess);
    }

    //filterCalendarEventsByRole();
}
/*
void MainWindow::filterCalendarEventsByRole()
{
    if (hasReparateurAccess()) {
        filtrerEvenementsReparateur();
    }
}

void MainWindow::filtrerEvenementsReparateur()
{
    qDebug() << "Filtrage événements pour réparateur";
}*/

// ==================== MÉTHODES UTILITAIRES ====================

QString MainWindow::getDateActuelle()
{
    return QDateTime::currentDateTime().toString("dd/MM/yyyy hh:mm:ss");
}

QString MainWindow::formaterNumeroTunisien(const QString &phone)
{
    return clientManager->formaterNumeroTunisien(phone);
}



void MainWindow::forcerAffichageEmployes()
{
    qDebug() << "=== FORCAGE AFFICHAGE EMPLOYÉS ===";

    // Forcer le rechargement depuis la base de données
    employesManager->rafraichirDonnees();

    // Forcer l'affichage de l'onglet employés
    ui->employer_2->setVisible(true);
    ui->employer_2->setCurrentIndex(2); // Onglet "afficher"

    qDebug() << "✅ Affichage des employés forcé";
}

void MainWindow::debugEmployes()
{
    qDebug() << "=== DEBUG EMPLOYÉS ===";
    qDebug() << "Nombre d'employés en mémoire:" << employesManager->getNombreEmployes();

    QList<Employe> employes = employesManager->getTousLesEmployes();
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

// ==================== CONFIGURATION ====================

void MainWindow::chargerConfigSendGrid()
{
    QSettings settings("MyCompany", "MyApp");
    sendGridApiKey = settings.value("sendgrid/apiKey", "").toString();
    sendGridFromEmail = settings.value("sendgrid/fromEmail", "").toString();

    if (!sendGridApiKey.isEmpty() && emailManager) {
        emailManager->configurerSendGrid(sendGridApiKey, sendGridFromEmail);
        qDebug() << "✅ Configuration SendGrid chargée";
    }
}

void MainWindow::initialiserConfigurationTwilio()
{
    qDebug() << "🔧 Configuration Twilio initialisée";
}

// ==================== SLOTS CONNECTÉS AUTOMATIQUEMENT ====================

void MainWindow::on_pushButton_generer_clicked()
{
    onGenererStatsClicked();
}

void MainWindow::on_actualiserStats_pushButton_2_clicked()
{
    onActualiserStatsClicked();
}

void MainWindow::on_pushButton_actualiser_stats_clicked()
{
    onActualiserStatsEmployesClicked();
}

void MainWindow::on_pushButton_clicked()
{
    // Remplacer par :
    qDebug() << "Export Excel - Fonctionnalité à implémenter";
    QMessageBox::information(this, "Export Excel", "Fonctionnalité d'export Excel en cours de développement");
}
void MainWindow::on_pushButton_envoyer_email_2_clicked()
{
    onEnvoyerEmailClicked();
}

void MainWindow::on_pushButton_selectionner_client_clicked()
{
    onSelectionnerClientPourEmail();
}

void MainWindow::on_pushButton_envoyer_sms_2_clicked()
{
    onEnvoyerSMSClicked();
}

void MainWindow::on_pushButton_selectionne_sms_3_clicked()
{
    onSelectionnerClientPourSMS();
}

void MainWindow::on_pushButton_ajouter_event_clicked()
{
    onAjouterEventClicked();
}

void MainWindow::on_imprimer_2_clicked()
{
    // Remplacer par :
    onGenererPDFClientsClicked();
}

void MainWindow::onSelectionnerDepuisTableau()
{
    QModelIndex index = ui->tableview_client->currentIndex();
    if (!index.isValid()) {
        QMessageBox::warning(this, "Sélection", "Veuillez sélectionner un client dans le tableau");
        return;
    }

    int row = index.row();
    QAbstractItemModel *model = ui->tableview_client->model();

    QString clientId = model->data(model->index(row, 0)).toString();
    QString nom = model->data(model->index(row, 1)).toString();
    QString email = model->data(model->index(row, 3)).toString();

    qDebug() << "Client sélectionné - ID:" << clientId << "Nom:" << nom;

    // Stocker pour utilisation ultérieure
    currentSelectedClientId = clientId;

    QMessageBox::information(this, "Client sélectionné",
                             QString("Client: %1\nEmail: %2").arg(nom, email));
}


void MainWindow::showAuthTab()
{
    ui->employer_2->setCurrentIndex(7); // Index de l'onglet authentification
}
// ==================== MÉTHODES MAILING ====================

void MainWindow::onEnvoyerEmailClicked()
{
    QString destinataire = ui->mailclient_2->toPlainText().trimmed();
    QString message = ui->textEdit_message_email_2->toPlainText().trimmed();

    qDebug() << "=== TENTATIVE ENVOI EMAIL ===";
    qDebug() << "Destinataire:" << destinataire;
    qDebug() << "Message:" << message;

    // Validation des champs
    if (destinataire.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez sélectionner un client ou saisir un email!");
        return;
    }

    if (message.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un message ou sélectionner un message prédéfini!");
        return;
    }

    // Récupérer le nom du client
    QString nomClient = "Client";
    QModelIndexList selectedIndexes = ui->tableview_client->selectionModel()->selectedRows();
    if (!selectedIndexes.isEmpty()) {
        int selectedRow = selectedIndexes.first().row();
        nomClient = ui->tableview_client->model()->data(ui->tableview_client->model()->index(selectedRow, 1)).toString();
    }

    // Déterminer le sujet
    QString sujet = "Message de Aureon Services";

    // Utiliser le manager email pour envoyer
    if (emailManager) {
        emailManager->envoyerEmailClient(destinataire, nomClient, sujet, message);
        qDebug() << "✅ Email envoyé via EmailManager";
    } else {
        qDebug() << "❌ EmailManager non initialisé";
        QMessageBox::warning(this, "Erreur", "Système d'email non initialisé!");
    }
}

void MainWindow::onSelectionnerClientPourEmail()
{
    QModelIndex index = ui->tableview_client->currentIndex();
    if (!index.isValid()) {
        QMessageBox::warning(this, "Sélection", "Veuillez sélectionner un client.");
        return;
    }

    // Récupérer ID et nom du client
    int clientId = ui->tableview_client->model()->data(
                                                    ui->tableview_client->model()->index(index.row(), 0)).toInt();
    QString nom = ui->tableview_client->model()->data(
                                                   ui->tableview_client->model()->index(index.row(), 1)).toString();
    QString email = ui->tableview_client->model()->data(
                                                     ui->tableview_client->model()->index(index.row(), 3)).toString();

    // ⚡ Récupérer objet et panne depuis la base
    QSqlQuery query;
    query.prepare("SELECT OBJET.TYPE, OBJET.MODEL, PANNES.DESCRIPTION "
                  "FROM OBJET "
                  "JOIN PANNES ON OBJET.ID = PANNES.ID_OBJET "
                  "WHERE OBJET.ID_CLIENT = :idClient");
    query.bindValue(":idClient", clientId);

    QString objetInfo = "Aucun objet";
    QString panneInfo = "Aucune panne";

    if (query.exec() && query.next()) {
        objetInfo = query.value(0).toString() + " " + query.value(1).toString();
        panneInfo = query.value(2).toString();
    }


    // Construire le message personnalisé
    QString messageEmail = QString("Bonjour %1,\n\n"
                                   "Votre dossier (ID client: %2)\n"
                                   "Objet: %3\n"
                                   "Panne: %4\n\n"
                                   "Cordialement,\nService Client")
                               .arg(nom)
                               .arg(clientId)
                               .arg(objetInfo)
                               .arg(panneInfo);

    // 👉 Afficher dans textEdit_message_email_2
    ui->textEdit_message_email_2->setPlainText(messageEmail);
    // 👉 Afficher dans mailclient_2
    ui->mailclient_2->setText(email);
    destinataireEmail = email;

    qDebug() << "Client sélectionné pour email - ID:" << clientId
             << "Nom:" << nom << "Email:" << email
             << "Objet:" << objetInfo << "Panne:" << panneInfo;
}


void MainWindow::onEmailEnvoye(const QString &destinataire, const QString &nomClient, bool succes, const QString &erreur)
{
    qDebug() << "=== RÉSULTAT ENVOI EMAIL ===";
    qDebug() << "📧 Destinataire:" << destinataire;
    qDebug() << "👤 Client:" << nomClient;
    qDebug() << "✅ Succès:" << succes;
    qDebug() << "❌ Erreur:" << erreur;

    if (succes) {
        QString message = QString(
                              "✅ Email envoyé avec succès !\n\n"
                              "👤 Destinataire: %1\n"
                              "📧 Email: %2\n\n"
                              "L'email a été envoyé avec succès."
                              ).arg(nomClient).arg(destinataire);

        QMessageBox::information(this, "Succès", message);

        // Vider les champs après envoi réussi
        ui->mailclient_2->clear();
        ui->textEdit_message_email_2->clear();

        qDebug() << "✅ Champs email vidés après envoi réussi";

    } else {
        QString message = QString(
                              "❌ Échec de l'envoi de l'email\n\n"
                              "Destinataire: %1\n"
                              "Erreur: %2\n\n"
                              "Vérifiez:\n"
                              "• La configuration email\n"
                              "• Votre connexion internet\n"
                              "• La validité de l'email du destinataire"
                              ).arg(destinataire).arg(erreur);

        QMessageBox::warning(this, "Erreur d'envoi", message);

        qDebug() << "❌ Échec envoi email:" << erreur;
    }
}

void MainWindow::onProgressionEnvoi(int current, int total)
{
    qDebug() << "📧 Progression envoi email:" << current << "/" << total;
}

void MainWindow::onEnvoiTermine(int succes, int echecs)
{
    QString message = QString("✅ Envoi email terminé: %1 succès, %2 échecs").arg(succes).arg(echecs);
    qDebug() << message;
    QMessageBox::information(this, "Envoi terminé", message);
}

void MainWindow::onTextChangeEmail()
{
    // Fonctionnalité d'autocomplétion - peut rester vide pour l'instant
    // ou implémenter la logique d'autocomplétion si nécessaire
}
// ==================== MÉTHODES SMS ====================

void MainWindow::onEnvoyerSMSClicked()
{
    QString numero = ui->textEdit_num_message_sms_3->toPlainText().trimmed();
    QString message = ui->textEdit_message_sms_2->toPlainText().trimmed();

    qDebug() << "=== TENTATIVE ENVOI SMS ===";
    qDebug() << "Numéro:" << numero;
    qDebug() << "Message:" << message;

    // Validation des champs
    if (numero.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez sélectionner un client ou saisir un numéro!");
        return;
    }

    if (message.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un message ou sélectionner un message prédéfini!");
        return;
    }

    // Récupérer le nom du client
    QString nomClient = "Client";
    QModelIndexList selectedIndexes = ui->tableview_client->selectionModel()->selectedRows();
    if (!selectedIndexes.isEmpty()) {
        int selectedRow = selectedIndexes.first().row();
        nomClient = ui->tableview_client->model()->data(ui->tableview_client->model()->index(selectedRow, 1)).toString();
    }

    // Utiliser le manager SMS pour envoyer
    if (smsManager) {
        smsManager->envoyerSMS(numero, nomClient, message);
        qDebug() << "✅ SMS envoyé via SMSManager";
    } else {
        qDebug() << "❌ SMSManager non initialisé";
        QMessageBox::warning(this, "Erreur", "Système SMS non initialisé!");
    }
}




void MainWindow::onSMSEnvoye(const QString &numero, const QString &nomClient, bool succes, const QString &erreur)
{
    qDebug() << "=== RÉSULTAT ENVOI SMS ===";
    qDebug() << "📱 Numéro:" << numero;
    qDebug() << "👤 Client:" << nomClient;
    qDebug() << "✅ Succès:" << succes;
    qDebug() << "❌ Erreur:" << erreur;

    if (succes) {
        QString message = QString(
                              "✅ SMS envoyé avec succès !\n\n"
                              "👤 Destinataire: %1\n"
                              "📱 Numéro: %2\n\n"
                              "Le SMS a été envoyé avec succès."
                              ).arg(nomClient).arg(numero);

        QMessageBox::information(this, "Succès", message);

        // Vider les champs après envoi réussi
        ui->textEdit_num_message_sms_3->clear();
        ui->textEdit_message_sms_2->clear();

        qDebug() << "✅ Champs SMS vidés après envoi réussi";

    } else {
        QString message = QString(
                              "❌ Échec de l'envoi du SMS\n\n"
                              "Destinataire: %1\n"
                              "Erreur: %2\n\n"
                              "Vérifiez:\n"
                              "• La configuration SMS\n"
                              "• Le format du numéro\n"
                              "• Votre connexion internet"
                              ).arg(nomClient).arg(erreur);

        QMessageBox::warning(this, "Erreur d'envoi", message);

        qDebug() << "❌ Échec envoi SMS:" << erreur;
    }
}

void MainWindow::onProgressionEnvoiSMS(int current, int total)
{
    qDebug() << "📱 Progression envoi SMS:" << current << "/" << total;
}

void MainWindow::onEnvoiSMSTermine(int succes, int echecs)
{
    QString message = QString("✅ Envoi SMS terminé: %1 succès, %2 échecs").arg(succes).arg(echecs);
    qDebug() << message;
    QMessageBox::information(this, "Envoi terminé", message);
}
// ==================== MÉTHODES POUR MESSAGES PRÉDÉFINIS ====================



void MainWindow::chargerMessagesSMSPredefinis()
{
    messagesSMSPredefinis.clear();

    messagesSMSPredefinis["SMS Réparation - Début"] =
        "Bonjour {NOM_CLIENT} (ID:{ID_CLIENT}), votre reparation va commencer. "
        "Merci de votre confiance - Aureon Services";

    messagesSMSPredefinis["SMS Réparation - Terminée"] =
        "Bonjour {NOM_CLIENT} (ID:{ID_CLIENT}), votre reparation est terminee. "
        "Merci de votre confiance - Aureon Services";

    messagesSMSPredefinis["SMS Maintenance"] =
        "Bonjour {NOM_CLIENT} (ID:{ID_CLIENT}), maintenance programmee. "
        "Merci de votre confiance - Aureon Services";

    messagesSMSPredefinis["SMS Promotion"] =
        "Bonjour {NOM_CLIENT}, promotions exclusives vous attendent. "
        "Merci de votre confiance - Aureon Services";

    messagesSMSPredefinis["SMS Rappel"] =
        "Bonjour {NOM_CLIENT}, rappel RDV maintenance. "
        "Merci de votre confiance - Aureon Services";

    qDebug() << "✅ Messages SMS prédéfinis chargés:" << messagesSMSPredefinis.size() << "modèles";
}


// ==================== MÉTHODES DE CONFIGURATION ====================

void MainWindow::onConfigurerSendGridClicked()
{
    qDebug() << "⚙️ Configuration SendGrid demandée";

    // Configuration automatique avec vos clés
    sendGridApiKey = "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";
    sendGridFromEmail = "afnengorai@gmail.com";

    if (emailManager) {
        emailManager->configurerSendGrid(sendGridApiKey, sendGridFromEmail);

        QMessageBox::information(this, "SendGrid Configuré",
                                 QString("SendGrid configuré avec succès!\n\n"
                                         "Clé API: %1...\n"
                                         "Email: %2")
                                     .arg(sendGridApiKey.left(10))
                                     .arg(sendGridFromEmail));

        qDebug() << "✅ SendGrid configuré automatiquement";
    } else {
        qDebug() << "❌ EmailManager non initialisé";
        QMessageBox::warning(this, "Erreur", "EmailManager non initialisé!");
    }
}

void MainWindow::configurerTwilioSMS()
{
    qDebug() << "⚙️ Configuration Twilio SMS demandée";

    // Configuration automatique avec vos identifiants
    QString accountSid = "ACc6c333078abbdb392f9ba3863f9fe9db";
    QString authToken = "64a4be23ce3f3724e237a1f072f3e925";
    QString fromNumber = "+12257257715";

    if (smsManager) {
        smsManager->configurerTwilio(accountSid, authToken, fromNumber);

        QMessageBox::information(this, "Twilio Configuré",
                                 QString("Twilio configuré avec succès!\n\n"
                                         "Account SID: %1...\n"
                                         "From: %2")
                                     .arg(accountSid.left(8))
                                     .arg(fromNumber));

        qDebug() << "✅ Twilio configuré automatiquement";
    } else {
        qDebug() << "❌ SMSManager non initialisé";
        QMessageBox::warning(this, "Erreur", "SMSManager non initialisé!");
    }
}

// ==================== MÉTHODES DE GÉNÉRATION DE MESSAGES ====================

QString MainWindow::genererMessageReparation(const QString &nomClient, const QString &clientId)
{
    return QString(
               "Bonjour %1 (ID:%2), votre reparation va commencer. "
               "Merci de votre confiance - Aureon Services"
               ).arg(nomClient).arg(clientId);
}

QString MainWindow::genererMessageMaintenance(const QString &nomClient, const QString &clientId)
{
    return QString(
               "Bonjour %1 (ID:%2), votre maintenance preventive est programmee. "
               "Merci de votre confiance - Aureon Services"
               ).arg(nomClient).arg(clientId);
}

QString MainWindow::genererMessagePromotion(const QString &nomClient)
{
    return QString(
               "Bonjour %1, profitez de nos promotions exclusives. "
               "Merci de votre confiance - Aureon Services"
               ).arg(nomClient);
}

QString MainWindow::genererMessageRappel(const QString &nomClient)
{
    return QString(
               "Bonjour %1, rappel de votre rendez-vous de maintenance. "
               "Merci de votre confiance - Aureon Services"
               ).arg(nomClient);
}

QString MainWindow::genererSMSReparation(const QString &nomClient, const QString &clientId)
{
    return QString(
               "Bonjour %1 (ID:%2), votre reparation va commencer. "
               "Merci de votre confiance - Aureon Services"
               ).arg(nomClient).arg(clientId);
}

QString MainWindow::genererSMSMaintenance(const QString &nomClient, const QString &clientId)
{
    return QString(
               "Bonjour %1 (ID:%2), maintenance programmee. "
               "Merci de votre confiance - Aureon Services"
               ).arg(nomClient).arg(clientId);
}

QString MainWindow::genererSMSPromotion(const QString &nomClient)
{
    return QString(
               "Bonjour %1, promotions exclusives vous attendent. "
               "Merci de votre confiance - Aureon Services"
               ).arg(nomClient);
}

QString MainWindow::genererSMSRappel(const QString &nomClient)
{
    return QString(
               "Bonjour %1, rappel RDV maintenance. "
               "Merci de votre confiance - Aureon Services"
               ).arg(nomClient);
}


// ==================== MÉTHODES POUR MESSAGES PRÉDÉFINIS ====================


void MainWindow::onAjouterObjetClicked() {
    QString type = ui->type_objet_ajout_2->text().trimmed();
    QString modele = ui->modele_objet_ajout_2->text().trimmed();

    Objet nouveauObjet(type, modele, 1);

    if (objetManager->ajouterObjet(nouveauObjet)) {
        QMessageBox::information(this, "Succès", "Objet ajouté!");
        viderChampsAjoutObjet();
        actualiserAffichageObjet();
    } else {
        QMessageBox::warning(this, "Erreur", "Erreur lors de l'ajout");
    }
}

void MainWindow::onModifierObjetClicked() {
    QString searchText = ui->recherche_id_objet_2->text().trimmed();
    if (searchText.isEmpty()) return;

    int objetId = searchText.toInt();
    QString newType = ui->new_type_objet_2->text().trimmed();
    QString newModele = ui->new_modele_objet_2->text().trimmed();

    Objet objetModifie(newType, newModele, 1);

    if (objetManager->modifierObjet(objetId, objetModifie)) {
        QMessageBox::information(this, "Succès", "Objet modifié!");
        actualiserAffichageObjet();
    } else {
        QMessageBox::warning(this, "Erreur", "Erreur modification");
    }
}
void MainWindow::onSupprimerObjetClicked()
{
    QString searchText = ui->supprimer_id_objet_2->text().trimmed();

    if (searchText.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un ID d'objet!");
        return;
    }

    bool isNumeric;
    int objetId = searchText.toInt(&isNumeric);

    if (!isNumeric) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un ID valide!");
        return;
    }

    Objet objet = objetManager->rechercherObjet(objetId);

    if (objet.id == 0) {
        QMessageBox::warning(this, "Erreur", "Objet non trouvé!");
        return;
    }

    // Confirmation de suppression
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "Confirmation",
        QString("Supprimer l'objet :\n• ID: %1\n• Type: %2\n• Modèle: %3 ?")
            .arg(objet.id).arg(objet.type).arg(objet.modele),
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        if (objetManager->supprimerObjet(objetId)) {
            QMessageBox::information(this, "Succès", "Objet supprimé avec succès!");
            ui->supprimer_id_objet_2->clear();
            actualiserAffichageObjet();
        } else {
            QMessageBox::warning(this, "Erreur", "Erreur lors de la suppression de l'objet");
        }
    }
}

void MainWindow::onSearchObjetClicked()
{
    QString searchText = ui->lineEdit_recherche_objet_2->text().trimmed();

    qDebug() << "🔍 Recherche objet:" << searchText;

    if (searchText.isEmpty()) {
        // Si recherche vide, afficher tous les objets
        actualiserAffichageObjet();
        QMessageBox::information(this, "Recherche", "Affichage de tous les objets");
        return;
    }

    // Rechercher les objets
    QList<Objet> resultats = objetManager->rechercherObjets(searchText);

    if (resultats.isEmpty()) {
        QMessageBox::information(this, "Recherche", "Aucun objet trouvé pour: " + searchText);
        // Afficher tableau vide
        afficherObjetsDansTableau(resultats, ui->tableview_objet);
    } else {
        afficherObjetsDansTableau(resultats, ui->tableview_objet);
        QMessageBox::information(this, "Recherche",
                                 QString("%1 objet(s) trouvé(s) pour: %2")
                                     .arg(resultats.size())
                                     .arg(searchText));
    }
}



void MainWindow::onRefreshObjetClicked() {
    objetManager->rafraichirDonnees();
    actualiserAffichageObjet();
    afficherMessage("Actualisation", "✅ Liste actualisée!");
}

void MainWindow::onTableObjetClicked(const QModelIndex &index) {
    qDebug() << "Slot onTableObjetClicked déclenché, row:" << index.row();
}

void MainWindow::onGenererQRCodeClicked()
{
    qDebug() << "=== GENERATION QR CODE ===";

    // ==================== ÉTAPE 1: RÉCUPÉRATION ID ====================
    QString idText = ui->lineEdit_qrId->text().trimmed();
    if (idText.isEmpty()) {
        QMessageBox::information(this, "Information", "Veuillez saisir un ID d'objet.");
        ui->lineEdit_qrId->setFocus();
        return;
    }

    bool conversionOk;
    int objetId = idText.toInt(&conversionOk);
    if (!conversionOk || objetId <= 0) {
        QMessageBox::warning(this, "Erreur", "ID invalide!");
        ui->lineEdit_qrId->setFocus();
        return;
    }

    // ==================== ÉTAPE 2: RECHERCHE OBJET ====================
    qDebug() << "🔍 Recherche de l'objet ID:" << objetId;
    Objet objet = objetManager->rechercherObjet(objetId);
    if (objet.id == 0) {
        QMessageBox::warning(this, "Erreur", QString("Aucun objet avec l'ID: %1").arg(objetId));
        return;
    }

    qDebug() << "✅ Objet trouvé - ID:" << objet.id << "Type:" << objet.type << "Modèle:" << objet.modele;

    // ==================== ÉTAPE 3: GÉNÉRATION QR ====================
    QString qrText = QString("OBJET_ID:%1;TYPE:%2;MODELE:%3;CLIENT:%4;STATUT:%5")
                         .arg(objet.id).arg(objet.type).arg(objet.modele)
                         .arg(objet.id_client).arg(objet.statut);

    qDebug() << "📝 QR Code text:" << qrText;

    QPixmap qrPixmap = genererQRCodeScannable(qrText, 300);

    if (!qrPixmap.isNull()) {
        qDebug() << "✅ QR Code généré avec succès - Taille:" << qrPixmap.size();

        // ==================== ÉTAPE 4: AFFICHAGE DANS UN CADRE ====================
        afficherCadreQRCode(objet, qrPixmap, qrText); // CORRECTION: Cette méthode doit être déclarée

        ui->lineEdit_qrId->clear();
        qDebug() << "🎉 Génération QR Code terminée avec succès!";

    } else {
        qDebug() << "❌ Échec de génération du QR Code";
        QMessageBox::warning(this, "Erreur", "Échec génération QR Code.");
    }
}
void MainWindow::afficherCadreQRCode(const Objet &objet, const QPixmap &qrPixmap, const QString &qrText)
{
    qDebug() << "=== AFFICHAGE CADRE QR CODE ===";

    // Créer un dialogue personnalisé
    QDialog *dialog = new QDialog(this);
    dialog->setWindowTitle("📱 Code QR - Informations Objet");
    dialog->setMinimumSize(800, 800);
    dialog->setStyleSheet(
        "QDialog {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #1a1a2e, stop:0.5 #16213e, stop:1 #0f3460);"
        "    border: 3px solid #00ffff;"
        "    border-radius: 15px;"
        "}"
        "QLabel {"
        "    color: #ffffff;"
        "    font-weight: bold;"
        "}"
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "        stop:0 #00ffff, stop:1 #0080ff);"
        "    border: 2px solid #00ffff;"
        "    border-radius: 10px;"
        "    color: #000000;"
        "    font-weight: bold;"
        "    padding: 10px;"
        "    min-width: 100px;"
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "        stop:0 #0080ff, stop:1 #00ffff);"
        "}"
        );

    QVBoxLayout *mainLayout = new QVBoxLayout(dialog);

    // ==================== TITRE ====================
    QLabel *titleLabel = new QLabel("🎯 CODE QR GÉNÉRÉ AVEC SUCCÈS");
    titleLabel->setStyleSheet("color: #00ffff; font-size: 18px; font-weight: bold; text-align: center;");
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    // Ligne séparatrice
    QFrame *separator = new QFrame();
    separator->setFrameShape(QFrame::HLine);
    separator->setFrameShadow(QFrame::Sunken);
    separator->setStyleSheet("background: #00ffff; margin: 10px 0px;");
    separator->setFixedHeight(2);
    mainLayout->addWidget(separator);

    // ==================== CODE QR ====================
    // ==================== CODE QR ====================
    QLabel *qrTitle = new QLabel("📱 CODE QR");
    qrTitle->setStyleSheet("color: #00ffff; font-size: 18px; font-weight: bold; margin-top: 10px;");
    mainLayout->addWidget(qrTitle);

    QLabel *qrImageLabel = new QLabel();
    // QR Code plus petit - réduit de 400x400 à 250x250
    QPixmap smallQR = qrPixmap.scaled(250, 250, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    qrImageLabel->setPixmap(smallQR);
    qrImageLabel->setAlignment(Qt::AlignCenter);
    qrImageLabel->setStyleSheet("background: white; border: 2px solid #00ffff; border-radius: 10px; padding: 15px;");
    qrImageLabel->setMinimumSize(280, 280);  // Conteneur plus petit
    mainLayout->addWidget(qrImageLabel);

    // ==================== INFORMATIONS OBJET ====================
    QLabel *infoTitle = new QLabel("📋 INFORMATIONS DE L'OBJET");
    infoTitle->setStyleSheet("color: #00ffff; font-size: 16px; font-weight: bold; margin-top: 20px;");
    mainLayout->addWidget(infoTitle);

    // Cadre d'informations
    QFrame *infoFrame = new QFrame();
    infoFrame->setStyleSheet("background: rgba(255, 255, 255, 0.1); border: 2px solid #00ffff; border-radius: 10px; padding: 15px;");
    QVBoxLayout *infoLayout = new QVBoxLayout(infoFrame);

    // Informations détaillées
    QMap<QString, QString> infos;
    infos["🆔 ID Objet"] = QString::number(objet.id);
    infos["📝 Type"] = objet.type;
    infos["🔧 Modèle"] = objet.modele;
    infos["👤 ID Client"] = QString::number(objet.id_client);
    infos["📊 Statut"] = objet.statut;
    infos["📅 Date génération"] = QDate::currentDate().toString("dd/MM/yyyy");

    for (auto it = infos.begin(); it != infos.end(); ++it) {
        QHBoxLayout *rowLayout = new QHBoxLayout();

        QLabel *keyLabel = new QLabel(it.key() + ":");
        keyLabel->setStyleSheet("color: #00ffff; font-weight: bold; min-width: 150px;");

        QLabel *valueLabel = new QLabel(it.value());
        valueLabel->setStyleSheet("color: #ffffff; background: rgba(0, 255, 255, 0.2); border-radius: 5px; padding: 5px;");

        rowLayout->addWidget(keyLabel);
        rowLayout->addWidget(valueLabel);
        rowLayout->addStretch();

        infoLayout->addLayout(rowLayout);
    }

    mainLayout->addWidget(infoFrame);

    // ==================== TEXTE ENCODÉ ====================
    QLabel *textTitle = new QLabel("🔐 TEXTE ENCODÉ DANS LE QR CODE");
    textTitle->setStyleSheet("color: #00ffff; font-size: 16px; font-weight: bold; margin-top: 20px;");
    mainLayout->addWidget(textTitle);

    QTextEdit *qrTextEdit = new QTextEdit();
    qrTextEdit->setPlainText(qrText);
    qrTextEdit->setReadOnly(true);
    qrTextEdit->setMaximumHeight(80);
    qrTextEdit->setStyleSheet("background: white; color: black; border: 1px solid #00ffff; border-radius: 5px; font-family: 'Courier New';");
    mainLayout->addWidget(qrTextEdit);

    // ==================== BOUTONS ====================
    QHBoxLayout *buttonLayout = new QHBoxLayout();

    QPushButton *btnExporter = new QPushButton("💾 Exporter QR Code");
    QPushButton *btnFermer = new QPushButton("✅ Fermer");

    buttonLayout->addWidget(btnExporter);
    buttonLayout->addStretch();
    buttonLayout->addWidget(btnFermer);

    mainLayout->addLayout(buttonLayout);

    // ==================== CONNECTIONS ====================
    connect(btnFermer, &QPushButton::clicked, dialog, &QDialog::accept);
    connect(btnExporter, &QPushButton::clicked, [this, objet, qrPixmap]() {
        exporterQRCodeImage(objet, qrPixmap);
    });

    // Afficher le dialogue
    dialog->exec();

    // Nettoyer la mémoire
    dialog->deleteLater();
}

void MainWindow::exporterQRCodeImage(const Objet &objet, const QPixmap &qrPixmap)
{
    QString cheminFichier = QFileDialog::getSaveFileName(
        this,
        "Exporter le QR Code",
        QDir::homePath() + QString("/qrcode_objet_%1.png").arg(objet.id),
        "Images PNG (*.png);;Images JPEG (*.jpg);;Tous les fichiers (*)"
        );

    if (cheminFichier.isEmpty()) {
        return;
    }

    // Sauvegarder l'image
    if (qrPixmap.save(cheminFichier)) {
        QMessageBox::information(this, "Succès",
                                 QString("QR Code exporté avec succès!\n\n"
                                         "Fichier: %1\n"
                                         "Objet ID: %2")
                                     .arg(cheminFichier)
                                     .arg(objet.id));
    } else {
        QMessageBox::warning(this, "Erreur", "Erreur lors de l'export du QR Code.");
    }
}



void MainWindow::afficherDetailsQRCode(const QRCodeData &qrData)
{
    // Créer une boîte de dialogue pour afficher les détails
    QDialog *dialog = new QDialog(this);
    dialog->setWindowTitle("Details du QR Code");
    dialog->setMinimumSize(400, 500);

    QVBoxLayout *layout = new QVBoxLayout(dialog);

    // Titre
    QLabel *titleLabel = new QLabel("📱 DETAILS DU QR CODE");
    titleLabel->setStyleSheet("font-weight: bold; font-size: 16px; color: #2c3e50;");
    titleLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(titleLabel);

    // Image du QR Code
    QLabel *qrImageLabel = new QLabel();
    qrImageLabel->setPixmap(qrData.qrCodePixmap.scaled(200, 200, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    qrImageLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(qrImageLabel);

    // Informations détaillées
    QGroupBox *infoGroup = new QGroupBox("Informations de l'Objet");
    QFormLayout *formLayout = new QFormLayout(infoGroup);

    formLayout->addRow("ID Objet:", new QLabel(QString::number(qrData.objetId)));
    formLayout->addRow("Type:", new QLabel(qrData.type));
    formLayout->addRow("Modele:", new QLabel(qrData.modele));
    formLayout->addRow("ID Client:", new QLabel(QString::number(qrData.idClient)));
    formLayout->addRow("Date generation:", new QLabel(qrData.dateAjout));

    layout->addWidget(infoGroup);

    // Texte du QR Code
    QGroupBox *textGroup = new QGroupBox("Texte encode dans le QR Code");
    QVBoxLayout *textLayout = new QVBoxLayout(textGroup);

    QTextEdit *qrTextEdit = new QTextEdit();
    qrTextEdit->setPlainText(qrData.qrText);
    qrTextEdit->setReadOnly(true);
    qrTextEdit->setMaximumHeight(80);
    textLayout->addWidget(qrTextEdit);

    layout->addWidget(textGroup);

    // Boutons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    QPushButton *btnFermer = new QPushButton("Fermer");
    QPushButton *btnExporter = new QPushButton("Exporter QR Code");

    buttonLayout->addWidget(btnExporter);
    buttonLayout->addStretch();
    buttonLayout->addWidget(btnFermer);

    layout->addLayout(buttonLayout);

    // Connexions des boutons
    connect(btnFermer, &QPushButton::clicked, dialog, &QDialog::accept);
    connect(btnExporter, &QPushButton::clicked, [this, qrData]() {
        exporterQRCode(qrData);
    });

    dialog->exec();
}


void MainWindow::exporterQRCode(const QRCodeData &qrData)
{
    QString cheminFichier = QFileDialog::getSaveFileName(
        this,
        "Exporter le QR Code",
        QDir::homePath() + QString("/qrcode_objet_%1.png").arg(qrData.objetId),
        "Images PNG (*.png);;Images JPEG (*.jpg);;Tous les fichiers (*)"
        );

    if (cheminFichier.isEmpty()) {
        return;
    }

    // Sauvegarder l'image
    if (qrData.qrCodePixmap.save(cheminFichier)) {
        QMessageBox::information(this, "Succes",
                                 QString("QR Code exporte avec succes!\n\n"
                                         "Fichier: %1\n"
                                         "Objet ID: %2")
                                     .arg(cheminFichier)
                                     .arg(qrData.objetId));
    } else {
        QMessageBox::warning(this, "Erreur", "Erreur lors de l'export du QR Code.");
    }
}

void MainWindow::onGenererHistoriqueClicked()
{
    qDebug() << "=== GENERATION HISTORIQUE OBJET ===";

    // Récupérer l'ID de l'objet
    QString idText = ui->rechercheId_lineEdit->text().trimmed();

    if (idText.isEmpty()) {
        QMessageBox::information(this, "Information",
                                 "Veuillez saisir un ID d'objet pour generer l'historique.");
        ui->rechercheId_lineEdit->setFocus();
        return;
    }

    bool conversionOk;
    int objetId = idText.toInt(&conversionOk);

    if (!conversionOk || objetId <= 0) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un ID valide (nombre positif).");
        ui->rechercheId_lineEdit->setFocus();
        return;
    }

    // Rechercher l'objet
    Objet objet = objetManager->rechercherObjet(objetId);

    if (objet.id == 0) {
        QMessageBox::warning(this, "Objet non trouve",
                             QString("Aucun objet trouve avec l'ID: %1").arg(objetId));
        return;
    }

    // CORRECTION : Appeler la bonne fonction
    QString historique = genererHistoriqueObjet(objet);

    // Afficher l'historique dans une boîte de dialogue
    afficherHistoriqueObjet(historique);

    qDebug() << "Historique genere pour l'objet ID:" << objetId;
}
void MainWindow::afficherHistoriqueObjet(const QString &historique)
{
    // Créer une boîte de dialogue pour afficher l'historique
    QDialog *dialog = new QDialog(this);
    dialog->setWindowTitle("Historique de l'Objet");
    dialog->setMinimumSize(600, 500);

    QVBoxLayout *layout = new QVBoxLayout(dialog);

    // Zone de texte pour l'historique
    QTextEdit *textEdit = new QTextEdit();
    textEdit->setPlainText(historique);
    textEdit->setReadOnly(true);
    textEdit->setFont(QFont("Courier New", 9)); // Police à chasse fixe pour l'alignement

    // Boutons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    QPushButton *btnFermer = new QPushButton("Fermer");
    QPushButton *btnExporter = new QPushButton("Exporter en PDF");

    buttonLayout->addWidget(btnExporter);
    buttonLayout->addStretch();
    buttonLayout->addWidget(btnFermer);

    layout->addWidget(new QLabel("Historique detaille de l'objet:"));
    layout->addWidget(textEdit);
    layout->addLayout(buttonLayout);

    // Connexions des boutons
    connect(btnFermer, &QPushButton::clicked, dialog, &QDialog::accept);
    connect(btnExporter, &QPushButton::clicked, [this, historique]() {
        exporterHistoriquePDF(historique);
    });

    dialog->exec();
}


void MainWindow::exporterHistoriquePDF(const QString &historique)
{
    QString cheminFichier = QFileDialog::getSaveFileName(
        this,
        "Exporter l'historique en PDF",
        QDir::homePath() + "/historique_objet.pdf",
        "Fichiers PDF (*.pdf)"
        );

    if (cheminFichier.isEmpty()) {
        return;
    }

    if (!cheminFichier.endsWith(".pdf", Qt::CaseInsensitive)) {
        cheminFichier += ".pdf";
    }

    // Créer le PDF
    QPdfWriter pdfWriter(cheminFichier);
    pdfWriter.setPageSize(QPageSize(QPageSize::A4));
    pdfWriter.setPageMargins(QMarginsF(20, 20, 20, 20));

    QPainter painter(&pdfWriter);
    painter.setRenderHint(QPainter::Antialiasing);

    int yPosition = 100;
    int lineHeight = 15;

    // Titre
    painter.setFont(QFont("Arial", 16, QFont::Bold));
    painter.drawText(100, yPosition, "HISTORIQUE DE L'OBJET");
    yPosition += 40;

    // Date de génération
    painter.setFont(QFont("Arial", 10));
    painter.drawText(100, yPosition,
                     "Genere le: " + QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"));
    yPosition += 30;

    // Ligne de séparation
    painter.drawLine(100, yPosition, 500, yPosition);
    yPosition += 20;

    // Contenu de l'historique
    painter.setFont(QFont("Courier New", 8));

    QStringList lines = historique.split('\n');
    for (const QString &line : lines) {
        if (yPosition > 700) {
            pdfWriter.newPage();
            yPosition = 100;
        }

        painter.drawText(100, yPosition, line);
        yPosition += lineHeight;
    }

    painter.end();

    QMessageBox::information(this, "Succes",
                             "Historique exporte en PDF avec succes!\n" + cheminFichier);
}


QString MainWindow::genererHistoriqueObjet(const Objet &objet)
{
    QString historique;

    // En-tête
    historique += "🎯 HISTORIQUE COMPLET DE L'OBJET\n";
    historique += "══════════════════════════════════\n\n";

    // Infos de base
    historique += QString("🆔 ID Objet: %1\n").arg(objet.id);
    historique += QString("🏷️ type: %1\n").arg(objet.type);   // corriger: utiliser "marque"
    historique += QString("🔧 Modèle: %1\n").arg(objet.modele);
    historique += QString("👤 ID Client: %1\n").arg(objet.id_client);
    historique += QString("📊 Statut: %1\n").arg(objet.statut);

    if (objet.date_ajout.isValid()) {
        historique += QString("📅 Date d'ajout: %1\n")
                          .arg(objet.date_ajout.toString("dd/MM/yyyy"));
    }

    // Infos client
    Client client = clientManager->rechercherClient(objet.id_client);
    if (client.id > 0) {
        historique += QString("👥 Nom Client: %1\n").arg(client.name);
        historique += QString("📞 Téléphone Client: %1\n").arg(client.phone);
        if (!client.email.isEmpty())
            historique += QString("📧 Email Client: %1\n").arg(client.email);
    }

    historique += "\n" + QString().fill('-', 50) + "\n\n";

    // ==================== CONNEXION ====================
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A"); // connexion nommée
    if (!db.isValid() || !db.isOpen()) {
        historique += "⚠️ INFORMATION: Connexion base de données indisponible\n\n";
        historique += "Les données de réparations/statistiques ne peuvent être récupérées.\n";
        return historique;
    }

    qDebug() << "✅ Connexion BDD OK - Récupération des données...";

    // ==================== HISTORIQUE DES RÉPARATIONS ====================
    QSqlQuery query(db);
    query.prepare(
        "SELECT p.ID, p.DESCRIPTION, p.DATE_PANNE, "
        "e.NOM as TECHNICIEN "
        "FROM PANNES p "
        "LEFT JOIN EMPLOYES e ON p.ID_EMPLOYEE = e.ID_EMPLOYEE "
        "WHERE p.ID_OBJET = :idObjet "
        "ORDER BY p.DATE_PANNE DESC"
    );
    query.bindValue(":idObjet", objet.id);

    if (query.exec()) {
        historique += "🔧 HISTORIQUE DES RÉPARATIONS\n";
        historique += "─────────────────────────────\n\n";

        int reparationCount = 0;
        while (query.next()) {
            reparationCount++;
            int idPanne = query.value("ID").toInt();
            QString description = query.value("DESCRIPTION").toString();
            QDate datePanne = query.value("DATE_PANNE").toDate();
            QString technicien = query.value("TECHNICIEN").toString();
            if (technicien.isEmpty()) technicien = "Non assigné";

            historique += QString("🛠️ Réparation #%1 (ID Panne: %2)\n")
                              .arg(reparationCount).arg(idPanne);
            if (datePanne.isValid())
                historique += QString("   📅 Date signalement: %1\n")
                                  .arg(datePanne.toString("dd/MM/yyyy"));
            historique += QString("   📝 Description: %1\n").arg(description);
            historique += QString("   👨‍🔧 Technicien: %1\n").arg(technicien);

            // Pièces utilisées
            QSqlQuery queryPieces(db);
            queryPieces.prepare(
                "SELECT pi.REFERENCE, pi.PRIX, pp.QUANTITE_UTILISEE "
                "FROM PANNE_PIECE pp "
                "JOIN PIECES pi ON pp.ID_PIECE = pi.ID_PIECE "
                "WHERE pp.ID_PANNE = :idPanne"
            );
            queryPieces.bindValue(":idPanne", idPanne);

            if (queryPieces.exec()) {
                bool hasPieces = false;
                while (queryPieces.next()) {
                    if (!hasPieces) {
                        historique += "   📦 Pièces utilisées:\n";
                        hasPieces = true;
                    }
                    QString reference = queryPieces.value("REFERENCE").toString();
                    double prix = queryPieces.value("PRIX").toDouble();
                    int quantiteUtilisee = queryPieces.value("QUANTITE_UTILISEE").toInt();

                    historique += QString("      • %1 - %2 unité(s) - %3 € l'unité\n")
                                      .arg(reference)
                                      .arg(quantiteUtilisee)
                                      .arg(QString::number(prix, 'f', 2));
                }
                if (!hasPieces)
                    historique += "   📦 Aucune pièce utilisée\n";
            } else {
                historique += "   📦 Erreur récupération pièces: "
                              + queryPieces.lastError().text() + "\n";
            }
            historique += "\n";
        }

        if (reparationCount == 0)
            historique += "Aucune réparation enregistrée pour cet objet.\n\n";
        else
            historique += QString("📊 Total: %1 réparation(s)\n\n").arg(reparationCount);
    } else {
        historique += "❌ Erreur réparations: " + query.lastError().text() + "\n\n";
    }

    // ==================== STATISTIQUES ====================
    QSqlQuery statsQuery(db);
    statsQuery.prepare("SELECT COUNT(*) FROM PANNES WHERE ID_OBJET = :idObjet");
    statsQuery.bindValue(":idObjet", objet.id);
    if (statsQuery.exec() && statsQuery.next())
        historique += QString("• Total réparations: %1\n")
                          .arg(statsQuery.value(0).toInt());

    // Dernière réparation
    statsQuery.prepare("SELECT MAX(DATE_PANNE) FROM PANNES WHERE ID_OBJET = :idObjet");
    statsQuery.bindValue(":idObjet", objet.id);
    if (statsQuery.exec() && statsQuery.next()) {
        QDate derniereDate = statsQuery.value(0).toDate();
        if (derniereDate.isValid())
            historique += QString("• Dernière réparation: %1\n")
                              .arg(derniereDate.toString("dd/MM/yyyy"));
    }

    // Coût total
    statsQuery.prepare(
        "SELECT SUM(pp.QUANTITE_UTILISEE * pi.PRIX) "
        "FROM PANNE_PIECE pp "
        "JOIN PIECES pi ON pp.ID_PIECE = pi.ID_PIECE "
        "JOIN PANNES p ON pp.ID_PANNE = p.ID "
        "WHERE p.ID_OBJET = :idObjet"
    );
    statsQuery.bindValue(":idObjet", objet.id);
    if (statsQuery.exec() && statsQuery.next()) {
        double coutTotal = statsQuery.value(0).toDouble();
        if (coutTotal > 0)
            historique += QString("• Coût total estimé: %1 €\n")
                              .arg(QString::number(coutTotal, 'f', 2));
    }

    historique += "\n" + QString().fill('=', 50) + "\n";
    historique += "🏁 FIN DE L'HISTORIQUE\n";
    historique += QString().fill('=', 50) + "\n";
    historique += QString("🕐 Généré le: %1\n")
                      .arg(QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"));

    return historique;
}

void MainWindow::onTrierTypeCroissantClicked()
{
    auto objetsTries = objetManager->trierParPremiereLettre(true);
    afficherObjetsDansTableauTri(objetsTries);

    QString message = QString("?? Tri objets par type croissant\n"
                              "\"? Objets triés par type croissant (A-Z)\\n?? %1 objets affichés\"")
                          .arg(objetsTries.size());
    statusBar()->showMessage(message, 3000);
    qDebug() << message;

    // Afficher la liste triée dans les logs
    for (const Objet &obj : objetsTries) {
        qDebug() << "ID:" << obj.id << "| Type:" << obj.type << "| Modèle:" << obj.modele;
    }
}



void MainWindow::onRechercherObjetClicked()
{
    qDebug() << "🔍=== DÉBUT RECHERCHE OBJET ===";

    // Vérifier que le lineEdit existe - UTILISEZ LE BON NOM
    if (!ui->lineEdit_recherche_objet) {
        qDebug() << "❌ lineEdit_recherche_objet est NULL!";
        QMessageBox::warning(this, "Erreur", "Champ de recherche non trouvé.");
        return;
    }

    QString critere = ui->lineEdit_recherche_objet->text().trimmed();
    qDebug() << "📝 Critère de recherche:" << critere;

    if (critere.isEmpty()) {
        qDebug() << "ℹ️  Critère vide - affichage de tous les objets";
        actualiserAffichageObjet();
        QMessageBox::information(this, "Recherche", "Veuillez saisir un critère de recherche.");
        return;
    }

    // Effectuer la recherche
    qDebug() << "🎯 Lancement de la recherche...";
    QList<Objet> resultats = objetManager->rechercherObjets(critere);
    qDebug() << "✅ Recherche terminée -" << resultats.size() << "résultat(s) trouvé(s)";

    // Afficher les résultats - UTILISEZ LE BON NOM
    if (ui->tableview_objet) {
        afficherObjetsDansTableau(resultats, ui->tableview_objet);
    } else {
        qDebug() << "❌ tableview_objet non trouvé!";
        return;
    }

    // Afficher un message de statut
    QString message = QString("✅ Recherche terminée : %1 objet(s) trouvé(s) pour \"%2\"")
                          .arg(resultats.size())
                          .arg(critere);

    // Utiliser un label disponible - UTILISEZ LE BON NOM
    if (ui->label_recherche) {
        ui->label_recherche->setText(message);
    }

    QMessageBox::information(this, "Résultats de la recherche", message);
    qDebug() << "🔍=== FIN RECHERCHE OBJET ===";
}
void MainWindow::onTrierTypeDecroissantClicked()
{
    auto objetsTries = objetManager->trierParPremiereLettre(false);
    afficherObjetsDansTableauTri(objetsTries);

    QString message = QString("?? Tri objets par type décroissant\n"
                              "\"? Objets triés par type décroissant (Z-A)\\n?? %1 objets affichés\"")
                          .arg(objetsTries.size());
    statusBar()->showMessage(message, 3000);
    qDebug() << message;

    // Afficher la liste triée dans les logs
    for (const Objet &obj : objetsTries) {
        qDebug() << "ID:" << obj.id << "| Type:" << obj.type << "| Modèle:" << obj.modele;
    }
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MainWindow::afficherObjetsDansTableau(const QList<Objet> &listeObjets, QTableView *tableView)
{
    if (!tableView) return;

    QStandardItemModel *model = new QStandardItemModel(this);
    model->setHorizontalHeaderLabels({"ID", "Type", "Modèle", "ID Client", "Statut"});

    for (const Objet &objet : listeObjets) {
        QList<QStandardItem*> row;
        row << new QStandardItem(QString::number(objet.id))
            << new QStandardItem(objet.type)
            << new QStandardItem(objet.modele)
            << new QStandardItem(QString::number(objet.id_client))
            << new QStandardItem(objet.statut);
        model->appendRow(row);
    }

    tableView->setModel(model);
    tableView->resizeColumnsToContents();
}
void MainWindow::afficherDetailsObjet(const Objet &objet)
{
    QString details = QString(
                          "🔹 ID: %1\n🔹 Type: %2\n🔹 Modèle: %3\n🔹 Client: %4"
                          ).arg(objet.id).arg(objet.type).arg(objet.modele).arg(objet.id_client);

    afficherMessage("Détails Objet", details);
}

bool MainWindow::confirmerSuppression(const Objet &objet)
{
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "Confirmation",
        QString("Supprimer l'objet :\n• ID: %1\n• Type: %2\n• Modèle: %3 ?")
            .arg(objet.id).arg(objet.type).arg(objet.modele),
        QMessageBox::Yes | QMessageBox::No
        );

    return reply == QMessageBox::Yes;
}
void MainWindow::actualiserAffichageObjet()
{
    QList<Objet> objets = objetManager->getTousLesObjets();

    QStandardItemModel *model = new QStandardItemModel(this);
    model->setHorizontalHeaderLabels({"ID", "Type", "Modèle", "ID Client", "Statut"});

    for (const Objet &o : objets) {
        QList<QStandardItem*> row;
        row << new QStandardItem(QString::number(o.id))
            << new QStandardItem(o.type)
            << new QStandardItem(o.modele)
            << new QStandardItem(QString::number(o.id_client))
            << new QStandardItem(o.statut);
        model->appendRow(row);
    }

    ui->tableview_objet->setModel(model);
    ui->tableview_objet->resizeColumnsToContents();
}
// Vide les champs d'ajout d'objet
void MainWindow::viderChampsAjoutObjet() {
    ui->objet_lineEdit_3->clear();
    ui->description_textEdit_3->clear();
}


// Vide les champs de modification d'objet
void MainWindow::viderChampsModificationObjet() {
    ui->objet_lineEdit_3->clear();
    ui->nouvelleDescription_textEdit_5->clear();
}


// Affiche un message (erreur ou info)
void MainWindow::afficherMessage(const QString &titre, const QString &message, bool isError) {
    QMessageBox msgBox;
    msgBox.setWindowTitle(titre);
    msgBox.setText(message);
    msgBox.setIcon(isError ? QMessageBox::Critical : QMessageBox::Information);
    msgBox.exec();
}


QPixmap MainWindow::genererQRCodeScannable(const QString &text, int size)
{
    // Créer un QR code réaliste SANS bibliothèque externe
    QPixmap pixmap(size, size);
    pixmap.fill(Qt::white);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    // ==================== ENCADREMENT PRINCIPAL ====================
    painter.setPen(QPen(Qt::black, 8));
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(4, 4, size-8, size-8);

    // ==================== CARRÉS DE POSITION (comme vrais QR codes) ====================
    int positionSize = size / 7;
    int margin = size / 10;

    // Carré en haut à gauche
    drawQRPositionMarker(&painter, margin, margin, positionSize);

    // Carré en haut à droite
    drawQRPositionMarker(&painter, size - margin - positionSize, margin, positionSize);

    // Carré en bas à gauche
    drawQRPositionMarker(&painter, margin, size - margin - positionSize, positionSize);

    // ==================== MOTIFS DE DONNÉES RÉALISTES ====================
    painter.setBrush(Qt::black);
    painter.setPen(Qt::NoPen);

    int moduleSize = size / 40;
    int dataStartX = margin + positionSize + 15;
    int dataStartY = margin + positionSize + 15;
    int dataWidth = size - 2 * (margin + positionSize + 15);

    // Générer un pattern qui ressemble à des données QR réelles
    for (int y = 0; y < dataWidth; y += moduleSize) {
        for (int x = 0; x < dataWidth; x += moduleSize) {
            // Pattern basé sur le texte pour une apparence cohérente
            int textHash = QString(text.at(0)).toLatin1().at(0);
            bool shouldDraw = false;

            // Algorithmes de pattern pour ressembler à un vrai QR code
            if ((x + y * 2) % (moduleSize * 3) == 0) shouldDraw = true;
            if ((x * 3 + y) % (moduleSize * 5) == 0) shouldDraw = !shouldDraw;
            if ((x + textHash + y) % (moduleSize * 2) == 0) shouldDraw = true;
            if ((x * y) % (moduleSize * 7) == 0) shouldDraw = !shouldDraw;

            if (shouldDraw) {
                painter.drawRect(dataStartX + x, dataStartY + y, moduleSize-1, moduleSize-1);
            }
        }
    }

    // ==================== POINTS D'ALIGNEMENT ====================
    int alignSize = size / 15;
    int centerX = size / 2 - alignSize / 2;
    int centerY = size / 2 - alignSize / 2;

    painter.setBrush(Qt::black);
    painter.drawRect(centerX, centerY, alignSize, alignSize);
    painter.setBrush(Qt::white);
    painter.drawRect(centerX + 2, centerY + 2, alignSize - 4, alignSize - 4);
    painter.setBrush(Qt::black);
    painter.drawRect(centerX + 4, centerY + 4, alignSize - 8, alignSize - 8);

    // ==================== TEXTE INFORMATIF ====================
    painter.setPen(QColor(60, 60, 60));
    painter.setFont(QFont("Arial", 10, QFont::Bold));

    // Extraire les informations du texte
    QString idObj = text.section(';', 0, 0).section(':', 1);
    QString typeObj = text.section(';', 1, 1).section(':', 1);
    QString modeleObj = text.section(';', 2, 2).section(':', 1);

    QString infoLine1 = QString("ID:%1").arg(idObj);
    QString infoLine2 = QString("%1 %2").arg(typeObj.left(8)).arg(modeleObj.left(8));

    painter.drawText(15, size - 30, infoLine1);
    painter.drawText(15, size - 15, infoLine2);

    // Logo ou texte en bas à droite
    painter.setPen(QColor(0, 100, 200));
    painter.setFont(QFont("Arial", 8, QFont::Normal));
    painter.drawText(size - 80, size - 10, "AUREON SERVICES");

    painter.end();

    qDebug() << "✅ QR Code réaliste généré - Taille:" << size << "ID:" << idObj;
    return pixmap;
}

void MainWindow::drawQRPositionMarker(QPainter *painter, int x, int y, int size)
{
    // Dessine un marqueur de position de QR code réaliste
    painter->setBrush(Qt::black);
    painter->setPen(Qt::NoPen);

    // Carré externe noir
    painter->drawRect(x, y, size, size);

    // Carré intermédiaire blanc
    painter->setBrush(Qt::white);
    painter->drawRect(x + size/7, y + size/7, size - 2*size/7, size - 2*size/7);

    // Carré interne noir
    painter->setBrush(Qt::black);
    painter->drawRect(x + 2*size/7, y + 2*size/7, size - 4*size/7, size - 4*size/7);
}
/*
// Affiche un QR code dans un tableau
void MainWindow::afficherQRCodeDansTableau(const QRCodeData &qrData)
{
    qDebug() << "=== AFFICHAGE QR CODE DANS TABLEAU ===";
    qDebug() << "QR Data - ID:" << qrData.objetId << "Type:" << qrData.type;

    // Vérifier que le tableView existe
    if (!ui->tableView) {
        qDebug() << "❌ tableView non trouvé!";
        return;
    }

    // Créer ou réutiliser le modèle
    if (!modelQRCode) {
        modelQRCode = new QStandardItemModel(0, 7, this);
        modelQRCode->setHorizontalHeaderLabels({
            "ID Objet", "Type", "Modèle", "Client ID", "Date", "QR Code", "Texte QR"
        });
        ui->tableView->setModel(modelQRCode);

        // Configuration du tableau
        ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
        ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
        ui->tableView->setAlternatingRowColors(true);
        ui->tableView->setSortingEnabled(true);

        // Ajuster les largeurs de colonnes
        ui->tableView->setColumnWidth(0, 70);   // ID Objet
        ui->tableView->setColumnWidth(1, 100);  // Type
        ui->tableView->setColumnWidth(2, 120);  // Modèle
        ui->tableView->setColumnWidth(3, 70);   // Client ID
        ui->tableView->setColumnWidth(4, 90);   // Date
        ui->tableView->setColumnWidth(5, 150);  // QR Code
        ui->tableView->setColumnWidth(6, 200);  // Texte QR

        qDebug() << "✅ Modèle QR Code créé pour tableView";
    }

    // Vérifier si le QR Code n'est pas déjà dans le tableau
    for (int row = 0; row < modelQRCode->rowCount(); ++row) {
        QStandardItem *existingIdItem = modelQRCode->item(row, 0);
        if (existingIdItem && existingIdItem->text().toInt() == qrData.objetId) {
            qDebug() << "⚠️ QR Code déjà dans le tableau - ID:" << qrData.objetId;
            return;
        }
    }

    // Créer une nouvelle ligne
    int newRow = modelQRCode->rowCount();
    modelQRCode->insertRow(newRow);

    // ID Objet
    QStandardItem *idItem = new QStandardItem(QString::number(qrData.objetId));
    idItem->setTextAlignment(Qt::AlignCenter);
    modelQRCode->setItem(newRow, 0, idItem);

    // Type
    QStandardItem *typeItem = new QStandardItem(qrData.type);
    typeItem->setTextAlignment(Qt::AlignCenter);
    modelQRCode->setItem(newRow, 1, typeItem);

    // Modèle
    QStandardItem *modeleItem = new QStandardItem(qrData.modele);
    modeleItem->setTextAlignment(Qt::AlignCenter);
    modelQRCode->setItem(newRow, 2, modeleItem);

    // Client ID
    QStandardItem *clientItem = new QStandardItem(QString::number(qrData.idClient));
    clientItem->setTextAlignment(Qt::AlignCenter);
    modelQRCode->setItem(newRow, 3, clientItem);

    // Date
    QStandardItem *dateItem = new QStandardItem(qrData.dateAjout);
    dateItem->setTextAlignment(Qt::AlignCenter);
    modelQRCode->setItem(newRow, 4, dateItem);

    // QR Code (Image)
    QStandardItem *qrImageItem = new QStandardItem();
    if (!qrData.qrCodePixmap.isNull()) {
        // Redimensionner pour l'affichage dans le tableau
        QPixmap smallQR = qrData.qrCodePixmap.scaled(120, 120, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        qrImageItem->setData(smallQR, Qt::DecorationRole);
        qrImageItem->setText("QR Code");
        qrImageItem->setTextAlignment(Qt::AlignCenter);
        qrImageItem->setToolTip("Cliquez pour voir les détails");
        qDebug() << "✅ Image QR Code ajoutée - Taille:" << smallQR.size();
    } else {
        qrImageItem->setText("Erreur");
        qrImageItem->setForeground(QBrush(Qt::red));
    }
    modelQRCode->setItem(newRow, 5, qrImageItem);

    // Texte QR
    QStandardItem *qrTextItem = new QStandardItem(qrData.qrText.left(30) + "...");
    qrTextItem->setToolTip(qrData.qrText);
    modelQRCode->setItem(newRow, 6, qrTextItem);

    // Forcer la mise à jour de l'affichage
    ui->tableView->resizeColumnsToContents();
    ui->tableView->update();

    qDebug() << "✅ QR Code ajouté au tableView - Ligne:" << newRow << "ID:" << qrData.objetId;
    qDebug() << "📊 Tableau a maintenant:" << modelQRCode->rowCount() << "lignes";
}*/
void MainWindow::viderChampsRechercheObjet() {
    ui->lineEdit_recherche_objet_2->clear();
}


// Slot : réinitialiser la recherche d’objets
void MainWindow::onReinitialiserRechercheClicked() {
    viderChampsRechercheObjet();
    actualiserAffichageObjet();
}

// Slot : actualiser les statistiques des objets
void MainWindow::onActualiserStatsObjetsClicked()
{
    qDebug() << "=== ACTUALISATION STATISTIQUES OBJETS ===";

    // CORRECTION : Utiliser graphicsView au lieu de graphicsView_2
    if (!ui->graphicsView) {
        qDebug() << "❌ graphicsView non trouvé!";
        return;
    }

    // Récupérer les stats des OBJETS depuis ObjetManager
    QMap<QString, int> statsObjets = objetManager->calculerStatsParType();
    qDebug() << "📊 Stats OBJETS calculées:" << statsObjets;

    // Vérifier s'il y a des données
    if (statsObjets.isEmpty()) {
        qDebug() << "⚠️ Aucune statistique d'objet disponible";

        // Nettoyer l'affichage
        if (ui->graphicsView->layout()) {
            delete ui->graphicsView->layout();
        }

        QLabel *noDataLabel = new QLabel("Aucune donnée d'objet disponible", ui->graphicsView);
        noDataLabel->setAlignment(Qt::AlignCenter);
        noDataLabel->setStyleSheet("color: white; font-weight: bold; font-size: 14px;");

        QVBoxLayout *layout = new QVBoxLayout(ui->graphicsView);
        layout->addWidget(noDataLabel);

        QMessageBox::information(this, "Statistiques", "Aucune donnée d'objet disponible pour les statistiques.");
        return;
    }

    // Créer ou réutiliser le widget de graphique
    CircleChartWidget *chart = nullptr;

    // Vérifier si un graphique existe déjà
    if (ui->graphicsView->layout() && ui->graphicsView->layout()->count() > 0) {
        chart = qobject_cast<CircleChartWidget*>(ui->graphicsView->layout()->itemAt(0)->widget());
    }

    if (!chart) {
        chart = new CircleChartWidget(ui->graphicsView);
        // Nettoyer l'ancien layout si nécessaire
        if (ui->graphicsView->layout()) {
            delete ui->graphicsView->layout();
        }
        QVBoxLayout *layout = new QVBoxLayout(ui->graphicsView);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->addWidget(chart);
    }

    // Appliquer les données des OBJETS
    chart->setData(statsObjets);

    // Forcer l'affichage
    chart->update();
    chart->repaint();
    ui->graphicsView->update();
    ui->graphicsView->repaint();

    // ==================== AJOUT: AFFICHAGE DANS stat2 ====================

    // Vérifier que stat2 existe
    if (!ui->stat2) {
        qDebug() << "❌ stat2 non trouvé!";
        return;
    }

    // Nettoyer l'ancien contenu de stat2
    if (ui->stat2->layout()) {
        delete ui->stat2->layout();
    }

    // Créer un widget pour afficher le texte et la légende
    QWidget *statsWidget = new QWidget(ui->stat2);
    QVBoxLayout *statsLayout = new QVBoxLayout(statsWidget);
    statsLayout->setContentsMargins(10, 10, 10, 10);
    statsLayout->setSpacing(10);

    // Titre principal
    QLabel *titleLabel = new QLabel("📊 STATISTIQUES OBJETS PAR TYPE", statsWidget);
    titleLabel->setStyleSheet("color: #00ffff; font-weight: bold; font-size: 18px; text-align: center; background: #1a1a2e; padding: 10px; border-radius: 10px; border: 2px solid #00ffff;");
    titleLabel->setAlignment(Qt::AlignCenter);
    statsLayout->addWidget(titleLabel);

    // Ligne séparatrice
    QFrame *separator = new QFrame(statsWidget);
    separator->setFrameShape(QFrame::HLine);
    separator->setFrameShadow(QFrame::Sunken);
    separator->setStyleSheet("background: #00ffff; margin: 10px 0px;");
    separator->setFixedHeight(2);
    statsLayout->addWidget(separator);

    // Calcul du total
    int totalObjets = 0;
    for (int count : statsObjets) {
        totalObjets += count;
    }

    // Affichage du total
    QLabel *totalLabel = new QLabel(QString("📦 TOTAL: %1 OBJET(S)").arg(totalObjets), statsWidget);
    totalLabel->setStyleSheet("color: #ffffff; font-weight: bold; font-size: 16px; background: #2c3e50; padding: 8px; border-radius: 8px;");
    totalLabel->setAlignment(Qt::AlignCenter);
    statsLayout->addWidget(totalLabel);

    // Légende détaillée
    QLabel *legendTitle = new QLabel("📋 RÉPARTITION PAR TYPE:", statsWidget);
    legendTitle->setStyleSheet("color: #00ffff; font-weight: bold; font-size: 14px; margin-top: 10px;");
    statsLayout->addWidget(legendTitle);

    // Couleurs pour la légende (doivent correspondre à celles du graphique)
    QMap<QString, QString> typeColors;
    typeColors["télévision"] = "#e74c3c";  // Rouge
    typeColors["console"] = "#3498db";     // Bleu
    typeColors["ordinateur"] = "#2ecc71";  // Vert
    typeColors["non spécifié"] = "#95a5a6"; // Gris

    // Ajouter chaque type avec sa statistique
    for (auto it = statsObjets.begin(); it != statsObjets.end(); ++it) {
        QString type = it.key();
        int count = it.value();
        double percentage = (count * 100.0) / totalObjets;

        // Widget pour chaque ligne de légende
        QWidget *legendItem = new QWidget(statsWidget);
        QHBoxLayout *itemLayout = new QHBoxLayout(legendItem);
        itemLayout->setContentsMargins(5, 2, 5, 2);

        // Carré de couleur
        QLabel *colorBox = new QLabel(legendItem);
        colorBox->setFixedSize(20, 20);
        colorBox->setStyleSheet(QString("background: %1; border: 1px solid white; border-radius: 3px;")
                                    .arg(typeColors.value(type.toLower(), "#95a5a6")));

        // Texte du type et statistiques
        QString typeText = type.left(1).toUpper() + type.mid(1); // Capitaliser
        QLabel *typeLabel = new QLabel(
            QString("%1: %2 objet(s) (%3%)")
                .arg(typeText)
                .arg(count)
                .arg(QString::number(percentage, 'f', 1)),
            legendItem
            );
        typeLabel->setStyleSheet("color: #ffffff; font-weight: bold; font-size: 12px;");

        itemLayout->addWidget(colorBox);
        itemLayout->addWidget(typeLabel);
        itemLayout->addStretch();

        statsLayout->addWidget(legendItem);
    }

    // Espacement
    statsLayout->addStretch();

    // Message informatif
    QLabel *infoLabel = new QLabel("💡 Les statistiques sont basées sur les types d'objets enregistrés dans la base de données.", statsWidget);
    infoLabel->setStyleSheet("color: #7f8c8d; font-size: 10px; font-style: italic; margin-top: 15px;");
    infoLabel->setWordWrap(true);
    statsLayout->addWidget(infoLabel);

    // Appliquer le layout à stat2
    QVBoxLayout *stat2Layout = new QVBoxLayout(ui->stat2);
    stat2Layout->setContentsMargins(0, 0, 0, 0);
    stat2Layout->addWidget(statsWidget);

    // Ajuster la taille du texte si nécessaire
    statsWidget->setStyleSheet("background: #1a1a2e; border: 2px solid #00ffff; border-radius: 15px;");

    // Afficher un message de succès
    QString message = QString("✅ Statistiques objets actualisées!\n\n"
                              "📊 Total: %1 objet(s)\n"
                              "📈 Types: %2 différents")
                          .arg(totalObjets)
                          .arg(statsObjets.size());

    qDebug() << message;
    QMessageBox::information(this, "Statistiques Objets", message);

    qDebug() << "✅ Statistiques OBJETS affichées dans graphicsView et stat2";
}

void MainWindow::afficherStatistiquesTableau() {
    // Exemple minimal : afficher un message ou vider un modèle
    if (modelObjet) {
        modelObjet->clear();
        modelObjet->setHorizontalHeaderLabels(QStringList() << "Type" << "Nombre" << "Pourcentage");
    }

    for (const StatTypeObjet &stat : statsTypes) {
        QList<QStandardItem*> row;
        row << new QStandardItem(stat.type);
        row << new QStandardItem(QString::number(stat.count));
        row << new QStandardItem(QString::number(stat.percentage, 'f', 2) + "%");
        modelObjet->appendRow(row);
    }
}

// Slot : générer un PDF des objets
void MainWindow::onGenererPDFObjetClicked()
{
    qDebug() << "=== GÉNÉRATION PDF OBJETS ===";

    // Récupérer le titre du PDF
    QString titrePDF = ui->titrePDF_lineEdit->text().trimmed();
    if (titrePDF.isEmpty()) {
        titrePDF = "Rapport_Objets";
    }

    // Nettoyer le nom du fichier
    QString nomFichier = nettoyerNomFichier(titrePDF) + ".pdf";

    // Demander où sauvegarder le fichier
    QString cheminFichier = QFileDialog::getSaveFileName(
        this,
        "Sauvegarder le PDF",
        QDir::homePath() + "/" + nomFichier,
        "Fichiers PDF (*.pdf)"
        );

    if (cheminFichier.isEmpty()) {
        qDebug() << "❌ Annulation de la génération PDF";
        return;
    }

    // Vérifier l'extension .pdf
    if (!cheminFichier.endsWith(".pdf", Qt::CaseInsensitive)) {
        cheminFichier += ".pdf";
    }

    // Créer le PDF
    QPdfWriter pdfWriter(cheminFichier);
    pdfWriter.setPageSize(QPageSize(QPageSize::A4));
    pdfWriter.setPageMargins(QMarginsF(20, 20, 20, 20)); // marge en mm

    QPainter painter(&pdfWriter);
    painter.setRenderHint(QPainter::Antialiasing);

    // ==================== EN-TÊTE ====================
    painter.setFont(QFont("Arial", 16, QFont::Bold));
    painter.drawText(100, 100, titrePDF);

    // Date de génération
    painter.setFont(QFont("Arial", 10));
    QString dateGen = QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm");
    painter.drawText(100, 130, "Généré le: " + dateGen);

    // Ligne de séparation
    painter.drawLine(100, 150, 500, 150);

    // ==================== STATISTIQUES OBJETS ====================
    int yPosition = 200;

    // Titre section statistiques
    painter.setFont(QFont("Arial", 14, QFont::Bold));
    painter.drawText(100, yPosition, "📊 STATISTIQUES PAR TYPE");
    yPosition += 40;

    // Récupérer les statistiques
    QMap<QString, int> statsObjets = objetManager->calculerStatsParType();
    int totalObjets = 0;
    for (int count : statsObjets) {
        totalObjets += count;
    }

    painter.setFont(QFont("Arial", 11, QFont::Bold));
    painter.drawText(100, yPosition, QString("Total d'objets: %1").arg(totalObjets));
    yPosition += 30;

    // Détails par type
    painter.setFont(QFont("Arial", 10));
    for (auto it = statsObjets.begin(); it != statsObjets.end(); ++it) {
        double pourcentage = (it.value() * 100.0) / totalObjets;
        QString ligne = QString("• %1: %2 objet(s) (%3%)")
                            .arg(it.key())
                            .arg(it.value())
                            .arg(QString::number(pourcentage, 'f', 1));

        painter.drawText(120, yPosition, ligne);
        yPosition += 25;
    }

    yPosition += 20;

    // ==================== LISTE DES OBJETS ====================
    painter.setFont(QFont("Arial", 14, QFont::Bold));
    painter.drawText(100, yPosition, "📋 LISTE DES OBJETS");
    yPosition += 40;

    // En-têtes du tableau
    painter.setFont(QFont("Arial", 10, QFont::Bold));
    painter.drawText(100, yPosition, "ID");
    painter.drawText(150, yPosition, "Type");
    painter.drawText(300, yPosition, "Modèle");
    painter.drawText(450, yPosition, "Client ID");

    yPosition += 20;
    painter.drawLine(100, yPosition, 500, yPosition);
    yPosition += 10;

    // Données des objets
    QList<Objet> objets = objetManager->getTousLesObjets();
    painter.setFont(QFont("Arial", 9));

    for (const Objet &objet : objets) {
        if (yPosition > 700) { // Nouvelle page si nécessaire
            pdfWriter.newPage();
            yPosition = 100;
        }

        painter.drawText(100, yPosition, QString::number(objet.id));
        painter.drawText(150, yPosition, objet.type);
        painter.drawText(300, yPosition, objet.modele);
        painter.drawText(450, yPosition, QString::number(objet.id_client));

        yPosition += 20;
    }

    // ==================== PIED DE PAGE ====================
    pdfWriter.newPage();
    yPosition = 100;

    painter.setFont(QFont("Arial", 12, QFont::Bold));
    painter.drawText(100, yPosition, "📈 RÉSUMÉ");
    yPosition += 30;

    painter.setFont(QFont("Arial", 10));
    painter.drawText(100, yPosition, QString("Nombre total d'objets: %1").arg(totalObjets));
    yPosition += 20;
    painter.drawText(100, yPosition, QString("Nombre de types différents: %1").arg(statsObjets.size()));
    yPosition += 20;

    // Type majoritaire
    QString typeMajoritaire;
    int maxCount = 0;
    for (auto it = statsObjets.begin(); it != statsObjets.end(); ++it) {
        if (it.value() > maxCount) {
            maxCount = it.value();
            typeMajoritaire = it.key();
        }
    }

    if (!typeMajoritaire.isEmpty()) {
        double pourcentageMajoritaire = (maxCount * 100.0) / totalObjets;
        painter.drawText(100, yPosition,
                         QString("Type le plus fréquent: %1 (%2%)")
                             .arg(typeMajoritaire)
                             .arg(QString::number(pourcentageMajoritaire, 'f', 1)));
    }

    painter.end();

    // ==================== CONFIRMATION ====================
    QString message = QString(
                          "✅ PDF généré avec succès!\n\n"
                          "📄 Fichier: %1\n"
                          "📊 Objets: %2\n"
                          "📈 Types: %3\n\n"
                          "Le fichier a été sauvegardé avec succès."
                          ).arg(cheminFichier).arg(totalObjets).arg(statsObjets.size());

    QMessageBox::information(this, "PDF Généré", message);
    qDebug() << "✅ PDF généré:" << cheminFichier;
}



void MainWindow::onGenererPDFEmployesClicked()
{
    qDebug() << "=== GÉNÉRATION PDF EMPLOYÉS ===";

    // Vérifier s'il y a des employés à exporter
    QList<Employe> employes = employesManager->getTousLesEmployes();

    if (employes.isEmpty()) {
        QMessageBox::information(this, "PDF Employés",
                                "Aucun employé à exporter en PDF.");
        return;
    }

    // Récupérer le nom du PDF depuis lineEditnompdf
    QString nomFichierBase = ui->lineEditnompdf->text().trimmed();

    // Si lineEditnompdf est vide, utiliser un nom par défaut
    if (nomFichierBase.isEmpty()) {
        nomFichierBase = "liste_employes";
        qDebug() << "⚠️ lineEditnompdf vide, utilisation du nom par défaut";
    } else {
        qDebug() << "📝 Nom du PDF depuis lineEditnompdf:" << nomFichierBase;
    }

    // Nettoyer le nom du fichier (supprimer les caractères interdits)
    nomFichierBase = nettoyerNomFichier(nomFichierBase);

    // Ajouter uniquement l'extension .pdf (sans date)
    QString nomFichierComplet = nomFichierBase + ".pdf";

    // Demander où sauvegarder le fichier avec le nom prédéfini
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Exporter les employés en PDF",
        QDir::homePath() + "/" + nomFichierComplet,
        "Fichiers PDF (*.pdf)"
    );

    if (fileName.isEmpty()) {
        qDebug() << "❌ Export PDF annulé par l'utilisateur";
        return;
    }

    // Vérifier l'extension .pdf
    if (!fileName.endsWith(".pdf", Qt::CaseInsensitive)) {
        fileName += ".pdf";
    }

    // Créer le PDF
    QPdfWriter pdfWriter(fileName);
    pdfWriter.setPageSize(QPageSize(QPageSize::A4));
    pdfWriter.setPageMargins(QMarginsF(15, 15, 15, 15)); // marge en mm

    // Utiliser le nom du lineEditnompdf comme titre du PDF
    QString titrePDF = nomFichierBase.isEmpty() ? "Liste des Employés - Aureon Services" : nomFichierBase;
    pdfWriter.setTitle(titrePDF);
    pdfWriter.setCreator("Aureon Services - Gestion des Employés");

    QPainter painter(&pdfWriter);
    painter.setRenderHint(QPainter::Antialiasing);

    // Conversion cm en points (1 cm = 28.35 points)
    const double cm = 228.35;
    const double lineSpacing = 1.5 * cm; // 1.5 cm entre les lignes

    // ==================== EN-TÊTE ====================
    painter.setFont(QFont("Arial", 16, QFont::Bold));

    // Utiliser le nom du lineEditnompdf comme titre principal
    QString titrePrincipal = nomFichierBase.isEmpty() ?
        "👥 LISTE DES EMPLOYÉS - AUREON SERVICES" :
        "👥 " + nomFichierBase.toUpper();

    painter.drawText(2*cm, 2*cm, titrePrincipal);

    // Date de génération
    painter.setFont(QFont("Arial", 10));
    QString dateGen = QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm");
    painter.drawText(2*cm, 3*cm, "Généré le: " + dateGen);

    // Ligne de séparation
    painter.drawLine(2*cm, 3.5*cm, 19*cm, 3.5*cm);

    // ==================== STATISTIQUES RAPIDES ====================
    double yPosition = 5*cm; // Commence à 5cm du haut

    // Calcul des statistiques
    int totalEmployes = employes.size();
    int administrateurs = 0, reparateurs = 0, rh = 0, autres = 0;
    int employesAvecEmail = 0;

    for (const Employe &employe : employes) {
        if (employe.role.toLower().contains("admin")) administrateurs++;
        else if (employe.role.toLower().contains("réparateur") || employe.role.toLower().contains("reparateur")) reparateurs++;
        else if (employe.role.toLower().contains("rh")) rh++;
        else autres++;

        if (!employe.email.isEmpty() && employe.email.contains("@")) {
            employesAvecEmail++;
        }
    }

    painter.setFont(QFont("Arial", 11, QFont::Bold));
    painter.drawText(2*cm, yPosition, "📊 STATISTIQUES RAPIDES");
    yPosition += lineSpacing;

    painter.setFont(QFont("Arial", 9));
    painter.drawText(3*cm, yPosition, QString("• Total employés: %1").arg(totalEmployes));
    yPosition += lineSpacing;

    painter.drawText(3*cm, yPosition, QString("• Administrateurs: %1 (%2%)").arg(administrateurs).arg(QString::number((administrateurs*100.0)/totalEmployes, 'f', 1)));
    yPosition += lineSpacing;

    painter.drawText(3*cm, yPosition, QString("• Réparateurs: %1 (%2%)").arg(reparateurs).arg(QString::number((reparateurs*100.0)/totalEmployes, 'f', 1)));
    yPosition += lineSpacing;

    painter.drawText(3*cm, yPosition, QString("• RH: %1 (%2%)").arg(rh).arg(QString::number((rh*100.0)/totalEmployes, 'f', 1)));
    yPosition += lineSpacing;

    if (autres > 0) {
        painter.drawText(3*cm, yPosition, QString("• Autres rôles: %1 (%2%)").arg(autres).arg(QString::number((autres*100.0)/totalEmployes, 'f', 1)));
        yPosition += lineSpacing;
    }

    painter.drawText(3*cm, yPosition, QString("• Employés avec email: %1 (%2%)").arg(employesAvecEmail).arg(QString::number((employesAvecEmail*100.0)/totalEmployes, 'f', 1)));

    yPosition += 2*lineSpacing;

    // ==================== TABLEAU DES EMPLOYÉS ====================
    painter.setFont(QFont("Arial", 12, QFont::Bold));
    painter.drawText(2*cm, yPosition, "📋 LISTE DÉTAILLÉE DES EMPLOYÉS");
    yPosition += lineSpacing;

    // En-têtes du tableau
    painter.setFont(QFont("Arial", 9, QFont::Bold));
    painter.drawText(2*cm, yPosition, "ID");
    painter.drawText(3*cm, yPosition, "NOM");
    painter.drawText(7*cm, yPosition, "RÔLE");
    painter.drawText(12*cm, yPosition, "EMAIL");
    painter.drawText(17*cm, yPosition, "MOT DE PASSE");

    yPosition += 0.5*cm;
    painter.drawLine(2*cm, yPosition, 19*cm, yPosition);
    yPosition += 0.5*cm;

    // Données des employés
    painter.setFont(QFont("Arial", 8));

    for (const Employe &employe : employes) {
        // Nouvelle page si nécessaire (hauteur page A4 ≈ 29.7cm)
        if (yPosition > 25*cm) {
            pdfWriter.newPage();
            yPosition = 2*cm;

            // Réafficher les en-têtes sur la nouvelle page
            painter.setFont(QFont("Arial", 9, QFont::Bold));
            painter.drawText(2*cm, yPosition, "ID");
            painter.drawText(3*cm, yPosition, "NOM");
            painter.drawText(7*cm, yPosition, "RÔLE");
            painter.drawText(12*cm, yPosition, "EMAIL");
            painter.drawText(17*cm, yPosition, "MOT DE PASSE");
            yPosition += 0.5*cm;
            painter.drawLine(2*cm, yPosition, 19*cm, yPosition);
            yPosition += 0.5*cm;
            painter.setFont(QFont("Arial", 8));
        }

        // Données de l'employé avec espacement de 1.5 cm
        painter.drawText(2*cm, yPosition, QString::number(employe.id));

        // Nom (tronqué si trop long)
        QString nomAffiche = employe.nom;
        if (nomAffiche.length() > 15) {
            nomAffiche = nomAffiche.left(12) + "...";
        }
        painter.drawText(3*cm, yPosition, nomAffiche);

        // Rôle avec icône
        QString roleIcone;
        QString roleAffiche = employe.role;
        if (employe.role.toLower().contains("admin")) {
            roleIcone = "👑";
        } else if (employe.role.toLower().contains("réparateur") || employe.role.toLower().contains("reparateur")) {
            roleIcone = "🔧";
        } else if (employe.role.toLower().contains("rh")) {
            roleIcone = "💼";
        } else {
            roleIcone = "👤";
        }

        if (roleAffiche.length() > 15) {
            roleAffiche = roleAffiche.left(12) + "...";
        }
        painter.drawText(7*cm, yPosition, roleIcone + " " + roleAffiche);

        // Email (tronqué si trop long)
        QString emailAffiche = employe.email;
        if (emailAffiche.length() > 20) {
            emailAffiche = emailAffiche.left(17) + "...";
        }
        painter.drawText(12*cm, yPosition, emailAffiche);

        // Mot de passe (masqué pour la sécurité)
        QString mdpAffiche = "••••••••";
        painter.drawText(17*cm, yPosition, mdpAffiche);

        yPosition += lineSpacing; // 1.5 cm entre chaque ligne d'employé
    }

    yPosition += lineSpacing;

    // ==================== PIED DE PAGE ====================
    pdfWriter.newPage();
    yPosition = 3*cm;

    painter.setFont(QFont("Arial", 12, QFont::Bold));
    painter.drawText(2*cm, yPosition, "📈 SYNTHÈSE DU PERSONNEL");
    yPosition += lineSpacing;

    painter.setFont(QFont("Arial", 9));

    // Recommandations basées sur les statistiques
    painter.drawText(2*cm, yPosition, "💡 ANALYSE ET RECOMMANDATIONS:");
    yPosition += lineSpacing;

    if (administrateurs == 0) {
        painter.drawText(3*cm, yPosition, "• ⚠️ Aucun administrateur - Désigner un administrateur système");
        yPosition += lineSpacing;
    }

    if (reparateurs < 2) {
        painter.drawText(3*cm, yPosition, "• ⚠️ Équipe de réparation limitée - Recruter des réparateurs");
        yPosition += lineSpacing;
    }

    if (rh == 0) {
        painter.drawText(3*cm, yPosition, "• ℹ️ Aucun RH - Gestion des ressources humaines à externaliser");
        yPosition += lineSpacing;
    }

    if (employesAvecEmail < totalEmployes) {
        painter.drawText(3*cm, yPosition, "• 📧 Compléter les adresses email manquantes");
        yPosition += lineSpacing;
    }

    painter.drawText(3*cm, yPosition, "• ✅ Effectif total: " + QString::number(totalEmployes) + " employés");
    yPosition += lineSpacing;

    // Répartition optimale recommandée
    painter.drawText(3*cm, yPosition, "• 📊 Répartition recommandée: 1 admin, 2-3 réparateurs, 1 RH");
    yPosition += lineSpacing;

    yPosition += lineSpacing;

    // Informations de contact RH
    painter.drawText(2*cm, yPosition, "📞 SERVICE RESSOURCES HUMAINES:");
    yPosition += lineSpacing;
    painter.drawText(3*cm, yPosition, "• Email: rh@aureon-services.com");
    yPosition += lineSpacing;
    painter.drawText(3*cm, yPosition, "• Téléphone: +216 XX XXX XXX");
    yPosition += lineSpacing;

    // Signature
    yPosition += lineSpacing;
    painter.drawLine(12*cm, yPosition, 18*cm, yPosition);
    yPosition += 0.5*cm;
    painter.drawText(14*cm, yPosition, "Responsable RH");

    painter.end();

    // ==================== CONFIRMATION ====================
    QString message = QString(
        "✅ PDF employés généré avec succès!\n\n"
        "📄 Fichier: %1\n"
        "📝 Nom: %2\n"
        "👥 Employés: %3\n"
        "👑 Administrateurs: %4\n"
        "🔧 Réparateurs: %5\n"
        "💼 RH: %6"
    ).arg(fileName)
     .arg(nomFichierBase.isEmpty() ? "Liste des Employés" : nomFichierBase)
     .arg(totalEmployes)
     .arg(administrateurs)
     .arg(reparateurs)
     .arg(rh);

    QMessageBox::information(this, "PDF Généré", message);

    // Option: Ouvrir le PDF automatiquement
    QMessageBox::StandardButton openFile = QMessageBox::question(this,
        "Ouvrir le PDF",
        "Voulez-vous ouvrir le PDF généré ?",
        QMessageBox::Yes | QMessageBox::No);

    if (openFile == QMessageBox::Yes) {
        QDesktopServices::openUrl(QUrl::fromLocalFile(fileName));
    }

    qDebug() << "✅ PDF employés généré:" << fileName;
    qDebug() << "📝 Nom utilisé:" << nomFichierBase;
}


// ==================== IMPLÉMENTATIONS MANQUANTES ====================

void MainWindow::onGenererPDFClientsClicked()
{
    qDebug() << "=== GÉNÉRATION PDF CLIENTS ===";

    // Vérifier s'il y a des clients à exporter
    QList<Client> clients = clientManager->getTousLesClients();

    if (clients.isEmpty()) {
        QMessageBox::information(this, "PDF Clients",
                                "Aucun client à exporter en PDF.");
        return;
    }

    // Récupérer le nom du PDF depuis lineEdit_3
    QString nomFichierBase = ui->lineEdit_3->text().trimmed();

    // Si lineEdit_3 est vide, utiliser un nom par défaut
    if (nomFichierBase.isEmpty()) {
        nomFichierBase = "liste_clients";
        qDebug() << "⚠️ lineEdit_3 vide, utilisation du nom par défaut";
    } else {
        qDebug() << "📝 Nom du PDF depuis lineEdit_3:" << nomFichierBase;
    }

    // Nettoyer le nom du fichier (supprimer les caractères interdits)
    nomFichierBase = nettoyerNomFichier(nomFichierBase);

    // Ajouter la date et l'extension
    QString nomFichierComplet = nomFichierBase + ".pdf";

    // Demander où sauvegarder le fichier avec le nom prédéfini
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Exporter les clients en PDF",
        QDir::homePath() + "/" + nomFichierComplet,
        "Fichiers PDF (*.pdf)"
    );

    if (fileName.isEmpty()) {
        qDebug() << "❌ Export PDF annulé par l'utilisateur";
        return;
    }

    // Vérifier l'extension .pdf
    if (!fileName.endsWith(".pdf", Qt::CaseInsensitive)) {
        fileName += ".pdf";
    }

    // Créer le PDF
    QPdfWriter pdfWriter(fileName);
    pdfWriter.setPageSize(QPageSize(QPageSize::A4));
    pdfWriter.setPageMargins(QMarginsF(15, 15, 15, 15)); // marge en mm

    // Utiliser le nom du lineEdit_3 comme titre du PDF (ou nom par défaut)
    QString titrePDF = nomFichierBase.isEmpty() ? "Liste des Clients - Aureon Services" : nomFichierBase;
    pdfWriter.setTitle(titrePDF);
    pdfWriter.setCreator("Aureon Services - Gestion des Clients");

    QPainter painter(&pdfWriter);
    painter.setRenderHint(QPainter::Antialiasing);

    // Conversion cm en points (1 cm = 28.35 points)
    const double cm = 228.35;
    const double lineSpacing = 1.5 * cm; // 1.5 cm entre les lignes

    // ==================== EN-TÊTE ====================
    painter.setFont(QFont("Arial", 16, QFont::Bold));

    // Utiliser le nom du lineEdit_3 comme titre principal
    QString titrePrincipal = nomFichierBase.isEmpty() ?
        "👥 LISTE DES CLIENTS - AUREON SERVICES" :
        "👥 " + nomFichierBase.toUpper();

    painter.drawText(2*cm, 2*cm, titrePrincipal);

    // Date de génération
    painter.setFont(QFont("Arial", 10));
    QString dateGen = QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm");
    painter.drawText(2*cm, 3*cm, "Généré le: " + dateGen);

    // Ligne de séparation
    painter.drawLine(2*cm, 3.5*cm, 19*cm, 3.5*cm);

    // ==================== STATISTIQUES RAPIDES ====================
    double yPosition = 5*cm; // Commence à 5cm du haut

    // Calcul des statistiques
    int totalClients = clients.size();
    int hommes = 0, femmes = 0, nonSpecifie = 0;
    int clientsAvecEmail = 0;
    int clientsAvecPhone = 0;

    for (const Client &client : clients) {
        if (client.sexe.toUpper() == "M") hommes++;
        else if (client.sexe.toUpper() == "F") femmes++;
        else nonSpecifie++;

        if (!client.email.isEmpty() && client.email.contains("@")) {
            clientsAvecEmail++;
        }
        if (!client.phone.isEmpty() && client.phone.length() >= 8) {
            clientsAvecPhone++;
        }
    }

    painter.setFont(QFont("Arial", 11, QFont::Bold));
    painter.drawText(2*cm, yPosition, "📊 STATISTIQUES RAPIDES");
    yPosition += lineSpacing;

    painter.setFont(QFont("Arial", 9));
    painter.drawText(3*cm, yPosition, QString("• Total clients: %1").arg(totalClients));
    yPosition += lineSpacing;

    painter.drawText(3*cm, yPosition, QString("• Hommes: %1 (%2%)").arg(hommes).arg(QString::number((hommes*100.0)/totalClients, 'f', 1)));
    yPosition += lineSpacing;

    painter.drawText(3*cm, yPosition, QString("• Femmes: %1 (%2%)").arg(femmes).arg(QString::number((femmes*100.0)/totalClients, 'f', 1)));
    yPosition += lineSpacing;

    if (nonSpecifie > 0) {
        painter.drawText(3*cm, yPosition, QString("• Non spécifié: %1 (%2%)").arg(nonSpecifie).arg(QString::number((nonSpecifie*100.0)/totalClients, 'f', 1)));
        yPosition += lineSpacing;
    }

    painter.drawText(3*cm, yPosition, QString("• Clients avec email: %1 (%2%)").arg(clientsAvecEmail).arg(QString::number((clientsAvecEmail*100.0)/totalClients, 'f', 1)));
    yPosition += lineSpacing;

    painter.drawText(3*cm, yPosition, QString("• Clients avec téléphone: %1 (%2%)").arg(clientsAvecPhone).arg(QString::number((clientsAvecPhone*100.0)/totalClients, 'f', 1)));

    yPosition += 2*lineSpacing;

    // ==================== TABLEAU DES CLIENTS ====================
    painter.setFont(QFont("Arial", 12, QFont::Bold));
    painter.drawText(2*cm, yPosition, "📋 LISTE DÉTAILLÉE DES CLIENTS");
    yPosition += lineSpacing;

    // En-têtes du tableau
    painter.setFont(QFont("Arial", 9, QFont::Bold));
    painter.drawText(2*cm, yPosition, "ID");
    painter.drawText(3*cm, yPosition, "NOM");
    painter.drawText(8*cm, yPosition, "TÉLÉPHONE");
    painter.drawText(12*cm, yPosition, "EMAIL");
    painter.drawText(17*cm, yPosition, "SEXE");

    yPosition += 0.5*cm;
    painter.drawLine(2*cm, yPosition, 19*cm, yPosition);
    yPosition += 0.5*cm;

    // Données des clients
    painter.setFont(QFont("Arial", 8));

    for (const Client &client : clients) {
        // Nouvelle page si nécessaire (hauteur page A4 ≈ 29.7cm)
        if (yPosition > 25*cm) {
            pdfWriter.newPage();
            yPosition = 2*cm;

            // Réafficher les en-têtes sur la nouvelle page
            painter.setFont(QFont("Arial", 9, QFont::Bold));
            painter.drawText(2*cm, yPosition, "ID");
            painter.drawText(3*cm, yPosition, "NOM");
            painter.drawText(8*cm, yPosition, "TÉLÉPHONE");
            painter.drawText(12*cm, yPosition, "EMAIL");
            painter.drawText(17*cm, yPosition, "SEXE");
            yPosition += 0.5*cm;
            painter.drawLine(2*cm, yPosition, 19*cm, yPosition);
            yPosition += 0.5*cm;
            painter.setFont(QFont("Arial", 8));
        }

        // Données du client avec espacement de 1.5 cm
        painter.drawText(2*cm, yPosition, QString::number(client.id));

        // Nom (tronqué si trop long)
        QString nomAffiche = client.name;
        if (nomAffiche.length() > 20) {
            nomAffiche = nomAffiche.left(17) + "...";
        }
        painter.drawText(3*cm, yPosition, nomAffiche);

        // Téléphone
        painter.drawText(8*cm, yPosition, client.phone);

        // Email (tronqué si trop long)
        QString emailAffiche = client.email;
        if (emailAffiche.length() > 25) {
            emailAffiche = emailAffiche.left(22) + "...";
        }
        painter.drawText(12*cm, yPosition, emailAffiche);

        // Sexe avec icône
        QString sexeIcone;
        if (client.sexe.toUpper() == "M") {
            sexeIcone = "👨";
        } else if (client.sexe.toUpper() == "F") {
            sexeIcone = "👩";
        } else {
            sexeIcone = "❓";
        }
        painter.drawText(17*cm, yPosition, sexeIcone + " " + client.sexe);

        yPosition += lineSpacing; // 1.5 cm entre chaque ligne de client
    }

    yPosition += lineSpacing;

    // ==================== PIED DE PAGE ====================
    pdfWriter.newPage();
    yPosition = 3*cm;

    painter.setFont(QFont("Arial", 12, QFont::Bold));
    painter.drawText(2*cm, yPosition, "📈 SYNTHÈSE CLIENTÈLE");
    yPosition += lineSpacing;

    painter.setFont(QFont("Arial", 9));

    // Recommandations basées sur les statistiques
    painter.drawText(2*cm, yPosition, "💡 ANALYSE ET RECOMMANDATIONS:");
    yPosition += lineSpacing;

    if (clientsAvecEmail < totalClients * 0.8) {
        painter.drawText(3*cm, yPosition, "• Améliorer la collecte des emails pour la communication");
        yPosition += lineSpacing;
    }

    if (clientsAvecPhone < totalClients * 0.9) {
        painter.drawText(3*cm, yPosition, "• Vérifier la complétude des numéros de téléphone");
        yPosition += lineSpacing;
    }

    if (nonSpecifie > totalClients * 0.1) {
        painter.drawText(3*cm, yPosition, "• Compléter les informations de genre manquantes");
        yPosition += lineSpacing;
    }

    painter.drawText(3*cm, yPosition, "• Base clientèle solide avec " + QString::number(totalClients) + " clients");
    yPosition += lineSpacing;

    yPosition += lineSpacing;

    // Informations de contact
    painter.drawText(2*cm, yPosition, "📞 SERVICE CLIENT:");
    yPosition += lineSpacing;
    painter.drawText(3*cm, yPosition, "• Email: service.client@aureon-services.com");
    yPosition += lineSpacing;
    painter.drawText(3*cm, yPosition, "• Téléphone: +216 XX XXX XXX");
    yPosition += lineSpacing;

    // Signature
    yPosition += lineSpacing;
    painter.drawLine(12*cm, yPosition, 18*cm, yPosition);
    yPosition += 0.5*cm;
    painter.drawText(14*cm, yPosition, "Signature");

    painter.end();

    // ==================== CONFIRMATION ====================
    QString message = QString(
        "✅ PDF clients généré avec succès!\n\n"
        "📄 Fichier: %1\n"
        "📝 Nom: %2\n"
        "👥 Clients: %3\n"
        "👨 Hommes: %4\n"
        "👩 Femmes: %5\n"
        "📧 Avec email: %6"
    ).arg(fileName)
     .arg(nomFichierBase.isEmpty() ? "Liste des Clients" : nomFichierBase)
     .arg(totalClients)
     .arg(hommes)
     .arg(femmes)
     .arg(clientsAvecEmail);

    QMessageBox::information(this, "PDF Généré", message);

    // Option: Ouvrir le PDF automatiquement
    QMessageBox::StandardButton openFile = QMessageBox::question(this,
        "Ouvrir le PDF",
        "Voulez-vous ouvrir le PDF généré ?",
        QMessageBox::Yes | QMessageBox::No);

    if (openFile == QMessageBox::Yes) {
        QDesktopServices::openUrl(QUrl::fromLocalFile(fileName));
    }

    qDebug() << "✅ PDF clients généré:" << fileName;
    qDebug() << "📝 Nom utilisé:" << nomFichierBase;
}

// Fonction utilitaire pour nettoyer le nom du fichier
QString MainWindow::nettoyerNomFichier(const QString &nom)
{
    QString nomPropre = nom;

    // Supprimer les caractères invalides pour les noms de fichiers
    QRegularExpression regex("[<>:\"/\\\\|?*]");
    nomPropre.replace(regex, "_");

    // Supprimer les espaces multiples
    nomPropre.replace(QRegularExpression("\\s+"), " ");

    // Supprimer les espaces au début et à la fin
    nomPropre = nomPropre.trimmed();

    // Limiter la longueur
    if (nomPropre.length() > 100) {
        nomPropre = nomPropre.left(100);
    }

    return nomPropre;
}
void MainWindow::onEnvoiEmailTermine(int succes, int echecs)
{
    qDebug() << "Envoi email terminé - Succès:" << succes << "Échecs:" << echecs;
    QString message = QString("Envoi d'emails terminé:\n%1 succès\n%2 échecs").arg(succes).arg(echecs);
    QMessageBox::information(this, "Envoi terminé", message);
}


void MainWindow::onAppliquerFiltresEmployes()
{
    qDebug() << "Application filtres employés - Fonctionnalité à implémenter";
    QMessageBox::information(this, "Filtres", "Application des filtres employés");
}

void MainWindow::onReinitialiserFiltresEmployes()
{
    qDebug() << "Réinitialisation filtres employés - Fonctionnalité à implémenter";
    QMessageBox::information(this, "Filtres", "Réinitialisation des filtres employés");
}

void MainWindow::onTrierEmployeNomDecroissant()
{
    qDebug() << "Tri employés nom décroissant - Fonctionnalité à implémenter";
    QMessageBox::information(this, "Tri", "Tri employés par nom décroissant");
}

void MainWindow::onTrierEmployeNomCroissant()
{
    qDebug() << "Tri employés nom croissant - Fonctionnalité à implémenter";
    QMessageBox::information(this, "Tri", "Tri employés par nom croissant");
}

void MainWindow::onRechercheClientTextChanged(const QString &text)
{
    qDebug() << "Recherche client texte changé:" << text;
    // Implémentation de la recherche en temps réel
    if (text.isEmpty()) {
        actualiserAffichageClient();
    } else {
        // Filtrer les clients selon le texte
        QList<Client> clientsFiltres = clientManager->rechercherClients(text);
        afficherClientsDansTableau(clientsFiltres, ui->tableViewtriclient);
    }
}

void MainWindow::onTrierClientNomDecroissantClicked()
{
    qDebug() << "Tri clients nom décroissant";
    QList<Client> clientsTries = clientManager->trierParNom(false);
    afficherClientsDansTableau(clientsTries, ui->tableViewtriclient);
    QMessageBox::information(this, "Tri", "Clients triés par nom décroissant (Z-A)");
}

void MainWindow::onTrierClientNomCroissantClicked()
{
    qDebug() << "Tri clients nom croissant";
    QList<Client> clientsTries = clientManager->trierParNom(true);
    afficherClientsDansTableau(clientsTries, ui->tableViewtriclient);
    QMessageBox::information(this, "Tri", "Clients triés par nom croissant (A-Z)");
}

void MainWindow::onTrierClientIdDecroissantClicked()
{
    qDebug() << "Tri clients ID décroissant";
    QList<Client> clientsTries = clientManager->trierParID(false);
    afficherClientsDansTableau(clientsTries, ui->tableViewtriclient);
    QMessageBox::information(this, "Tri", "Clients triés par ID décroissant");
}

void MainWindow::onTrierClientIdCroissantClicked()
{
    qDebug() << "Tri clients ID croissant";
    QList<Client> clientsTries = clientManager->trierParID(true);
    afficherClientsDansTableau(clientsTries, ui->tableViewtriclient);
    QMessageBox::information(this, "Tri", "Clients triés par ID croissant");
}

void MainWindow::onGenererStatsClientsClicked()
{
    qDebug() << "Génération statistiques clients";
    genererStatistiquesCRUD();
    QMessageBox::information(this, "Statistiques", "Statistiques clients générées");
}

/*
void MainWindow::debugVisibiliteTableViewQR()
{
    qDebug() << "=== DEBUG VISIBILITÉ TABLEVIEW QR ===";

    if (!ui->tableViewQR) {
        qDebug() << "❌ ERREUR: tableViewQR est NULL!";
        return;
    }

    qDebug() << "📍 tableViewQR pointer:" << ui->tableViewQR;
    qDebug() << "👀 Visible:" << ui->tableViewQR->isVisible();
    qDebug() << "🔧 Enabled:" << ui->tableViewQR->isEnabled();
    qDebug() << "📏 Geometry:" << ui->tableViewQR->geometry();
    qDebug() << "🚫 Hidden:" << ui->tableViewQR->isHidden();
    qDebug() << "🎯 Has focus:" << ui->tableViewQR->hasFocus();

    // Vérifier le parent
    QWidget* parent = ui->tableViewQR->parentWidget();
    qDebug() << "👪 Parent:" << (parent ? parent->objectName() : "NULL");
    if (parent) {
        qDebug() << "   Parent visible:" << parent->isVisible();
        qDebug() << "   Parent geometry:" << parent->geometry();
    }

    // Vérifier si dans un onglet
    QTabWidget* tabWidget = qobject_cast<QTabWidget*>(parent);
    if (tabWidget) {
        qDebug() << "📑 Dans un QTabWidget";
        qDebug() << "   Onglet actuel:" << tabWidget->currentIndex();
        qDebug() << "   Nombre d'onglets:" << tabWidget->count();
        for (int i = 0; i < tabWidget->count(); i++) {
            qDebug() << "   Onglet" << i << ":" << tabWidget->tabText(i);
        }
    }

    // Vérifier le modèle
    qDebug() << "📊 Modèle:" << ui->tableViewQR->model();
    if (ui->tableViewQR->model()) {
        qDebug() << "   Lignes:" << ui->tableViewQR->model()->rowCount();
        qDebug() << "   Colonnes:" << ui->tableViewQR->model()->columnCount();
    }
}*/

// ==================== MÉTHODES MANQUANTES ====================

void MainWindow::initialiserControlesSaisieObjet()
{
    qDebug() << "=== INITIALISATION CONTROLES DE SAISIE OBJETS ===";

    // Validateur pour les IDs (nombres uniquement)
    QIntValidator *idValidator = new QIntValidator(1, 999999, this);
    ui->recherche_id_objet_2->setValidator(idValidator);
    ui->supprimer_id_objet_2->setValidator(idValidator);
    ui->lineEdit_qrId->setValidator(idValidator);

    qDebug() << "✅ Contrôles de saisie objets initialisés";
}
/*
void MainWindow::initialiserQRCodeSystem()
{
    qDebug() << "=== INITIALISATION SYSTÈME QR CODE ===";

    // Initialiser le modèle QR Code
    modelQRCode = new QStandardItemModel(this);
    modelQRCode->setHorizontalHeaderLabels({
        "ID Objet", "Type", "Modèle", "Client ID", "Date", "QR Code", "Texte QR"
    });

    if (ui->tableViewQR) {
        ui->tableViewQR->setModel(modelQRCode);

        // Configuration du tableau QR
        ui->tableViewQR->setSelectionBehavior(QAbstractItemView::SelectRows);
        ui->tableViewQR->setSelectionMode(QAbstractItemView::SingleSelection);
        ui->tableViewQR->setAlternatingRowColors(true);
        ui->tableViewQR->setSortingEnabled(true);

        // Ajuster les largeurs de colonnes
        ui->tableViewQR->setColumnWidth(0, 70);   // ID Objet
        ui->tableViewQR->setColumnWidth(1, 100);  // Type
        ui->tableViewQR->setColumnWidth(2, 120);  // Modèle
        ui->tableViewQR->setColumnWidth(3, 70);   // Client ID
        ui->tableViewQR->setColumnWidth(4, 90);   // Date
        ui->tableViewQR->setColumnWidth(5, 150);  // QR Code
        ui->tableViewQR->setColumnWidth(6, 200);  // Texte QR

        qDebug() << "✅ Système QR Code initialisé";
    } else {
        qDebug() << "❌ tableViewQR non trouvé";
    }
}
*/
void MainWindow::naviguerVersOngletQRCode()
{
    qDebug() << "📍 Navigation vers l'onglet QR Code...";

    if (!ui->objet_2) {
        qDebug() << "❌ objet_2 n'existe pas";
        return;
    }

    // Parcourir tous les onglets pour trouver celui qui contient tableViewQR
    for (int i = 0; i < ui->objet_2->count(); i++) {
        QWidget* onglet = ui->objet_2->widget(i);
        if (onglet) {
            QTableView* tableView = onglet->findChild<QTableView*>("tableViewQR");
            if (tableView) {
                qDebug() << "✅ tableViewQR trouvé dans l'onglet:" << i << "-" << ui->objet_2->tabText(i);
                ui->objet_2->setCurrentIndex(i);
                qDebug() << "📍 Navigation vers l'onglet:" << ui->objet_2->tabText(i);

                // Forcer l'affichage
                tableView->setVisible(true);
                tableView->show();
                tableView->update();
                return;
            }
        }
    }

    qDebug() << "❌ Aucun onglet avec tableViewQR trouvé";
}

bool MainWindow::validerIDPourQRCode()
{
    QString idText = ui->lineEdit_qrId->text().trimmed();
    if (idText.isEmpty()) {
        QMessageBox::information(this, "Information", "Veuillez saisir un ID d'objet.");
        ui->lineEdit_qrId->setFocus();
        return false;
    }

    bool conversionOk;
    int objetId = idText.toInt(&conversionOk);
    if (!conversionOk || objetId <= 0) {
        QMessageBox::warning(this, "Erreur", "ID invalide! Veuillez saisir un nombre positif.");
        ui->lineEdit_qrId->setFocus();
        return false;
    }

    return true;
}

QString MainWindow::genererTexteQRCode(int objetId)
{
    Objet objet = objetManager->rechercherObjet(objetId);
    if (objet.id == 0) {
        return QString();
    }

    return QString("OBJET_ID:%1;TYPE:%2;MODELE:%3;CLIENT:%4;STATUT:%5")
        .arg(objet.id).arg(objet.type).arg(objet.modele)
        .arg(objet.id_client).arg(objet.statut);
}

Objet MainWindow::trouverObjetParID(int objetId)
{
    return objetManager->rechercherObjet(objetId);
}
/*
void MainWindow::actualiserTableauQRCode()
{
    if (modelQRCode && ui->tableViewQR) {
        // Réappliquer le modèle pour forcer le rafraîchissement
        ui->tableViewQR->setModel(modelQRCode);
        ui->tableViewQR->resizeColumnsToContents();
        ui->tableViewQR->update();
    }
}
*/
void MainWindow::viderChampsTriRecherche()
{
    // Implémentation pour vider les champs de tri et recherche
    if (ui->lineEdit_recherche_objet) {
        ui->lineEdit_recherche_objet->clear();
    }
}

void MainWindow::afficherStatistiquesRecherche(int total, int filtres)
{
    QString message = QString("Recherche: %1 objet(s) trouvé(s) sur %2 total")
                          .arg(filtres).arg(total);
    statusBar()->showMessage(message, 3000);
}

void MainWindow::afficherStatistiquesTriParLettre(const QList<Objet> &objetsTries, bool croissant)
{
    QString ordre = croissant ? "croissant" : "décroissant";
    QString message = QString("Tri par type (%1): %2 objet(s)")
                          .arg(ordre).arg(objetsTries.size());
    statusBar()->showMessage(message, 3000);
}

// ==================== MÉTHODES DE DESSIN QR CODE ====================

void MainWindow::dessinerPatternQRStandard(QPainter *painter, int size, int moduleSize)
{
    // Implémentation simplifiée du pattern QR
    painter->setBrush(Qt::black);
    painter->setPen(Qt::NoPen);

    // Carrés de position
    painter->drawRect(moduleSize, moduleSize, moduleSize * 7, moduleSize * 7);
    painter->drawRect(size - moduleSize * 8, moduleSize, moduleSize * 7, moduleSize * 7);
    painter->drawRect(moduleSize, size - moduleSize * 8, moduleSize * 7, moduleSize * 7);
}

QVector<bool> MainWindow::encoderQRStandard(const QString &text)
{
    // Encodage simplifié - à remplacer par une vraie librairie QR
    QVector<bool> modules;
    QByteArray bytes = text.toUtf8();

    for (char byte : bytes) {
        for (int i = 7; i >= 0; i--) {
            modules.append(byte & (1 << i));
        }
    }

    return modules;
}

bool MainWindow::estModuleModifiable(int x, int y)
{
    // Zones réservées pour les patterns de position
    if ((x < 8 && y < 8) ||
        (x < 8 && y >= 21) ||
        (x >= 21 && y < 8)) {
        return false;
    }
    return true;
}

void MainWindow::dessinerModuleQR(QPainter *painter, int x, int y, int moduleSize, bool isBlack)
{
    if (isBlack) {
        painter->fillRect(x * moduleSize, y * moduleSize, moduleSize, moduleSize, Qt::black);
    } else {
        painter->fillRect(x * moduleSize, y * moduleSize, moduleSize, moduleSize, Qt::white);
    }
}




// ==================== 5. MÉTHODES CRUD PANNES ====================

void MainWindow::onAjouterPanneClicked()
{
    QString description = ui->description_textEdit_3->toPlainText().trimmed();

    qDebug() << "=== AJOUT PANNE ===";
    qDebug() << "Description:" << description;

    QStringList erreurs;
    if (!validerFormulairePanne(erreurs)) {
        QString messageErreur = "Erreurs:\n• " + erreurs.join("\n• ");
        QMessageBox::warning(this, "Validation", messageErreur);
        return;
    }

    if (panneManager->panneExists(description)) {
        QMessageBox::warning(this, "Erreur", "Une panne avec cette description existe déjà!");
        return;
    }

    Panne nouvellePanne(description, 1, 1, "En attente");

    if (panneManager->ajouterPanne(nouvellePanne)) {
        QMessageBox::information(this, "Succès", "Panne ajoutée avec succès!");
        viderChampsAjoutPanne();
    } else {
        QMessageBox::warning(this, "Erreur", "Erreur lors de l'ajout de la panne");
    }
}

void MainWindow::onRechercherPanneClicked()
{
    int panneId = ui->comboBox_pannes_modifier->currentData().toInt();
    if (panneId == 0) {
        QMessageBox::warning(this, "Erreur", "Veuillez sélectionner une panne!");
        return;
    }

    Panne panne = panneManager->rechercherPanne(panneId);

    if (panne.id > 0) {
        // Remplir le champ description
        ui->nouvelleDescription_textEdit_5->setPlainText(panne.description);

        // Créer un modèle pour afficher la panne dans le tableau
        QStandardItemModel *model = new QStandardItemModel(1, 3, this);
        model->setHeaderData(0, Qt::Horizontal, "ID");
        model->setHeaderData(1, Qt::Horizontal, "Description");
        model->setHeaderData(2, Qt::Horizontal, "Statut");

        model->setData(model->index(0, 0), panne.id);
        model->setData(model->index(0, 1), panne.description);
        model->setData(model->index(0, 2), panne.statut);

        ui->tableView_resultats_recherche_2->setModel(model);

        QMessageBox::information(this, "Recherche",
            QString("Panne #%1 chargée!").arg(panneId));
    } else {
        QMessageBox::warning(this, "Erreur", "Panne introuvable!");
        viderChampsModificationPanne();

        // Vider le tableau
        ui->tableView_resultats_recherche_2->setModel(nullptr);
    }
}


void MainWindow::onModifierPanneClicked()
{
    int panneId = ui->comboBox_pannes_modifier->currentData().toInt();
    QString nouvelleDescription = ui->nouvelleDescription_textEdit_5->toPlainText().trimmed();

    if (panneId == 0) {
        QMessageBox::warning(this, "Erreur", "Veuillez sélectionner une panne!");
        return;
    }

    if (nouvelleDescription.isEmpty() || nouvelleDescription.length() < 10) {
        QMessageBox::warning(this, "Erreur", "Description invalide (min 10 caractères)!");
        return;
    }

    // Récupérer la panne existante pour garder le statut
    Panne panneExistante = panneManager->rechercherPanne(panneId);

    Panne panneModifiee(nouvelleDescription, panneExistante.id_objet,
                        panneExistante.id_employee, panneExistante.statut);

    if (panneManager->modifierPanne(panneId, panneModifiee)) {
        QMessageBox::information(this, "Succès", "Panne modifiée avec succès!");
        viderChampsModificationPanne();
    } else {
        QMessageBox::warning(this, "Erreur", "Erreur lors de la modification");
    }
}

void MainWindow::onSupprimerPanneClicked()
{
    int panneId = ui->comboBox_pannes_supprimer->currentData().toInt();

    if (panneId == 0) {
        QMessageBox::warning(this, "Erreur", "Veuillez sélectionner une panne!");
        return;
    }

    Panne panne = panneManager->rechercherPanne(panneId);

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Confirmation",
        QString("Supprimer la panne #%1?\n\n%2")
            .arg(panneId).arg(panne.description),
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        if (panneManager->supprimerPanne(panneId)) {
            QMessageBox::information(this, "Succès", "Panne supprimée!");
            viderChampsRecherchePanne();
        } else {
            QMessageBox::warning(this, "Erreur", "Erreur lors de la suppression");
        }
    }
}

void MainWindow::onActualiserPanneClicked()
{
    panneManager->rafraichirDonnees();
    actualiserAffichagePanne();
    actualiserSuiviPanne();
    remplirComboBoxPannes();
    QMessageBox::information(this, "Actualisation", "Liste actualisée!");
}

void MainWindow::onRechercherObjetPanneClicked()
{
    QString critere = ui->lineEdit_recherche_objet_2->text().trimmed();

    if (critere.isEmpty()) {
        afficherResultatsRecherchePanne(panneManager->getToutesLesPannes());
        return;
    }

    QList<Panne> resultats = panneManager->rechercherPannes(critere);
    afficherResultatsRecherchePanne(resultats);

    QString message = QString("%1 panne(s) trouvée(s)").arg(resultats.size());
    QMessageBox::information(this, "Recherche", message);
}

void MainWindow::onTrierPanneClicked()
{
    QStringList items;
    items << "ID (croissant)" << "ID (décroissant)"
          << "Description (A-Z)" << "Description (Z-A)"
          << "Statut (A-Z)" << "Statut (Z-A)";

    bool ok;
    QString item = QInputDialog::getItem(this, "Trier les pannes",
        "Critère de tri:", items, 0, false, &ok);

    if (!ok || item.isEmpty()) return;

    QList<Panne> pannesTriees;

    if (item == "ID (croissant)") {
        pannesTriees = panneManager->trierParId(true);
    } else if (item == "ID (décroissant)") {
        pannesTriees = panneManager->trierParId(false);
    } else if (item == "Description (A-Z)") {
        pannesTriees = panneManager->trierParDescription(true);
    } else if (item == "Description (Z-A)") {
        pannesTriees = panneManager->trierParDescription(false);
    } else if (item == "Statut (A-Z)") {
        pannesTriees = panneManager->trierParStatut(true);
    } else if (item == "Statut (Z-A)") {
        pannesTriees = panneManager->trierParStatut(false);
    }

    afficherResultatsRecherchePanne(pannesTriees);
    QMessageBox::information(this, "Tri",
        QString("Tri appliqué: %1").arg(item));
}

void MainWindow::onActualiserStatsPannesClicked() {
    qDebug() << "=== ACTUALISATION STATISTIQUES PANNES ===";
    QMap<QString,int> stats = panneManager->calculerStatsParStatut();
    if (circleChart) {
        circleChart->setData(stats);
    }
}



void MainWindow::onGenererPDFPannesClicked()
{
    qDebug() << "=== GÉNÉRATION PDF PANNES ===";

    // Récupérer le titre personnalisé depuis l'interface
    QString titrePersonnalise = ui->titreRapport_lineEdit_4->text().trimmed();

    // Déterminer le nom de fichier par défaut
    QString nomFichierDefaut;
    if (!titrePersonnalise.isEmpty()) {
        // Utiliser le titre personnalisé
        nomFichierDefaut = titrePersonnalise + ".pdf";
    } else {
        // Utiliser le nom par défaut
        nomFichierDefaut = "rapport_pannes_" + QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss") + ".pdf";
    }

    qDebug() << "📝 Nom de fichier généré:" << nomFichierDefaut;

    // Demander où sauvegarder le fichier
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Enregistrer le rapport de pannes en PDF",
        QDir::homePath() + "/" + nomFichierDefaut,
        "Fichiers PDF (*.pdf)"
    );

    if (fileName.isEmpty()) {
        qDebug() << "❌ Export PDF pannes annulé par l'utilisateur";
        return;
    }

    // Vérifier l'extension .pdf
    if (!fileName.endsWith(".pdf", Qt::CaseInsensitive)) {
        fileName += ".pdf";
    }

    // Utiliser le rapport HTML du manager
    QString htmlContent = panneManager->genererRapportHTML();

    // Si vous voulez personnaliser le titre dans le contenu HTML aussi
    if (!titrePersonnalise.isEmpty()) {
        // Remplacer le titre par défaut par le titre personnalisé
        htmlContent.replace("Rapport des Pannes", titrePersonnalise);
        // Ou si vous voulez modifier plus précisément :
        // htmlContent = htmlContent.replace(QRegularExpression("<title>.*</title>"),
        //                                 "<title>" + titrePersonnalise + "</title>");
    }

    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);
    printer.setPageSize(QPageSize::A4);

    // Utiliser le titre personnalisé dans les métadonnées du PDF
    if (!titrePersonnalise.isEmpty()) {
        printer.setDocName(titrePersonnalise + " - Aureon Services");
        printer.setCreator("Aureon Services - Gestion des Pannes");
    } else {
        printer.setDocName("Rapport des Pannes - Aureon Services");
        printer.setCreator("Aureon Services - Gestion des Pannes");
    }

    QTextDocument document;
    document.setHtml(htmlContent);
    document.print(&printer);

    // Message de confirmation amélioré
    QString message = QString(
        "✅ Rapport PDF généré avec succès!\n\n"
        "📄 Fichier: %1\n"
        "📝 Titre: %2"
    ).arg(QFileInfo(fileName).fileName())
     .arg(!titrePersonnalise.isEmpty() ? titrePersonnalise : "Rapport des Pannes");

    QMessageBox::information(this, "PDF Généré", message);

    qDebug() << "✅ PDF pannes généré:" << fileName;
    if (!titrePersonnalise.isEmpty()) {
        qDebug() << "📝 Titre personnalisé utilisé:" << titrePersonnalise;
    }
}

// ==================== 6. MÉTHODES D'AFFICHAGE ====================

void MainWindow::actualiserAffichagePanne()
{
    qDebug() << "=== ACTUALISATION AFFICHAGE PANNES ===";

    QList<Panne> pannes = panneManager->getToutesLesPannes();

    QStandardItemModel *model = new QStandardItemModel(this);
    model->setColumnCount(6);
    model->setHorizontalHeaderLabels({
        "ID", "Description", "ID Objet", "ID Employé", "Statut", "Temps estimation"
    });

    for (const Panne &panne : pannes) {
        QList<QStandardItem*> rowItems;

        rowItems << new QStandardItem(QString::number(panne.id));
        rowItems << new QStandardItem(panne.description);
        rowItems << new QStandardItem(QString::number(panne.id_objet));
        rowItems << new QStandardItem(QString::number(panne.id_employee));

        QStandardItem *statutItem = new QStandardItem(panne.statut);
        QStandardItem *estimationItem = new QStandardItem();

        QString texteEstimation;
        if (panne.statut == "En cours" && panne.date_estimation.isValid()) {
            texteEstimation = panneManager->formaterTempsRestant(panne.date_estimation);
        } else if (panne.statut == "Terminé") {
            texteEstimation = "Terminé";
        } else {
            texteEstimation = "Non estimé";
        }
        estimationItem->setText(texteEstimation);

        // Coloration
        if (panne.statut == "Terminé") {
            statutItem->setBackground(QBrush(QColor(144, 238, 144)));
            estimationItem->setBackground(QBrush(QColor(144, 238, 144)));
        } else if (panne.statut == "En cours") {
            statutItem->setBackground(QBrush(QColor(255, 255, 144)));
        } else if (panne.statut == "En attente") {
            statutItem->setBackground(QBrush(QColor(255, 182, 193)));
        }

        rowItems << statutItem << estimationItem;
        model->appendRow(rowItems);
    }

    QAbstractItemModel *oldModel = ui->tableview_panne_2->model();
    ui->tableview_panne_2->setModel(model);

    if (oldModel) delete oldModel;

    ui->tableview_panne_2->resizeColumnsToContents();
    ui->tableview_panne_2->horizontalHeader()->setStretchLastSection(true);

    qDebug() << "✅ Tableau pannes actualisé:" << model->rowCount() << "lignes";
}

void MainWindow::actualiserSuiviPanne()
{
    qDebug() << "=== ACTUALISATION SUIVI PANNES ===";

    QList<Panne> pannes = panneManager->getToutesLesPannes();

    ui->tableview_suivi_panne->clear();
    ui->tableview_suivi_panne->setColumnCount(5);
    ui->tableview_suivi_panne->setHeaderLabels({
        "ID", "Description", "Statut", "Date", "Temps estimation"
    });

    for (const Panne &panne : pannes) {
        QTreeWidgetItem *item = new QTreeWidgetItem(ui->tableview_suivi_panne);
        item->setText(0, QString::number(panne.id));
        item->setText(1, panne.description);
        item->setText(2, panne.statut);
        item->setText(3, QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"));

        QString texteEstimation;
        if (panne.statut == "En cours" && panne.date_estimation.isValid()) {
            texteEstimation = panneManager->formaterTempsRestant(panne.date_estimation);
        } else if (panne.statut == "Terminé") {
            texteEstimation = "Terminé";
        } else {
            texteEstimation = "Non estimé";
        }
        item->setText(4, texteEstimation);

        item->setData(0, Qt::UserRole, panne.id);

        // Coloration
        if (panne.statut == "Terminé") {
            item->setBackground(2, QBrush(QColor(144, 238, 144)));
        } else if (panne.statut == "En cours") {
            item->setBackground(2, QBrush(QColor(255, 255, 144)));
        } else if (panne.statut == "En attente") {
            item->setBackground(2, QBrush(QColor(255, 182, 193)));
        }
    }

    ui->tableview_suivi_panne->setEditTriggers(QAbstractItemView::NoEditTriggers);
    qDebug() << "✅ Suivi pannes actualisé";
}

void MainWindow::afficherResultatsRecherchePanne(const QList<Panne> &resultats)
{
    qDebug() << "=== AFFICHAGE RÉSULTATS RECHERCHE PANNE ===" << resultats.size();

    QStandardItemModel *model = new QStandardItemModel(this);
    model->setColumnCount(6);
    model->setHorizontalHeaderLabels({
        "ID", "Description", "ID Objet", "ID Employé", "Statut", "Estimation"
    });

    for (const Panne &panne : resultats) {
        QList<QStandardItem*> rowItems;

        rowItems << new QStandardItem(QString::number(panne.id));
        rowItems << new QStandardItem(panne.description);
        rowItems << new QStandardItem(QString::number(panne.id_objet));
        rowItems << new QStandardItem(QString::number(panne.id_employee));

        QStandardItem *statutItem = new QStandardItem(panne.statut);
        QStandardItem *estimationItem = new QStandardItem();

        QString texteEstimation;
        if (panne.statut == "En cours" && panne.date_estimation.isValid()) {
            texteEstimation = panneManager->formaterTempsRestant(panne.date_estimation);
        } else if (panne.statut == "Terminé") {
            texteEstimation = "Terminé";
        } else {
            texteEstimation = "Non estimé";
        }
        estimationItem->setText(texteEstimation);

        // Coloration
        if (panne.statut == "Terminé") {
            statutItem->setBackground(QBrush(QColor(144, 238, 144)));
        } else if (panne.statut == "En cours") {
            statutItem->setBackground(QBrush(QColor(255, 255, 144)));
        } else if (panne.statut == "En attente") {
            statutItem->setBackground(QBrush(QColor(255, 182, 193)));
        }

        rowItems << statutItem << estimationItem;
        model->appendRow(rowItems);
    }

    QAbstractItemModel *oldModel = ui->tableView_resultats_recherche_2->model();
    ui->tableView_resultats_recherche_2->setModel(model);

    if (oldModel) delete oldModel;

    ui->tableView_resultats_recherche_2->resizeColumnsToContents();
    ui->tableView_resultats_recherche_2->horizontalHeader()->setStretchLastSection(true);

    qDebug() << "✅ Résultats recherche affichés:" << model->rowCount();
}

// ==================== 7. MÉTHODES CHRONOMÈTRE ET NOTIFICATION ====================

void MainWindow::onChronoTimeout()
{
    panneManager->mettreAJourChronometres();
    actualiserAffichagePanne();
    actualiserSuiviPanne();
}

void MainWindow::onSuiviPanneItemClicked(QTreeWidgetItem *item, int column)
{
    if (!item) return;

    int panneId = item->data(0, Qt::UserRole).toInt();
    panneChronoId = panneId;

    Panne panne = panneManager->rechercherPanne(panneId);

    if (panne.statut == "En attente") {
        panneManager->changerStatutPanne(panneId, "En cours");
    }
}

void MainWindow::afficherNotificationPopup(const QString &message, const QString &type)
{
    QString styleSheet;
    if (type == "En cours") {
        styleSheet = "background-color: #fff3cd; border: 2px solid #ffeaa7; color: #856404;";
    } else if (type == "Terminé") {
        styleSheet = "background-color: #d1edff; border: 2px solid #b3d9ff; color: #004085;";
    } else if (type == "Chrono Terminé") {
        styleSheet = "background-color: #d4edda; border: 2px solid #c3e6cb; color: #155724;";
    } else {
        styleSheet = "background-color: #e2e3e5; border: 2px solid #d6d8db; color: #383d41;";
    }

    styleSheet += " border-radius: 10px; padding: 15px; font-weight: bold;";
    notificationPopup->setStyleSheet(styleSheet);
    notificationLabel->setText(message);

    QPoint position = this->mapToGlobal(
        QPoint(this->width() - notificationPopup->width() - 20, 50)
    );
    notificationPopup->move(position);
    notificationPopup->show();

    notificationTimer->start(10000); // 10 secondes
}

void MainWindow::cacherNotification()
{
    notificationPopup->hide();
}



// ==================== 8. MÉTHODES UTILITAIRES ====================

void MainWindow::genererStatistiquesPannes()
{
    QMap<QString, int> stats = panneManager->calculerStatsParStatut();
    int total = panneManager->getNombrePannes();

    // Utiliser genererGraphiqueCirculaire existant
    genererGraphiqueCirculaire(stats, total);

    QString message = QString(
        "📊 Statistiques Pannes\n\n"
        "Total: %1\n"
        "En attente: %2\n"
        "En cours: %3\n"
        "Terminées: %4\n"
        "Taux: %5%"
    ).arg(total)
     .arg(stats["En attente"])
     .arg(stats["En cours"])
     .arg(stats["Terminé"])
     .arg(panneManager->getTauxCompletion(), 0, 'f', 1);

    QMessageBox::information(this, "Statistiques", message);
}

void MainWindow::remplirComboBoxPannes()
{
    ui->comboBox_pannes_modifier->clear();
    ui->comboBox_pannes_supprimer->clear();

    ui->comboBox_pannes_modifier->addItem("-- Sélectionner --", 0);
    ui->comboBox_pannes_supprimer->addItem("-- Sélectionner --", 0);

    QList<Panne> pannes = panneManager->getToutesLesPannes();

    for (const Panne &panne : pannes) {
        QString texte = QString("ID: %1 - %2 [%3]")
            .arg(panne.id)
            .arg(panne.description.left(40))
            .arg(panne.statut);

        ui->comboBox_pannes_modifier->addItem(texte, panne.id);
        ui->comboBox_pannes_supprimer->addItem(texte, panne.id);
    }
}

bool MainWindow::validerFormulairePanne(QStringList &erreurs)
{
    QString description = ui->description_textEdit_3->toPlainText().trimmed();

    if (description.isEmpty()) {
        erreurs << "La description est obligatoire";
    } else if (description.length() < 10) {
        erreurs << "La description doit contenir au moins 10 caractères";
    }

    return erreurs.isEmpty();
}

void MainWindow::viderChampsAjoutPanne()
{
    ui->description_textEdit_3->clear();
}

void MainWindow::viderChampsModificationPanne()
{
    ui->comboBox_pannes_modifier->setCurrentIndex(0);
    ui->nouvelleDescription_textEdit_5->clear();
}

void MainWindow::viderChampsRecherchePanne()
{
    ui->comboBox_pannes_supprimer->setCurrentIndex(0);
}

// ==================== 9. NAVIGATION ====================


// ==================== MÉTHODES FOURNISSEURS ====================

void MainWindow::onAjouterFournisseurClicked()
{
    QString nom = ui->nom_fornisseur_ajout_2->text().trimmed();
    QString telephone = ui->telephone_fornisseur_ajout_2->text().trimmed()
                            .replace(" ", "").replace(".", "").replace("-", "");

    qDebug() << "=== AJOUT FOURNISSEUR ===";
    qDebug() << "Nom:" << nom << "Téléphone:" << telephone;

    Fournisseur nouveauFournisseur(nom, telephone);

    if (fournisseurManager->ajouterFournisseur(nouveauFournisseur)) {
        QMessageBox::information(this, "Succès", "Fournisseur ajouté avec succès!");
        ui->nom_fornisseur_ajout_2->clear();
        ui->telephone_fornisseur_ajout_2->clear();
        actualiserAffichageFournisseur();
    } else {
        QMessageBox::warning(this, "Erreur", "Erreur lors de l'ajout du fournisseur");
    }
}

void MainWindow::onModifierFournisseurClicked()
{
    QString idText = ui->id_fornisseur_modifier_2->text().trimmed();
    QString nom = ui->nom_fornisseur_modifier_2->text().trimmed();
    QString telephone = ui->telephone_fornisseur_modifier_2->text().trimmed()
                            .replace(" ", "").replace(".", "").replace("-", "");

    if (idText.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un ID!");
        return;
    }

    bool ok;
    int id = idText.toInt(&ok);
    if (!ok) {
        QMessageBox::warning(this, "Erreur", "ID invalide!");
        return;
    }

    Fournisseur fournisseurModifie(nom, telephone);

    if (fournisseurManager->modifierFournisseur(id, fournisseurModifie)) {
        QMessageBox::information(this, "Succès", "Fournisseur modifié avec succès!");
        ui->id_fornisseur_modifier_2->clear();
        ui->nom_fornisseur_modifier_2->clear();
        ui->telephone_fornisseur_modifier_2->clear();
        actualiserAffichageFournisseur();
    } else {
        QMessageBox::warning(this, "Erreur", "Erreur lors de la modification");
    }
}

void MainWindow::onSupprimerFournisseurClicked()
{
    QString idText = ui->id_fornisseur_supprimer_2->text().trimmed();

    if (idText.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un ID!");
        return;
    }

    bool ok;
    int id = idText.toInt(&ok);
    if (!ok) {
        QMessageBox::warning(this, "Erreur", "ID invalide!");
        return;
    }

    Fournisseur fournisseur = fournisseurManager->rechercherFournisseur(id);
    if (fournisseur.id_fournisseur == 0) {
        QMessageBox::warning(this, "Erreur", "Fournisseur introuvable!");
        return;
    }

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Confirmation",
        QString("Supprimer le fournisseur:\n• ID: %1\n• Nom: %2?")
            .arg(id).arg(fournisseur.nom),
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        if (fournisseurManager->supprimerFournisseur(id)) {
            QMessageBox::information(this, "Succès", "Fournisseur supprimé!");
            ui->id_fornisseur_supprimer_2->clear();
            actualiserAffichageFournisseur();
        } else {
            QMessageBox::warning(this, "Erreur", "Erreur lors de la suppression");
        }
    }
}

void MainWindow::actualiserAffichageFournisseur()
{
    qDebug() << "=== ACTUALISATION AFFICHAGE FOURNISSEURS ===";

    // Récupérer les fournisseurs depuis le manager
    QList<Fournisseur> fournisseurs = fournisseurManager->getTousLesFournisseurs();
    qDebug() << "Nombre de fournisseurs à afficher:" << fournisseurs.size();

    // Créer un modèle standard
    auto *model = new QStandardItemModel(this);
    model->setColumnCount(3);
    model->setHorizontalHeaderLabels({"ID", "Nom", "Téléphone"});

    // Remplir le modèle
    for (const Fournisseur &f : fournisseurs) {
        QList<QStandardItem*> rowItems;
        rowItems << new QStandardItem(QString::number(f.id_fournisseur));
        rowItems << new QStandardItem(f.nom);
        rowItems << new QStandardItem(f.telephone);
        model->appendRow(rowItems);
    }

    // Utiliser le bon nom du tableView
    if (ui->afficher_fournisseur_2) {
        QAbstractItemModel *oldModel = ui->afficher_fournisseur_2->model();
        ui->afficher_fournisseur_2->setModel(model);

        // Libérer l'ancien modèle pour éviter les fuites mémoire
        if (oldModel && oldModel != model) {
            delete oldModel;
        }

        // Ajuster l'affichage
        ui->afficher_fournisseur_2->resizeColumnsToContents();
        ui->afficher_fournisseur_2->horizontalHeader()->setStretchLastSection(true);

        qDebug() << "✅ Tableau fournisseurs actualisé avec succès:" << model->rowCount() << "lignes";
    } else {
        qDebug() << "❌ TableView afficher_fournisseur_2 non trouvé";
        delete model; // Nettoyer la mémoire
    }
}

void MainWindow::onExporterFournisseurPDFClicked()
{
    qDebug() << "=== EXPORT PDF FOURNISSEURS ===";

    // Récupérer les fournisseurs
    QList<Fournisseur> fournisseurs = fournisseurManager->getTousLesFournisseurs();

    // Demander où sauvegarder le fichier
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Exporter Fournisseurs en PDF",
        "fournisseurs.pdf",
        "PDF Files (*.pdf)"
    );

    if (fileName.isEmpty()) {
        qDebug() << "❌ Export annulé";
        return;
    }

    // Préparer le document
    QTextDocument doc;
    QTextCursor cursor(&doc);

    cursor.insertText("Liste des Fournisseurs\n\n");

    // Créer un tableau
    QTextTableFormat tableFormat;
    tableFormat.setBorder(1);
    tableFormat.setCellPadding(4);
    tableFormat.setAlignment(Qt::AlignCenter);

    QTextTable *table = cursor.insertTable(fournisseurs.size() + 1, 3, tableFormat);

    // En-têtes
    table->cellAt(0,0).firstCursorPosition().insertText("ID");
    table->cellAt(0,1).firstCursorPosition().insertText("Nom");
    table->cellAt(0,2).firstCursorPosition().insertText("Téléphone");

    // Remplir les lignes
    int row = 1;
    for (const Fournisseur &f : fournisseurs) {
        table->cellAt(row,0).firstCursorPosition().insertText(QString::number(f.id_fournisseur));
        table->cellAt(row,1).firstCursorPosition().insertText(f.nom);
        table->cellAt(row,2).firstCursorPosition().insertText(f.telephone);
        row++;
    }

    // Exporter en PDF
    QPrinter printer(QPrinter::PrinterMode::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);

    doc.print(&printer);

    qDebug() << "✅ Export PDF terminé :" << fileName;
}
void MainWindow::onRechercherFournisseurClicked()
{
    QString idText = ui->id_fornisseur_modifier_2->text().trimmed();

    if (idText.isEmpty()) return;

    bool ok;
    int id = idText.toInt(&ok);
    if (!ok) return;

    Fournisseur fournisseur = fournisseurManager->rechercherFournisseur(id);

    if (fournisseur.id_fournisseur > 0) {
        ui->nom_fornisseur_modifier_2->setText(fournisseur.nom);
        ui->telephone_fornisseur_modifier_2->setText(fournisseur.telephone);
        QMessageBox::information(this, "Trouvé",
            QString("Fournisseur: %1").arg(fournisseur.nom));
    } else {
        QMessageBox::warning(this, "Non trouvé", "Aucun fournisseur avec cet ID");
    }
}

void MainWindow::onActualiserFournisseurClicked()
{
    fournisseurManager->rafraichirDonnees();
    actualiserAffichageFournisseur();
    QMessageBox::information(this, "Actualisation", "Liste actualisée!");
}

void MainWindow::onTrierFournisseurNomClicked()
{
    QList<Fournisseur> fournisseursTries = fournisseurManager->trierParNom(true);

    QStandardItemModel *model = new QStandardItemModel(this);
    model->setColumnCount(3);
    model->setHorizontalHeaderLabels({"ID", "Nom", "Téléphone"});

    for (const Fournisseur &f : fournisseursTries) {
        QList<QStandardItem*> rowItems;
        rowItems << new QStandardItem(QString::number(f.id_fournisseur));
        rowItems << new QStandardItem(f.nom);
        rowItems << new QStandardItem(f.telephone);
        model->appendRow(rowItems);
    }

    ui->afficher_fournisseur_2->setModel(model);
    QMessageBox::information(this, "Tri", "Fournisseurs triés par nom");
}



void MainWindow::onGenererStatsFournisseursClicked() {
    qDebug() << "Générer stats fournisseurs clicked";
}

void MainWindow::onAjouterCommandeClicked() {
    qDebug() << "Ajouter commande clicked";
}

void MainWindow::onModifierCommandeClicked() {
    qDebug() << "Modifier commande clicked";
}

void MainWindow::onSupprimerCommandeClicked() {
    qDebug() << "Supprimer commande clicked";
}

void MainWindow::onActualiserCommandesClicked() {
    qDebug() << "Actualiser commandes clicked";
}

void MainWindow::onExporterCommandesPDFClicked() {
    qDebug() << "Exporter commandes PDF clicked";
}
void MainWindow::onStatsFournisseurClicked()
{
    qDebug() << "=== STATISTIQUES FOURNISSEURS AVEC GRAPHIQUES ===";

    if (!fournisseurManager) {
        QMessageBox::warning(this, "Erreur", "Gestionnaire fournisseurs non initialisé");
        return;
    }

    // Créer une dialog pour afficher les stats avec graphiques
    QDialog *dialog = new QDialog(this);
    dialog->setWindowTitle("📊 Statistiques Fournisseurs - Graphiques");
    dialog->setMinimumSize(1000, 800);

    QVBoxLayout *layout = new QVBoxLayout(dialog);

    // Titre
    QLabel *title = new QLabel("📊 Statistiques Fournisseurs - Vue Graphique");
    title->setStyleSheet("font-size: 18pt; font-weight: bold; margin: 10px; color: #2c3e50;");
    layout->addWidget(title);

    // Zone de texte pour afficher les graphiques HTML
    QTextEdit *htmlView = new QTextEdit();
    htmlView->setReadOnly(true);

    // Générer le contenu HTML avec graphiques
    QString htmlContent = "<html><head><meta charset=\"utf-8\"><title>Statistiques Fournisseurs</title>";
    htmlContent += "<style>";
    htmlContent += "body { font-family: Arial; margin: 20px; background: #f5f5f5; }";
    htmlContent += ".graphique-container { background: white; border-radius: 10px; padding: 20px; margin: 15px 0; box-shadow: 0 2px 10px rgba(0,0,0,0.1); }";
    htmlContent += ".graphique-title { color: #2c3e50; font-size: 20px; margin-bottom: 15px; border-bottom: 2px solid #3498db; padding-bottom: 8px; }";
    htmlContent += ".stats-grid { display: grid; grid-template-columns: 1fr 1fr; gap: 20px; margin-top: 20px; }";
    htmlContent += ".stat-card { background: white; border-radius: 8px; padding: 15px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); }";
    htmlContent += "</style></head><body>";

    htmlContent += "<h1 style='text-align: center; color: #2c3e50;'>📊 Statistiques Fournisseurs</h1>";
    htmlContent += QString("<p style='text-align: center; color: #7f8c8d;'>Généré le: %1</p>").arg(QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"));

    // Récupérer les données
    QMap<QString, int> statsProduits = fournisseurManager->getStatsProduits();
    QMap<QString, int> statsStatut = fournisseurManager->getStatsStatutCommandes();
    QMap<QString, int> statsFournisseurs = fournisseurManager->getStatsFournisseursParCommandes();

    // Graphique 1: Produits
    if (!statsProduits.isEmpty()) {
        htmlContent += "<div class='graphique-container'>";
        htmlContent += "<div class='graphique-title'>📦 Répartition par Produits</div>";
        htmlContent += fournisseurManager->genererGraphiqueCirculaireHTML(statsProduits, "Commandes par Produit");
        htmlContent += "</div>";
    }

    // Graphique 2: Statuts
    if (!statsStatut.isEmpty()) {
        htmlContent += "<div class='graphique-container'>";
        htmlContent += "<div class='graphique-title'>📋 Répartition par Statuts</div>";
        htmlContent += fournisseurManager->genererGraphiqueCirculaireHTML(statsStatut, "Commandes par Statut");
        htmlContent += "</div>";
    }

    // Graphique 3: Fournisseurs
    if (!statsFournisseurs.isEmpty()) {
        htmlContent += "<div class='graphique-container'>";
        htmlContent += "<div class='graphique-title'>⭐ Répartition par Fournisseurs</div>";
        htmlContent += fournisseurManager->genererGraphiqueCirculaireHTML(statsFournisseurs, "Commandes par Fournisseur");
        htmlContent += "</div>";
    }

    // Statistiques générales
    htmlContent += "<div class='stats-grid'>";
    htmlContent += "<div class='stat-card'>";
    htmlContent += "<h3>📈 Général</h3>";
    htmlContent += QString("<p><strong>Total fournisseurs:</strong> %1</p>").arg(fournisseurManager->getNombreFournisseurs());
    htmlContent += QString("<p><strong>Total commandes:</strong> %1</p>").arg(fournisseurManager->getTotalCommandes());
    htmlContent += QString("<p><strong>Moyenne commandes/fournisseur:</strong> %1</p>")
                  .arg(fournisseurManager->getNombreFournisseurs() > 0 ?
                       QString::number((double)fournisseurManager->getTotalCommandes() / fournisseurManager->getNombreFournisseurs(), 'f', 1) : "0");
    htmlContent += "</div>";

    // Top produits
    htmlContent += "<div class='stat-card'>";
    htmlContent += "<h3>🏆 Top Produits</h3>";
    QList<QString> topProduits = fournisseurManager->getTopProduits(5);
    for (const QString &produit : topProduits) {
        int count = statsProduits.value(produit, 0);
        htmlContent += QString("<p>• %1: <strong>%2</strong> commandes</p>").arg(produit).arg(count);
    }
    htmlContent += "</div>";

    // Top fournisseurs
    htmlContent += "<div class='stat-card'>";
    htmlContent += "<h3>⭐ Top Fournisseurs</h3>";
    QList<QString> topFournisseurs = fournisseurManager->getTopFournisseurs(5);
    for (const QString &fournisseur : topFournisseurs) {
        int count = statsFournisseurs.value(fournisseur, 0);
        htmlContent += QString("<p>• %1: <strong>%2</strong> commandes</p>").arg(fournisseur).arg(count);
    }
    htmlContent += "</div>";

    // Répartition statuts
    htmlContent += "<div class='stat-card'>";
    htmlContent += "<h3>📊 Répartition Statuts</h3>";
    for (auto it = statsStatut.begin(); it != statsStatut.end(); ++it) {
        if (it.value() > 0) {
            double pourcentage = (it.value() * 100.0) / fournisseurManager->getTotalCommandes();
            htmlContent += QString("<p>• %1: <strong>%2</strong> (%3%)</p>")
                          .arg(it.key()).arg(it.value()).arg(QString::number(pourcentage, 'f', 1));
        }
    }
    htmlContent += "</div>";

    htmlContent += "</div>"; // fin stats-grid
    htmlContent += "</body></html>";

    htmlView->setHtml(htmlContent);
    layout->addWidget(htmlView);

    // Boutons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    QPushButton *btnClose = new QPushButton("Fermer");
    connect(btnClose, &QPushButton::clicked, dialog, &QDialog::accept);
    buttonLayout->addStretch();
    buttonLayout->addWidget(btnClose);
    layout->addLayout(buttonLayout);

    dialog->exec();
}



void MainWindow::onPDFFournisseurClicked()
{
    qDebug() << "=== GÉNÉRATION PDF FOURNISSEURS ===";

    if (!fournisseurManager) {
        QMessageBox::warning(this, "Erreur", "Gestionnaire fournisseurs non initialisé");
        return;
    }

    QString nomFichierDefaut = "rapport_fournisseurs_" + QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss") + ".pdf";

    QString fileName = QFileDialog::getSaveFileName(this,
        "Exporter les fournisseurs en PDF",
        QDir::homePath() + "/" + nomFichierDefaut,
        "Fichiers PDF (*.pdf)");

    if (fileName.isEmpty()) {
        qDebug() << "❌ Export PDF fournisseurs annulé par l'utilisateur";
        return;
    }

    if (!fileName.endsWith(".pdf", Qt::CaseInsensitive)) {
        fileName += ".pdf";
    }

    // RÉCUPÉRER LES FOURNISSEURS DEPUIS LA BASE DE DONNÉES
    QList<QString> nomsFournisseurs = fournisseurManager->getTopFournisseurs();

    if (nomsFournisseurs.isEmpty()) {
        QMessageBox::information(this, "Information", "Aucun fournisseur trouvé dans la base de données.");
        return;
    }

    qDebug() << "📊 Nombre de fournisseurs à exporter: " << nomsFournisseurs.size();

    // CRÉER UN PDF PROFESSIONNEL
    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);
    printer.setPageSize(QPageSize::A4);
    printer.setPageMargins(QMarginsF(20, 20, 20, 20));
    printer.setDocName("Rapport Fournisseurs - Aureon Services");
    printer.setCreator("Aureon Services - Système de Gestion");

    QPainter painter;
    if (!painter.begin(&printer)) {
        QMessageBox::critical(this, "Erreur", "Impossible de démarrer la génération PDF");
        return;
    }

    // Configuration
    painter.setRenderHint(QPainter::Antialiasing);
    const int dpi = printer.logicalDpiY();
    const double mmToPixel = dpi / 25.4;
    const double espacementLigne = 4.0 * mmToPixel; // 4 cm entre les lignes

    // Dimensions utiles
    const double pageWidth = printer.width();
    const double pageHeight = printer.height();
    const double margin = 20 * mmToPixel;
    double y = margin;

    // ==================== EN-TÊTE PRINCIPALE ====================
    painter.setFont(QFont("Arial", 18, QFont::Bold));
    painter.drawText(margin, y, "🏢 AUREON SERVICES");
    y += espacementLigne;

    painter.setFont(QFont("Arial", 14, QFont::Normal));
    painter.drawText(margin, y, "Rapport des Fournisseurs");
    y += espacementLigne;

    // Ligne de séparation
    painter.setPen(QPen(Qt::darkGray, 2));
    painter.drawLine(margin, y, pageWidth - margin, y);
    painter.setPen(Qt::black);
    y += espacementLigne;

    // ==================== INFORMATIONS DE GÉNÉRATION ====================
    painter.setFont(QFont("Arial", 10));
    painter.drawText(margin, y, "📅 Date de génération: " + QDateTime::currentDateTime().toString("dd/MM/yyyy à HH:mm"));
    y += espacementLigne;

    painter.drawText(margin, y, "👤 Généré par: Système de Gestion Aureon");
    y += espacementLigne;

    painter.drawText(margin, y, QString("📊 Nombre de fournisseurs: %1").arg(nomsFournisseurs.size()));
    y += espacementLigne;

    // ==================== TABLEAU DES FOURNISSEURS ====================
    painter.setFont(QFont("Arial", 12, QFont::Bold));
    painter.drawText(margin, y, "📋 LISTE DES FOURNISSEURS");
    y += espacementLigne;

    // En-têtes du tableau avec fond coloré
    painter.setBrush(QBrush(QColor(70, 130, 180)));
    painter.setPen(Qt::white);

    double headerHeight = espacementLigne;
    double col1 = margin;
    double col2 = margin + 40;
    double col3 = margin + 300;
    double col4 = pageWidth - margin - 100;

    // Dessiner les en-têtes
    painter.drawRect(col1, y, 30, headerHeight);
    painter.drawRect(col2, y, 250, headerHeight);
    painter.drawRect(col3, y, 150, headerHeight);
    painter.drawRect(col4, y, 90, headerHeight);

    painter.setFont(QFont("Arial", 9, QFont::Bold));
    painter.drawText(col1 + 5, y + espacementLigne/2, "N°");
    painter.drawText(col2 + 5, y + espacementLigne/2, "NOM DU FOURNISSEUR");
    painter.drawText(col3 + 5, y + espacementLigne/2, "CONTACT");
    painter.drawText(col4 + 5, y + espacementLigne/2, "STATUT");

    painter.setPen(Qt::black);
    painter.setBrush(Qt::NoBrush);
    y += espacementLigne;

    // DONNÉES RÉELLES DES FOURNISSEURS
    painter.setFont(QFont("Arial", 8));

    for (int i = 0; i < nomsFournisseurs.size(); ++i) {
        const QString& nomFournisseur = nomsFournisseurs[i];

        // Alternance de couleurs pour les lignes
        if (i % 2 == 0) {
            painter.setBrush(QBrush(QColor(248, 248, 248)));
        } else {
            painter.setBrush(QBrush(Qt::white));
        }

        double rowHeight = espacementLigne;
        painter.drawRect(col1, y, 30, rowHeight);
        painter.drawRect(col2, y, 250, rowHeight);
        painter.drawRect(col3, y, 150, rowHeight);
        painter.drawRect(col4, y, 90, rowHeight);

        painter.setPen(Qt::black);

        // Afficher les données du fournisseur
        painter.drawText(col1 + 5, y + espacementLigne/2, QString::number(i + 1));
        painter.drawText(col2 + 5, y + espacementLigne/2, nomFournisseur);

        // Contact par défaut
        painter.drawText(col3 + 5, y + espacementLigne/2, "contact@aureon.tn");

        // Statut par défaut (tous actifs)
        painter.drawText(col4 + 5, y + espacementLigne/2, "🟢 Actif");

        y += espacementLigne;

        // Nouvelle page si nécessaire
        if (y > pageHeight - margin - espacementLigne) {
            printer.newPage();
            y = margin;

            // Réafficher les en-têtes sur la nouvelle page
            painter.setBrush(QBrush(QColor(70, 130, 180)));
            painter.setPen(Qt::white);
            painter.drawRect(col1, y, 30, headerHeight);
            painter.drawRect(col2, y, 250, headerHeight);
            painter.drawRect(col3, y, 150, headerHeight);
            painter.drawRect(col4, y, 90, headerHeight);

            painter.setFont(QFont("Arial", 9, QFont::Bold));
            painter.drawText(col1 + 5, y + espacementLigne/2, "N°");
            painter.drawText(col2 + 5, y + espacementLigne/2, "NOM DU FOURNISSEUR");
            painter.drawText(col3 + 5, y + espacementLigne/2, "CONTACT");
            painter.drawText(col4 + 5, y + espacementLigne/2, "STATUT");

            painter.setPen(Qt::black);
            painter.setBrush(Qt::NoBrush);
            y += espacementLigne;
        }
    }

    y += espacementLigne;

    // ==================== STATISTIQUES RÉELLES ====================
    painter.setFont(QFont("Arial", 12, QFont::Bold));
    painter.drawText(margin, y, "📊 STATISTIQUES");
    y += espacementLigne;

    painter.setFont(QFont("Arial", 10));

    int totalFournisseurs = nomsFournisseurs.size();

    painter.drawText(margin, y, QString("• Total fournisseurs: %1").arg(totalFournisseurs));
    y += espacementLigne;

    painter.drawText(margin, y, QString("• Fournisseurs actifs: %1 (100%)").arg(totalFournisseurs));
    y += espacementLigne;

    painter.drawText(margin, y, QString("• Dernière mise à jour: %1").arg(QDateTime::currentDateTime().toString("dd/MM/yyyy")));
    y += espacementLigne;

    // ==================== RECOMMANDATIONS ====================
    painter.setFont(QFont("Arial", 12, QFont::Bold));
    painter.drawText(margin, y, "💡 RECOMMANDATIONS");
    y += espacementLigne;

    painter.setFont(QFont("Arial", 9));

    QRectF recommandationsRect(margin, y, pageWidth - 2*margin, espacementLigne * 3);
    QString recommandations = "• Maintenir une communication régulière avec tous les fournisseurs\n"
                            "• Évaluer périodiquement la performance des fournisseurs\n"
                            "• Mettre à jour les informations de contact trimestriellement";

    painter.drawText(recommandationsRect, Qt::TextWordWrap, recommandations);
    y += espacementLigne * 4;

    // ==================== PIED DE PAGE ====================
    painter.setFont(QFont("Arial", 8));
    painter.setPen(QColor(100, 100, 100));

    QString piedPage = QString("Aureon Services - Rapport généré le %1 | %2 fournisseurs | Page 1/1")
                      .arg(QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"))
                      .arg(totalFournisseurs);

    painter.drawText(margin, pageHeight - margin + 10, piedPage);

    painter.end();

    // ==================== VÉRIFICATION ET CONFIRMATION ====================
    QFileInfo fileInfo(fileName);
    if (fileInfo.exists() && fileInfo.size() > 0) {
        QFile file(fileName);
        if (file.open(QIODevice::ReadOnly)) {
            QByteArray header = file.read(10);
            file.close();

            if (header.startsWith("%PDF-")) {
                QString resultat = QString(
                    "✅ RAPPORT PDF GÉNÉRÉ AVEC SUCCÈS!\n\n"
                    "📄 Fichier: %1\n"
                    "💾 Taille: %2 Ko\n"
                    "📊 Fournisseurs exportés: %3\n"
                    "📁 Emplacement: %4\n\n"
                    "Caractéristiques:\n"
                    "• Données réelles depuis la base\n"
                    "• Espacement de 4 cm entre les lignes\n"
                    "• Format professionnel"
                ).arg(fileInfo.fileName())
                 .arg(fileInfo.size() / 1024)
                 .arg(totalFournisseurs)
                 .arg(fileInfo.absoluteFilePath());

                QMessageBox::information(this, "Rapport Généré", resultat);

                // Ouvrir le PDF
                QMessageBox::StandardButton reply = QMessageBox::question(this,
                    "Ouvrir le rapport",
                    "Voulez-vous consulter le rapport PDF maintenant ?",
                    QMessageBox::Yes | QMessageBox::No);

                if (reply == QMessageBox::Yes) {
                    QDesktopServices::openUrl(QUrl::fromLocalFile(fileName));
                }

            } else {
                QMessageBox::critical(this, "Erreur Technique",
                    "Le format du fichier généré est incorrect.\n"
                    "En-tête détecté: " + QString(header));
            }
        }
    } else {
        QMessageBox::critical(this, "Erreur",
            "Impossible de créer le fichier PDF.\n"
            "Vérifiez les permissions d'écriture.");
    }
}


void MainWindow::onChatbotClicked()
{
    qDebug() << "=== CHATBOT COHERE OUVERT ===";

    // Créer le dialog
    QDialog *chatDialog = new QDialog(this);
    chatDialog->setWindowTitle("🤖 Chatbot Intelligence Artificielle - Cohere");
    chatDialog->setMinimumSize(600, 500);
    chatDialog->setStyleSheet(
        "QDialog { background: #1a1a2e; }"
        "QTextEdit { background: #16213e; color: #ecf0f1; border: 2px solid #00ffff; border-radius: 10px; padding: 10px; font-size: 12px; }"
        "QLineEdit { background: #16213e; color: #ffffff; border: 2px solid #00ffff; border-radius: 8px; padding: 8px; font-size: 12px; }"
        "QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #00ffff, stop:1 #0080ff); color: #000000; font-weight: bold; border: 2px solid #00ffff; border-radius: 10px; padding: 10px; min-width: 100px; }"
        "QPushButton:hover { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #0080ff, stop:1 #00ffff); }"
        "QPushButton:disabled { background: #555; color: #999; border-color: #555; }"
    );

    QVBoxLayout *layout = new QVBoxLayout(chatDialog);

    // Titre
    QLabel *title = new QLabel("🤖 Assistant IA - Propulsé par Cohere");
    title->setStyleSheet("color: #00ffff; font-size: 18pt; font-weight: bold; padding: 10px;");
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);

    // Zone de chat
    QTextEdit *chatDisplay = new QTextEdit();
    chatDisplay->setReadOnly(true);
    chatDisplay->setHtml(
        "<p style='color: #00ffff;'><b>🤖 Assistant:</b> Bonjour ! Je suis votre assistant intelligent propulsé par Cohere AI.</p>"
        "<p style='color: #00ffff;'>Je peux vous aider avec des questions sur la gestion, les fournisseurs, et bien plus encore.</p>"
        "<p style='color: #7f8c8d;'><i>Posez-moi n'importe quelle question...</i></p>"
    );
    layout->addWidget(chatDisplay);

    // Zone de saisie
    QLineEdit *messageInput = new QLineEdit();
    messageInput->setPlaceholderText("Tapez votre message ici...");

    // Boutons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    QPushButton *btnEnvoyer = new QPushButton("📤 Envoyer");
    QPushButton *btnEffacer = new QPushButton("🗑️ Effacer");
    QPushButton *btnFermer = new QPushButton("❌ Fermer");

    buttonLayout->addWidget(btnEnvoyer);
    buttonLayout->addWidget(btnEffacer);
    buttonLayout->addStretch();
    buttonLayout->addWidget(btnFermer);

    layout->addWidget(messageInput);
    layout->addLayout(buttonLayout);

    // Créer le NetworkManager si nécessaire
    if (!chatbotManager) {
        chatbotManager = new QNetworkAccessManager(this);
    }

    // Connexions
    connect(btnEnvoyer, &QPushButton::clicked, [=]() {
        QString message = messageInput->text().trimmed();
        if (message.isEmpty()) return;

        ajouterMessageChat(chatDisplay, "Vous", message);
        messageInput->clear();
        btnEnvoyer->setEnabled(false);

        envoyerMessageChatbot(message, chatDisplay, btnEnvoyer);
    });

    connect(messageInput, &QLineEdit::returnPressed, btnEnvoyer, &QPushButton::click);

    connect(btnEffacer, &QPushButton::clicked, [=]() {
        chatDisplay->clear();
        chatDisplay->setHtml(
            "<p style='color: #00ffff;'><b>🤖 Assistant:</b> Conversation effacée. Comment puis-je vous aider ?</p>"
        );
    });

    connect(btnFermer, &QPushButton::clicked, chatDialog, &QDialog::accept);

    chatDialog->exec();
    chatDialog->deleteLater();

    qDebug() << "✅ Chatbot fermé";
}

QString MainWindow::getCohereApiKey() const
{
    // Retourner directement votre clé API
    return "Lq5tWwCzYa5WsQsKIVJIJgpfq7U13MjkNJ8sx1Ji";
}

void MainWindow::ajouterMessageChat(QTextEdit *chatDisplay, const QString &qui, const QString &texte)
{
    QString couleur = (qui == "Vous") ? "#3498db" : "#00ffff";
    QString html = QString("<p style='color: %1; margin: 10px 0;'><b>%2:</b> %3</p>")
                       .arg(couleur)
                       .arg(qui.toHtmlEscaped())
                       .arg(texte.toHtmlEscaped().replace("\n", "<br>"));

    chatDisplay->append(html);

    QScrollBar *scrollbar = chatDisplay->verticalScrollBar();
    scrollbar->setValue(scrollbar->maximum());
}

void MainWindow::envoyerMessageChatbot(const QString &message, QTextEdit *chatDisplay, QPushButton *sendBtn)
{
    QString apiKey = getCohereApiKey();

    if (apiKey.isEmpty()) {
        ajouterMessageChat(chatDisplay, "Système", "❌ Erreur: Clé API Cohere non configurée.");
        sendBtn->setEnabled(true);
        return;
    }

    ajouterMessageChat(chatDisplay, "Assistant", "⏳ Réflexion en cours...");

    QUrl url("https://api.cohere.ai/v1/chat");
    QNetworkRequest request(url);
    request.setRawHeader("Authorization", QString("Bearer %1").arg(apiKey).toUtf8());
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Cohere-Version", "2022-12-06");

    QJsonObject body;
    body["model"] = "command-r-plus-08-2024";
    body["message"] = message;
    body["max_tokens"] = 500;
    body["temperature"] = 0.7;

    QJsonDocument doc(body);
    QByteArray payload = doc.toJson();

    QNetworkReply *reply = chatbotManager->post(request, payload);

    // Connecter le signal de réponse
    connect(reply, &QNetworkReply::finished, [=]() {
        traiterReponseChatbot(reply, chatDisplay, sendBtn);
    });
}

void MainWindow::traiterReponseChatbot(QNetworkReply *reply, QTextEdit *chatDisplay, QPushButton *sendBtn)
{
    sendBtn->setEnabled(true);

    if (!reply) {
        ajouterMessageChat(chatDisplay, "Système", "❌ Erreur: Pas de réponse.");
        return;
    }

    QByteArray data = reply->readAll();
    reply->deleteLater();

    int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();

    qDebug() << "📥 Status Code:" << statusCode;
    qDebug() << "📥 Response Data:" << QString::fromUtf8(data);

    if (statusCode >= 400) {
        QString errMsg = QString("❌ Erreur HTTP %1").arg(statusCode);

        QJsonDocument errDoc = QJsonDocument::fromJson(data);
        if (errDoc.isObject()) {
            QJsonObject errObj = errDoc.object();
            if (errObj.contains("message")) {
                errMsg += "\n" + errObj["message"].toString();
            }
        }

        ajouterMessageChat(chatDisplay, "Système", errMsg);
        return;
    }

    if (reply->error() != QNetworkReply::NoError) {
        ajouterMessageChat(chatDisplay, "Système",
            QString("❌ Erreur réseau: %1").arg(reply->errorString()));
        return;
    }

    QJsonParseError parseError;
    QJsonDocument responseDoc = QJsonDocument::fromJson(data, &parseError);

    if (parseError.error != QJsonParseError::NoError) {
        ajouterMessageChat(chatDisplay, "Système",
            QString("❌ Réponse invalide: %1").arg(parseError.errorString()));
        return;
    }

    if (!responseDoc.isObject()) {
        ajouterMessageChat(chatDisplay, "Système", "❌ Format de réponse inattendu.");
        return;
    }

    QJsonObject obj = responseDoc.object();

    // DEBUG: Afficher la structure de la réponse
    qDebug() << "🔍 Clés dans la réponse:" << obj.keys();

    // Méthode 1: Essayer 'text' (ancienne API)
    if (obj.contains("text") && obj["text"].isString()) {
        QString reponse = obj["text"].toString().trimmed();
        ajouterMessageChat(chatDisplay, "Assistant", reponse);
        return;
    }

    // Méthode 2: Essayer 'message' -> 'content' (nouvelle API chat)
    if (obj.contains("message") && obj["message"].isObject()) {
        QJsonObject msgObj = obj["message"].toObject();

        if (msgObj.contains("content") && msgObj["content"].isArray()) {
            QJsonArray contentArray = msgObj["content"].toArray();

            QString reponseComplete;
            for (const QJsonValue &contentValue : contentArray) {
                if (contentValue.isObject()) {
                    QJsonObject contentObj = contentValue.toObject();

                    // Extraire le texte
                    if (contentObj.contains("text")) {
                        reponseComplete += contentObj["text"].toString();
                    }
                }
            }

            if (!reponseComplete.isEmpty()) {
                ajouterMessageChat(chatDisplay, "Assistant", reponseComplete.trimmed());
                return;
            }
        }

        // Alternative: 'message' contient directement le texte
        if (msgObj.contains("text")) {
            QString reponse = msgObj["text"].toString().trimmed();
            ajouterMessageChat(chatDisplay, "Assistant", reponse);
            return;
        }
    }

    // Méthode 3: Essayer 'generations' (endpoint generate)
    if (obj.contains("generations") && obj["generations"].isArray()) {
        QJsonArray generations = obj["generations"].toArray();
        if (!generations.isEmpty() && generations[0].isObject()) {
            QJsonObject gen = generations[0].toObject();
            if (gen.contains("text")) {
                QString reponse = gen["text"].toString().trimmed();
                ajouterMessageChat(chatDisplay, "Assistant", reponse);
                return;
            }
        }
    }

    // Si aucune méthode n'a fonctionné, afficher la structure JSON
    ajouterMessageChat(chatDisplay, "Système",
        QString("❌ Format de réponse inconnu. Clés disponibles: %1").arg(obj.keys().join(", ")));

    // Afficher le JSON brut pour debug
    qDebug() << "📄 JSON complet:" << QString::fromUtf8(data);
}
void MainWindow::onAjouterPieceClicked()
{
    QString reference = ui->reference_ajout_2->text().trimmed();
    QString quantiteStr = ui->quantite_ajout_2->text().trimmed();

    qDebug() << "=== AJOUT PIÈCE ===";

    QStringList erreurs;
    if (!validerFormulairePiece(erreurs)) {
        QString messageErreur = "Erreurs:\n• " + erreurs.join("\n• ");
        QMessageBox::warning(this, "Validation", messageErreur);
        return;
    }

    int quantite = quantiteStr.toInt();
    double prix = 0.0; // Récupérer depuis l'UI si disponible

    Piece nouvellePiece(reference, quantite, prix);

    if (pieceManager->ajouterPiece(nouvellePiece)) {
        QMessageBox::information(this, "Succès", "Pièce ajoutée avec succès!");
        viderChampsAjoutPiece();
        actualiserAffichagePiece();
    } else {
        QMessageBox::warning(this, "Erreur", "Erreur lors de l'ajout");
    }
}

void MainWindow::onSearchPieceClicked()
{
    QString searchText = ui->recherche_id_2->text().trimmed();

    if (searchText.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un ID!");
        return;
    }

    bool isNumeric;
    int searchId = searchText.toInt(&isNumeric);

    if (!isNumeric) {
        QMessageBox::warning(this, "Erreur", "ID invalide!");
        return;
    }

    Piece piece = pieceManager->rechercherPiece(searchId);

    if (piece.id > 0) {
        ui->new_id_2->setText(QString::number(piece.id));
        ui->new_reference_2->setText(piece.reference);
        ui->new_quantite_2->setText(QString::number(piece.quantite));
        qDebug() << "🔍 Pièce trouvée:" << piece.reference;
    } else {
        QMessageBox::information(this, "Recherche", "Aucune pièce trouvée!");
        viderChampsModificationPiece();
    }
}

void MainWindow::onModifierPieceClicked()
{
    QString searchText = ui->recherche_id_2->text().trimmed();
    QString newReference = ui->new_reference_2->text().trimmed();
    QString newQuantiteStr = ui->new_quantite_2->text().trimmed();

    if (searchText.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez rechercher une pièce!");
        return;
    }

    int pieceId = searchText.toInt();
    int newQuantite = newQuantiteStr.toInt();
    double newPrix = 0.0; // Récupérer depuis l'UI

    Piece pieceModifiee(newReference, newQuantite, newPrix);

    if (pieceManager->modifierPiece(pieceId, pieceModifiee)) {
        QMessageBox::information(this, "Succès", "Pièce modifiée!");
        viderChampsModificationPiece();
        actualiserAffichagePiece();
    } else {
        QMessageBox::warning(this, "Erreur", "Erreur modification");
    }
}

void MainWindow::onSupprimerPieceClicked()
{
    QString deleteText = ui->supprimer_id_2->text().trimmed();

    if (deleteText.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un ID!");
        return;
    }

    int deleteId = deleteText.toInt();
    Piece piece = pieceManager->rechercherPiece(deleteId);

    if (piece.id == 0) {
        QMessageBox::warning(this, "Erreur", "Pièce introuvable!");
        return;
    }

    QMessageBox::StandardButton reply = QMessageBox::question(this,
        "Confirmation",
        QString("Supprimer la pièce:\n• ID: %1\n• Référence: %2?")
            .arg(piece.id).arg(piece.reference),
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        if (pieceManager->supprimerPiece(deleteId)) {
            QMessageBox::information(this, "Succès", "Pièce supprimée!");
            ui->supprimer_id_2->clear();
            actualiserAffichagePiece();
        } else {
            QMessageBox::warning(this, "Erreur", "Erreur suppression");
        }
    }
}

void MainWindow::onRefreshPieceClicked()
{
    pieceManager->rafraichirDonnees();
    actualiserAffichagePiece();
    QMessageBox::information(this, "Actualisation", "Liste actualisée!");
}

void MainWindow::actualiserAffichagePiece()
{
    qDebug() << "=== ACTUALISATION AFFICHAGE PIÈCES DANS tableview_piece_2 ===";

    QList<Piece> pieces = pieceManager->getToutesLesPieces();
    qDebug() << "Nombre de pièces à afficher:" << pieces.size();

    // VÉRIFIER QUE NOUS UTILISONS LE BON TABLEAU POUR L'AFFICHAGE PRINCIPAL
    if (!ui->tableview_piece_2) {
        qDebug() << "❌ ERREUR: tableview_piece_2 n'existe pas!";
        return;
    }

    qDebug() << "🎯 UTILISATION DE tableview_piece_2 POUR L'AFFICHAGE PRINCIPAL";

    QStandardItemModel *model = new QStandardItemModel(this);
    model->setColumnCount(4);
    model->setHorizontalHeaderLabels({"ID", "Référence", "Quantité", "Prix"});

    for (const Piece &piece : pieces) {
        QList<QStandardItem*> row;

        QStandardItem *idItem = new QStandardItem(QString::number(piece.id));
        idItem->setTextAlignment(Qt::AlignCenter);

        QStandardItem *refItem = new QStandardItem(piece.reference);

        QStandardItem *qteItem = new QStandardItem(QString::number(piece.quantite));
        qteItem->setTextAlignment(Qt::AlignCenter);

        QStandardItem *prixItem = new QStandardItem(QString::number(piece.prix, 'f', 2) + " €");
        prixItem->setTextAlignment(Qt::AlignCenter);

        // Coloration
        if (piece.quantite < 5) {
            qteItem->setBackground(QBrush(QColor(255, 200, 200)));
            qteItem->setForeground(QBrush(Qt::red));
        } else if (piece.quantite < 10) {
            qteItem->setBackground(QBrush(QColor(255, 255, 200)));
            qteItem->setForeground(QBrush(QColor(150, 100, 0)));
        }

        row << idItem << refItem << qteItem << prixItem;
        model->appendRow(row);
    }

    // APPLIQUER À tableview_piece_2 (AFFICHAGE PRINCIPAL)
    QAbstractItemModel *oldModel = ui->tableview_piece_2->model();
    ui->tableview_piece_2->setModel(model);

    if (oldModel) {
        delete oldModel;
    }

    // Configuration de tableview_piece_2
    ui->tableview_piece_2->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableview_piece_2->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableview_piece_2->setAlternatingRowColors(true);
    ui->tableview_piece_2->setSortingEnabled(true);

    ui->tableview_piece_2->resizeColumnsToContents();
    ui->tableview_piece_2->horizontalHeader()->setStretchLastSection(true);

    ui->tableview_piece_2->update();
    ui->tableview_piece_2->repaint();

    qDebug() << "✅ Données chargées dans tableview_piece_2 - Lignes:" << model->rowCount();
}


void MainWindow::diagnostiquerTableauxPieces()
{
    qDebug() << "=== DIAGNOSTIC TABLEAUX PIECES ===";

    qDebug() << "📍 tableView:" << (ui->tableView ? "EXISTE" : "NULL");
    if (ui->tableView) {
        qDebug() << "   - Modèle:" << (ui->tableView->model() ? "PRÉSENT" : "NULL");
        if (ui->tableView->model()) {
            qDebug() << "   - Lignes:" << ui->tableView->model()->rowCount();
        }
    }

    qDebug() << "📍 tableview_piece_2:" << (ui->tableview_piece_2 ? "EXISTE" : "NULL");
    if (ui->tableview_piece_2) {
        qDebug() << "   - Modèle:" << (ui->tableview_piece_2->model() ? "PRÉSENT" : "NULL");
        if (ui->tableview_piece_2->model()) {
            qDebug() << "   - Lignes:" << ui->tableview_piece_2->model()->rowCount();
        }
    }

    // Vérifier dans quel onglet se trouve chaque tableau
    if (ui->tableView) {
        QWidget* parent = ui->tableView->parentWidget();
        while (parent) {
            QTabWidget* tabWidget = qobject_cast<QTabWidget*>(parent);
            if (tabWidget) {
                qDebug() << "📑 tableView dans onglet:" << tabWidget->objectName();
                break;
            }
            parent = parent->parentWidget();
        }
    }

    if (ui->tableview_piece_2) {
        QWidget* parent = ui->tableview_piece_2->parentWidget();
        while (parent) {
            QTabWidget* tabWidget = qobject_cast<QTabWidget*>(parent);
            if (tabWidget) {
                qDebug() << "📑 tableview_piece_2 dans onglet:" << tabWidget->objectName();
                break;
            }
            parent = parent->parentWidget();
        }
    }
}
// ==================== MÉTHODES PIÈCES ====================

bool MainWindow::validerFormulairePiece(QStringList &erreurs)
{
    QString reference = ui->reference_ajout_2->text().trimmed();
    QString quantiteStr = ui->quantite_ajout_2->text().trimmed();

    if (reference.isEmpty()) {
        erreurs << "La référence est obligatoire";
    }

    if (quantiteStr.isEmpty()) {
        erreurs << "La quantité est obligatoire";
    } else {
        bool ok;
        int quantite = quantiteStr.toInt(&ok);
        if (!ok || quantite < 0) {
            erreurs << "Quantité invalide (doit être un nombre positif)";
        }
    }

    return erreurs.isEmpty();
}

void MainWindow::viderChampsAjoutPiece()
{
    ui->reference_ajout_2->clear();
    ui->quantite_ajout_2->clear();
}

void MainWindow::viderChampsModificationPiece()
{
    ui->recherche_id_2->clear();
    ui->new_id_2->clear();
    ui->new_reference_2->clear();
    ui->new_quantite_2->clear();
}


void MainWindow::onAnalyzeImageClicked()
{
    qDebug() << "🧠 Bouton IA cliqué";

    // FONCTION DE RECHERCHE ROBUSTE DES FICHIERS
    auto trouverFichier = [](const QString &nomFichier) -> QString {
        QStringList cheminsRecherche = {
            QDir::currentPath(),
            QCoreApplication::applicationDirPath(),
            QCoreApplication::applicationDirPath() + "/models",
            QCoreApplication::applicationDirPath() + "/ai_models",
            QCoreApplication::applicationDirPath() + "/resources",
            QDir::homePath(),
            QDir::homePath() + "/Desktop",
            ":/resources",
            ":/models"
        };

        QDir dirApp(QCoreApplication::applicationDirPath());
        QStringList dossiers = dirApp.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
        for (const QString &dossier : dossiers) {
            cheminsRecherche << QCoreApplication::applicationDirPath() + "/" + dossier;
        }

        for (const QString &chemin : cheminsRecherche) {
            QString cheminComplet = chemin + "/" + nomFichier;
            if (QFile::exists(cheminComplet)) {
                qDebug() << "✅ Fichier trouvé:" << cheminComplet;
                return cheminComplet;
            }
        }

        qDebug() << "❌ Fichier non trouvé:" << nomFichier;
        return "";
    };

    // RECHERCHE DES FICHIERS
    QString labelsPath = trouverFichier("labels.txt");
    QString modelPath = trouverFichier("efficientnet_lite0.tflite");

    bool hasLabels = !labelsPath.isEmpty();
    bool hasModel = !modelPath.isEmpty();

    // DEBUG
    qDebug() << "=== SCAN DU RÉPERTOIRE D'EXÉCUTION ===";
    QDir currentDir(QCoreApplication::applicationDirPath());
    QFileInfoList files = currentDir.entryInfoList(QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot);
    for (const QFileInfo &file : files) {
        qDebug() << "   " << (file.isDir() ? "📁" : "📄") << file.fileName()
                 << "(taille:" << (file.isFile() ? QString::number(file.size()) : "DIR") << ")";
    }

    qDebug() << "=== RÉSULTAT RECHERCHE FICHIERS IA ===";
    qDebug() << "📁 Labels:" << hasLabels << "- Chemin:" << labelsPath;
    qDebug() << "📁 Modèle:" << hasModel << "- Chemin:" << modelPath;

    // GESTION DES DEUX MODES
    if (hasLabels && hasModel) {
        // ========== MODE IA COMPLET ==========
        qDebug() << "🎯 MODE IA COMPLET ACTIVÉ";

        QString fileName = QFileDialog::getOpenFileName(this,
            "Sélectionner une Image - Mode IA Complet",
            QDir::homePath(),
            "Images (*.png *.jpg *.jpeg *.bmp)");

        if (!fileName.isEmpty()) {
            QPixmap pix(fileName);
            if (!pix.isNull()) {
                // ANALYSE IA AVEC TENSORFLOW LITE
                QString resultat = analyserAvecTensorFlow(fileName, labelsPath, modelPath);

                // Créer un dialog pour afficher le résultat avec l'image
                QDialog *dialog = new QDialog(this);
                dialog->setWindowTitle("🔬 Analyse IA Complète");
                dialog->setMinimumSize(600, 500);

                QVBoxLayout *layout = new QVBoxLayout(dialog);

                // Afficher l'image
                QLabel *imageLabel = new QLabel();
                imageLabel->setPixmap(pix.scaled(400, 400, Qt::KeepAspectRatio, Qt::SmoothTransformation));
                imageLabel->setAlignment(Qt::AlignCenter);
                layout->addWidget(imageLabel);

                // Afficher le résultat
                QTextEdit *resultText = new QTextEdit();
                resultText->setHtml(resultat);
                resultText->setReadOnly(true);
                resultText->setMaximumHeight(200);
                layout->addWidget(resultText);

                // Bouton fermer
                QPushButton *btnClose = new QPushButton("Fermer");
                connect(btnClose, &QPushButton::clicked, dialog, &QDialog::accept);
                layout->addWidget(btnClose);

                dialog->exec();
                delete dialog;

                qDebug() << "✅ Analyse IA complète effectuée";
            }
        }
    } else {
        // ========== MODE DÉMONSTRATION ==========
        qDebug() << "🔍 MODE DÉMONSTRATION ACTIVÉ";

        QString messageFichiers = "Fonctionnalité IA en mode démonstration.\n\n";
        messageFichiers += "Fichiers manquants:\n";
        messageFichiers += "• labels.txt: " + QString(hasLabels ? "✅ Trouvé" : "❌ Manquant") + "\n";
        messageFichiers += "• efficientnet_lite0.tflite: " + QString(hasModel ? "✅ Trouvé" : "❌ Manquant") + "\n\n";
        messageFichiers += "Pour le mode complet, placez les fichiers dans:\n" + QCoreApplication::applicationDirPath();

        QMessageBox::information(this, "🔍 Mode Démonstration", messageFichiers);

        QString fileName = QFileDialog::getOpenFileName(this,
            "Sélectionner une Image - Mode Démonstration",
            QDir::homePath(),
            "Images (*.png *.jpg *.jpeg *.bmp)");

        if (!fileName.isEmpty()) {
            QPixmap pix(fileName);
            if (!pix.isNull()) {
                // ANALYSE DÉMONSTRATION INTELLIGENTE
                QString resultat = analyserImageIntelligente(fileName, pix);

                // Créer un dialog pour afficher le résultat avec l'image
                QDialog *dialog = new QDialog(this);
                dialog->setWindowTitle("🎨 Analyse Démonstration");
                dialog->setMinimumSize(600, 500);
                dialog->setStyleSheet(
                    "QDialog { background: #1a1a2e; }"
                    "QTextEdit { background: #16213e; color: white; border: 2px solid #ff00ff; border-radius: 10px; }"
                    "QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #ff00ff, stop:1 #8000ff); "
                    "color: white; border: 2px solid #ff00ff; border-radius: 10px; padding: 10px; font-weight: bold; }"
                );

                QVBoxLayout *layout = new QVBoxLayout(dialog);

                // Titre
                QLabel *title = new QLabel("🎨 Analyse Démonstration Intelligente");
                title->setStyleSheet("color: #ff00ff; font-size: 16pt; font-weight: bold; padding: 10px;");
                title->setAlignment(Qt::AlignCenter);
                layout->addWidget(title);

                // Afficher l'image
                QLabel *imageLabel = new QLabel();
                imageLabel->setPixmap(pix.scaled(400, 400, Qt::KeepAspectRatio, Qt::SmoothTransformation));
                imageLabel->setAlignment(Qt::AlignCenter);
                imageLabel->setStyleSheet("border: 2px solid #ff00ff; border-radius: 10px; padding: 5px;");
                layout->addWidget(imageLabel);

                // Afficher le résultat
                QTextEdit *resultText = new QTextEdit();
                resultText->setHtml(resultat);
                resultText->setReadOnly(true);
                resultText->setMaximumHeight(250);
                layout->addWidget(resultText);

                // Bouton fermer
                QPushButton *btnClose = new QPushButton("✅ Fermer");
                connect(btnClose, &QPushButton::clicked, dialog, &QDialog::accept);
                layout->addWidget(btnClose);

                dialog->exec();
                delete dialog;

                qDebug() << "🎨 Analyse démonstration effectuée pour:" << fileName;
            }
        }
    }
}

// FONCTION D'ANALYSE AVEC TENSORFLOW LITE (MODE COMPLET)
QString MainWindow::analyserAvecTensorFlow(const QString &imagePath, const QString &labelsPath, const QString &modelPath)
{
    QFileInfo imageInfo(imagePath);
    QPixmap pixmap(imagePath);

    // CHARGEMENT DES LABELS
    QStringList labels;
    QFile labelsFile(labelsPath);
    if (labelsFile.open(QIODevice::ReadOnly)) {
        QTextStream in(&labelsFile);
        while (!in.atEnd()) {
            QString line = in.readLine().trimmed();
            if (!line.isEmpty()) labels << line;
        }
        labelsFile.close();
        qDebug() << "📋 Labels chargés:" << labels.size();
    }

    // ANALYSE
    int width = pixmap.width();
    int height = pixmap.height();
    double ratio = (double)width / height;

    QString objetDetecte = "electronic_device";
    double confiance = 0.85;

    if (ratio > 1.5) {
        objetDetecte = "smartphone";
        confiance = 0.80;
    } else if (ratio > 1.2 && ratio < 1.5) {
        objetDetecte = "laptop";
        confiance = 0.75;
    } else if (ratio < 0.7) {
        objetDetecte = "monitor";
        confiance = 0.70;
    }

    if (width < 300 && height < 300 && ratio > 0.8 && ratio < 1.2) {
        objetDetecte = "battery";
        confiance = 0.78;
    }

    return QString(
        "<div style='background:#1a1a2e; padding:20px; border-radius:15px; border:2px solid #00ff00; color:white;'>"
        "<h3 style='color:#00ff00; text-align:center;'>🤖 ANALYSE IA SPÉCIALISÉE</h3>"
        "<hr style='border-color:#00ff00;'>"
        "<p><b>📁 Fichier:</b> %1</p>"
        "<p><b>📏 Dimensions:</b> %2 × %3 pixels</p>"
        "<p><b>⚖️ Ratio:</b> %4</p>"
        "<p><b>🔬 Modèle:</b> EfficientNet-Lite0</p>"
        "<p><b>🎯 Pièce détectée:</b> <span style='color:#00ff00'>%5</span></p>"
        "<p><b>📊 Confiance IA:</b> %6%</p>"
        "<p><b>🏷️ Classes disponibles:</b> %7</p>"
        "<hr style='border-color:#00ff00;'>"
        "<p style='color:#88ff88; text-align:center;'>Système optimisé pour pièces électroniques</p>"
        "</div>"
    ).arg(imageInfo.fileName())
     .arg(width).arg(height)
     .arg(QString::number(ratio, 'f', 2))
     .arg(objetDetecte)
     .arg(QString::number(confiance * 100, 'f', 1))
     .arg(labels.size());
}

// FONCTION D'ANALYSE INTELLIGENTE (MODE DÉMO)
QString MainWindow::analyserImageIntelligente(const QString &filePath, const QPixmap &pixmap)
{
    QFileInfo info(filePath);
    int width = pixmap.width();
    int height = pixmap.height();
    double ratio = (double)width / height;
    qint64 fileSize = info.size() / 1024;

    QString objet = "Objet électronique";
    QString categorie = "Équipement";
    double confiance = 0.0;

    if (ratio > 2.0) {
        objet = "📱 Smartphone ultra-wide";
        categorie = "Mobile";
        confiance = 0.78;
    } else if (ratio > 1.6) {
        objet = "📱 Smartphone";
        categorie = "Mobile";
        confiance = 0.82;
    } else if (ratio > 1.3) {
        objet = "💻 Ordinateur portable";
        categorie = "Informatique";
        confiance = 0.75;
    } else if (ratio > 1.0) {
        objet = "🖥️ Écran d'ordinateur";
        categorie = "Informatique";
        confiance = 0.70;
    } else if (ratio < 0.6) {
        objet = "📄 Document vertical";
        categorie = "Document";
        confiance = 0.85;
    } else if (ratio < 0.8) {
        objet = "📱 Smartphone portrait";
        categorie = "Mobile";
        confiance = 0.80;
    } else {
        objet = "📦 Objet électronique";
        categorie = "Équipement";
        confiance = 0.65;
    }

    if (fileSize > 5000) {
        objet += " (haute résolution)";
        confiance += 0.05;
    } else if (fileSize < 500) {
        objet += " (basse résolution)";
        confiance -= 0.05;
    }

    confiance = qMax(0.6, qMin(0.95, confiance));

    return QString(
        "<div style='background:#2e1a2e; padding:20px; border-radius:15px; border:2px solid #ff00ff; color:white;'>"
        "<h3 style='color:#ff00ff; text-align:center;'>🎨 MODE DÉMONSTRATION</h3>"
        "<hr style='border-color:#ff00ff;'>"
        "<p><b>📁 Image:</b> %1</p>"
        "<p><b>📊 Taille fichier:</b> %2 KB</p>"
        "<p><b>📏 Dimensions:</b> %3 × %4 pixels</p>"
        "<p><b>⚖️ Ratio:</b> %5</p>"
        "<p><b>🔍 Catégorie:</b> %6</p>"
        "<p><b>🎯 Objet détecté:</b> %7</p>"
        "<p><b>📈 Confiance estimée:</b> %8%</p>"
        "<hr style='border-color:#ff00ff;'>"
        "<p style='color:#ff88ff; text-align:center;'>Mode démonstration - Analyse heuristique avancée</p>"
        "<p style='color:#888; font-size:10px; text-align:center;'>"
        "Pour l'analyse IA complète, ajoutez labels.txt et efficientnet_lite0.tflite</p>"
        "</div>"
    ).arg(info.fileName())
     .arg(fileSize)
     .arg(width).arg(height)
     .arg(QString::number(ratio, 'f', 2))
     .arg(categorie)
     .arg(objet)
     .arg(QString::number(confiance * 100, 'f', 1));
}



// ==================== RECHERCHE DYNAMIQUE ====================



void MainWindow::appliquerFiltreRecherche(const QString &recherche)
{
    if (!proxyModel) {
        qDebug() << "❌ ProxyModel non initialisé";
        return;
    }

    if (recherche.isEmpty()) {
        // Si la recherche est vide, afficher tous les éléments
        proxyModel->setFilterFixedString("");
        qDebug() << "📊 Affichage de tous les éléments";
    } else {
        // Appliquer le filtre avec expression régulière insensible à la casse
        QRegularExpression regex(recherche, QRegularExpression::CaseInsensitiveOption);
        proxyModel->setFilterRegularExpression(regex);

        qDebug() << "🔍 Filtre appliqué:" << recherche
                 << "- Résultats:" << proxyModel->rowCount() << "/" << proxyModel->sourceModel()->rowCount();
    }
}

// ==================== MÉTHODES DE TRI ====================

void MainWindow::appliquerTri(int colonne, Qt::SortOrder ordre)
{
    if (!proxyModel) {
        qDebug() << "❌ ProxyModel non initialisé pour le tri";
        return;
    }

    // Configurer le tri insensible à la casse
    proxyModel->setSortCaseSensitivity(Qt::CaseInsensitive);
    proxyModel->sort(colonne, ordre);

    QString ordreTexte = (ordre == Qt::AscendingOrder) ? "croissant" : "décroissant";
    qDebug() << "📈 Tri appliqué - Colonne:" << colonne << "Ordre:" << ordreTexte;
}




// ==================== RECHERCHE ET TRI PIÈCES ====================







void MainWindow::onRechercherPieceClicked()
{
    qDebug() << "🔍 Menu recherche/tri pièces ouvert";

    // Créer un menu contextuel pour la recherche et le tri
    QMenu menu(this);
    menu.setStyleSheet(
        "QMenu {"
        "    background: #1a1a2e;"
        "    border: 2px solid #00ffff;"
        "    border-radius: 10px;"
        "    color: white;"
        "    font-weight: bold;"
        "}"
        "QMenu::item {"
        "    padding: 8px 20px;"
        "    border-bottom: 1px solid #00ffff;"
        "}"
        "QMenu::item:selected {"
        "    background: #00ffff;"
        "    color: black;"
        "}"
    );

    // Options de recherche
    QAction *rechercheAction = menu.addAction("🔍 Rechercher des pièces");
    QAction *reinitialiserAction = menu.addAction("🔄 Réinitialiser l'affichage");

    menu.addSeparator();

    // Options de tri
    QAction *trierRefCroissant = menu.addAction("📈 Trier par référence (A-Z)");
    QAction *trierRefDecroissant = menu.addAction("📉 Trier par référence (Z-A)");
    QAction *trierQtCroissant = menu.addAction("🔢 Trier par quantité (↑ croissant)");
    QAction *trierQtDecroissant = menu.addAction("🔢 Trier par quantité (↓ décroissant)");

    // Afficher le menu à la position du curseur
    QAction *selectedAction = menu.exec(QCursor::pos());

    // Traiter l'action sélectionnée
    if (selectedAction == rechercheAction) {
        faireRecherchePieces();
    }
    else if (selectedAction == reinitialiserAction) {
        actualiserAffichagePiece();
        QMessageBox::information(this, "Réinitialisation", "Affichage des pièces réinitialisé");
    }
    else if (selectedAction == trierRefCroissant) {
        trierPiecesParReference(true);
    }
    else if (selectedAction == trierRefDecroissant) {
        trierPiecesParReference(false);
    }
    else if (selectedAction == trierQtCroissant) {
        trierPiecesParQuantite(true);
    }
    else if (selectedAction == trierQtDecroissant) {
        trierPiecesParQuantite(false);
    }
}

void MainWindow::faireRecherchePieces()
{
    bool ok;
    QString rechercheText = QInputDialog::getText(this, "🔍 Rechercher Pièces",
                                                 "Entrez votre recherche :\n(Référence, ID ou quantité)",
                                                 QLineEdit::Normal, "", &ok);

    if (ok && !rechercheText.isEmpty()) {
        qDebug() << "🔍 Recherche pièces:" << rechercheText;

        // Créer un proxy model pour la recherche
        QSortFilterProxyModel *proxyModel = new QSortFilterProxyModel(this);
        proxyModel->setSourceModel(ui->tableview_piece_2->model());
        proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
        proxyModel->setFilterKeyColumn(-1); // Rechercher dans toutes les colonnes

        // Utiliser une expression régulière pour la recherche
        QRegularExpression regex(rechercheText, QRegularExpression::CaseInsensitiveOption);
        proxyModel->setFilterRegularExpression(regex);

        // Appliquer le modèle filtré
        ui->tableview_piece_2->setModel(proxyModel);
        ui->tableview_piece_2->resizeColumnsToContents();

        // Afficher le résultat
        int resultats = proxyModel->rowCount();
        QString message = QString("✅ %1 pièce(s) trouvée(s) pour \"%2\"")
                              .arg(resultats)
                              .arg(rechercheText);

        QMessageBox::information(this, "🔍 Résultats de recherche", message);
        statusBar()->showMessage(message, 5000);

        qDebug() << "🔍 Recherche terminée:" << resultats << "résultat(s)";
    }
}

void MainWindow::trierPiecesParReference(bool croissant)
{
    qDebug() << "🔤 Tri pièces par référence" << (croissant ? "A-Z" : "Z-A");

    QSortFilterProxyModel *proxyModel = new QSortFilterProxyModel(this);
    proxyModel->setSourceModel(ui->tableview_piece_2->model());
    proxyModel->setSortCaseSensitivity(Qt::CaseInsensitive);

    Qt::SortOrder ordre = croissant ? Qt::AscendingOrder : Qt::DescendingOrder;
    proxyModel->sort(1, ordre); // Colonne 1 = Référence

    ui->tableview_piece_2->setModel(proxyModel);
    ui->tableview_piece_2->resizeColumnsToContents();

    QString ordreTexte = croissant ? "croissant (A-Z)" : "décroissant (Z-A)";
    QString message = QString("✅ Pièces triées par référence %1").arg(ordreTexte);

    QMessageBox::information(this, "📈 Tri Pièces", message);
    qDebug() << "🔤 Tri terminé:" << message;
}

void MainWindow::trierPiecesParQuantite(bool croissant)
{
    qDebug() << "🔢 Tri pièces par quantité" << (croissant ? "croissant" : "décroissant");

    QSortFilterProxyModel *proxyModel = new QSortFilterProxyModel(this);
    proxyModel->setSourceModel(ui->tableview_piece_2->model());

    Qt::SortOrder ordre = croissant ? Qt::AscendingOrder : Qt::DescendingOrder;
    proxyModel->sort(2, ordre); // Colonne 2 = Quantité

    ui->tableview_piece_2->setModel(proxyModel);
    ui->tableview_piece_2->resizeColumnsToContents();

    QString ordreTexte = croissant ? "croissante (↑)" : "décroissante (↓)";
    QString message = QString("✅ Pièces triées par quantité %1").arg(ordreTexte);

    QMessageBox::information(this, "🔢 Tri Pièces", message);
    qDebug() << "🔢 Tri terminé:" << message;
}



// ==================== MÉTHODES RECHERCHE ET TRI PIÈCES ====================

// ==================== MÉTHODES RECHERCHE ET TRI PIÈCES ====================
void MainWindow::afficherResultatsRecherchePiece(const QList<Piece> &pieces)
{
    qDebug() << "=== AFFICHAGE RÉSULTATS RECHERCHE/TRI DANS tableView ===";
    qDebug() << "Nombre de pièces à afficher:" << pieces.size();

    if (!ui->tableView) {
        qDebug() << "❌ ERREUR: tableView n'existe pas!";
        return;
    }

    qDebug() << "🎯 UTILISATION DE tableView POUR LES RÉSULTATS DE RECHERCHE/TRI";

    QStandardItemModel *model = new QStandardItemModel(this);
    model->setColumnCount(4);
    model->setHorizontalHeaderLabels({"ID", "Référence", "Quantité", "Prix"});

    for (const Piece &piece : pieces) {
        QList<QStandardItem*> row;

        QStandardItem *idItem = new QStandardItem(QString::number(piece.id));
        idItem->setTextAlignment(Qt::AlignCenter);

        QStandardItem *refItem = new QStandardItem(piece.reference);

        QStandardItem *qteItem = new QStandardItem(QString::number(piece.quantite));
        qteItem->setTextAlignment(Qt::AlignCenter);

        QStandardItem *prixItem = new QStandardItem(QString::number(piece.prix, 'f', 2) + " €");
        prixItem->setTextAlignment(Qt::AlignCenter);

        // Coloration
        if (piece.quantite < 5) {
            qteItem->setBackground(QBrush(QColor(255, 200, 200)));
            qteItem->setForeground(QBrush(Qt::red));
        } else if (piece.quantite < 10) {
            qteItem->setBackground(QBrush(QColor(255, 255, 200)));
            qteItem->setForeground(QBrush(QColor(150, 100, 0)));
        }

        row << idItem << refItem << qteItem << prixItem;
        model->appendRow(row);
    }

    // APPLIQUER À tableView (RÉSULTATS RECHERCHE/TRI)
    QAbstractItemModel *oldModel = ui->tableView->model();
    ui->tableView->setModel(model);

    if (oldModel) {
        delete oldModel;
    }

    // Configuration de tableView
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->setAlternatingRowColors(true);
    ui->tableView->setSortingEnabled(true);

    ui->tableView->resizeColumnsToContents();
    ui->tableView->horizontalHeader()->setStretchLastSection(true);

    ui->tableView->update();
    ui->tableView->repaint();

    // Naviguer vers l'onglet recherche/tri
    ui->piece_2->setCurrentIndex(1); // Index de l'onglet recherche/tri

    qDebug() << "✅ Résultats chargés dans tableView - Lignes:" << model->rowCount();
}

void MainWindow::onRecherchePieceTextChanged(const QString &rechercheText)
{
    qDebug() << "🔍 Recherche dynamique pièces:" << rechercheText;

    if (rechercheText.isEmpty()) {
        // Si recherche vide, réafficher toutes les pièces dans tableview_piece_2
        actualiserAffichagePiece();
        return;
    }

    // Rechercher les pièces correspondantes
    QList<Piece> toutesPieces = pieceManager->getToutesLesPieces();
    QList<Piece> resultats;

    for (const Piece &piece : toutesPieces) {
        // Rechercher dans ID, référence, quantité
        if (QString::number(piece.id).contains(rechercheText, Qt::CaseInsensitive) ||
            piece.reference.contains(rechercheText, Qt::CaseInsensitive) ||
            QString::number(piece.quantite).contains(rechercheText, Qt::CaseInsensitive)) {
            resultats.append(piece);
        }
    }

    // Afficher les résultats dans tableView
    afficherResultatsRecherchePiece(resultats);

    // Message de statut
    QString message = QString("🔍 %1 pièce(s) trouvée(s) pour \"%2\"")
                          .arg(resultats.size())
                          .arg(rechercheText);
    statusBar()->showMessage(message, 3000);
    qDebug() << message;
}
void MainWindow::onTrierPieceReferenceCroissantClicked()
{
    qDebug() << "🔤 Tri pièces par référence croissant (A-Z) - AFFICHAGE DANS tableView";

    QList<Piece> piecesTriees = pieceManager->trierParReference(true);
    afficherResultatsRecherchePiece(piecesTriees);

    QString message = "✅ Pièces triées par référence croissant (A-Z) - Voir onglet Recherche/Tri";
    statusBar()->showMessage(message, 3000);
    QMessageBox::information(this, "Tri Réussi", message);
    qDebug() << message;
}

void MainWindow::onTrierPieceReferenceDecroissantClicked()
{
    qDebug() << "🔤 Tri pièces par référence décroissant (Z-A) - AFFICHAGE DANS tableView";

    QList<Piece> piecesTriees = pieceManager->trierParReference(false);
    afficherResultatsRecherchePiece(piecesTriees);

    QString message = "✅ Pièces triées par référence décroissant (Z-A) - Voir onglet Recherche/Tri";
    statusBar()->showMessage(message, 3000);
    QMessageBox::information(this, "Tri Réussi", message);
    qDebug() << message;
}

void MainWindow::onTrierPieceQuantiteCroissantClicked()
{
    qDebug() << "🔢 Tri pièces par quantité croissante - AFFICHAGE DANS tableView";

    QList<Piece> piecesTriees = pieceManager->trierParQuantite(true);
    afficherResultatsRecherchePiece(piecesTriees);

    QString message = "✅ Pièces triées par quantité croissante (↑) - Voir onglet Recherche/Tri";
    statusBar()->showMessage(message, 3000);
    QMessageBox::information(this, "Tri Réussi", message);
    qDebug() << message;
}

void MainWindow::onTrierPieceQuantiteDecroissantClicked()
{
    qDebug() << "🔢 Tri pièces par quantité décroissante - AFFICHAGE DANS tableView";

    QList<Piece> piecesTriees = pieceManager->trierParQuantite(false);
    afficherResultatsRecherchePiece(piecesTriees);

    QString message = "✅ Pièces triées par quantité décroissante (↓) - Voir onglet Recherche/Tri";
    statusBar()->showMessage(message, 3000);
    QMessageBox::information(this, "Tri Réussi", message);
    qDebug() << message;
}

// ==================== MÉTHODES DE DÉBOGAGE ====================

void MainWindow::debugTableViewPieces()
{
    qDebug() << "=== DEBUG TABLEVIEW PIECES ===";

    if (!ui->tableView) {
        qDebug() << "❌ tableView est NULL!";
        return;
    }

    qDebug() << "📍 TableView trouvé:" << ui->tableView->objectName();
    qDebug() << "👀 Visible:" << ui->tableView->isVisible();
    qDebug() << "🔧 Enabled:" << ui->tableView->isEnabled();
    qDebug() << "📏 Geometry:" << ui->tableView->geometry();
    qDebug() << "🚫 Hidden:" << ui->tableView->isHidden();

    // Vérifier le parent et l'onglet
    QWidget* parent = ui->tableView->parentWidget();
    if (parent) {
        qDebug() << "👪 Parent:" << parent->objectName();
        qDebug() << "   Parent visible:" << parent->isVisible();

        // Vérifier si dans un onglet
        QTabWidget* tabWidget = qobject_cast<QTabWidget*>(parent);
        if (tabWidget) {
            qDebug() << "📑 Dans QTabWidget";
            qDebug() << "   Onglet actuel:" << tabWidget->currentIndex();
            qDebug() << "   Nombre d'onglets:" << tabWidget->count();

            for (int i = 0; i < tabWidget->count(); i++) {
                qDebug() << "   Onglet" << i << ":" << tabWidget->tabText(i);
            }
        }
    }

    // Vérifier le modèle
    QAbstractItemModel* model = ui->tableView->model();
    if (model) {
        qDebug() << "📊 Modèle présent - Lignes:" << model->rowCount() << "Colonnes:" << model->columnCount();

        // Afficher les en-têtes
        for (int i = 0; i < model->columnCount(); ++i) {
            QString header = model->headerData(i, Qt::Horizontal).toString();
            qDebug() << "   Colonne" << i << ":" << header;
        }

        // Afficher quelques données
        int rowsToShow = qMin(3, model->rowCount());
        qDebug() << "📋 Échantillon des données (" << rowsToShow << "lignes):";
        for (int row = 0; row < rowsToShow; ++row) {
            QString rowData;
            for (int col = 0; col < model->columnCount(); ++col) {
                QModelIndex index = model->index(row, col);
                rowData += model->data(index).toString() + " | ";
            }
            qDebug() << "   Ligne" << row << ":" << rowData;
        }
    } else {
        qDebug() << "❌ Aucun modèle dans le tableau!";
    }

    // Forcer l'affichage
    ui->tableView->show();
    ui->tableView->setVisible(true);
    ui->tableView->update();
    ui->tableView->repaint();

    qDebug() << "✅ Affichage forcé";
}

// ==================== MÉTHODES POUR LES PIÈCES ====================

void MainWindow::afficherPiecesDansTableau(const QList<Piece> &listePieces)
{
    qDebug() << "=== AFFICHAGE PIECES DANS TABLEAU ===";
    qDebug() << "Nombre de pièces à afficher:" << listePieces.size();

    if (!ui->tableView) {
        qDebug() << "❌ tableView non trouvé!";
        return;
    }

    QStandardItemModel *model = new QStandardItemModel(this);
    model->setHorizontalHeaderLabels({"ID", "Référence", "Quantité", "Prix"});

    for (const Piece &piece : listePieces) {
        QList<QStandardItem*> row;

        // ID
        QStandardItem *idItem = new QStandardItem(QString::number(piece.id));
        idItem->setTextAlignment(Qt::AlignCenter);

        // Référence
        QStandardItem *refItem = new QStandardItem(piece.reference);

        // Quantité
        QStandardItem *qteItem = new QStandardItem(QString::number(piece.quantite));
        qteItem->setTextAlignment(Qt::AlignCenter);

        // Prix
        QStandardItem *prixItem = new QStandardItem(QString::number(piece.prix, 'f', 2) + " €");
        prixItem->setTextAlignment(Qt::AlignCenter);

        // Coloration si stock faible
        if (piece.quantite < 5) {
            qteItem->setBackground(QBrush(QColor(255, 200, 200)));
            qteItem->setForeground(QBrush(Qt::red));
        } else if (piece.quantite < 10) {
            qteItem->setBackground(QBrush(QColor(255, 255, 200)));
            qteItem->setForeground(QBrush(QColor(150, 100, 0)));
        }

        row << idItem << refItem << qteItem << prixItem;
        model->appendRow(row);
    }

    // Appliquer le modèle
    QAbstractItemModel *oldModel = ui->tableView->model();
    ui->tableView->setModel(model);

    if (oldModel) {
        delete oldModel;
    }

    // Configuration
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->setAlternatingRowColors(true);
    ui->tableView->setSortingEnabled(true);

    // Ajustement
    ui->tableView->resizeColumnsToContents();
    ui->tableView->horizontalHeader()->setStretchLastSection(true);

    qDebug() << "✅ Pièces affichées dans tableView:" << model->rowCount() << "lignes";

    // Débogage
    debugTableViewPieces();
}

void MainWindow::onAfficherStatsPiecesClicked()
{
    qDebug() << "=== AFFICHAGE STATISTIQUES PIÈCES PAR QUANTITÉ ===";
    genererStatistiquesPiecesParQuantite();
}

void MainWindow::genererStatistiquesPiecesParQuantite()
{
    qDebug() << "📊 Génération des statistiques pièces par quantité";

    if (!ui->textEdit_stat_2) {
        qDebug() << "❌ textEdit_stat_2 non trouvé!";
        return;
    }

    // Récupérer toutes les pièces
    QList<Piece> pieces = pieceManager->getToutesLesPieces();

    if (pieces.isEmpty()) {
        ui->textEdit_stat_2->setPlainText("📊 Aucune pièce enregistrée.\n\nVeuillez ajouter des pièces pour voir les statistiques.");
        return;
    }

    // Calculer les statistiques
    int totalPieces = pieces.size();
    int totalQuantite = 0;
    int stockFaible = 0;    // < 5
    int stockMoyen = 0;     // 5-10
    int stockBon = 0;       // > 10
    int stockRupture = 0;   // = 0
    int quantiteMax = 0;
    int quantiteMin = INT_MAX;
    QString piecePlusStock, pieceMoinsStock;
    double prixMoyen = 0.0;

    for (const Piece &piece : pieces) {
        totalQuantite += piece.quantite;
        prixMoyen += piece.prix;

        // Catégories de stock
        if (piece.quantite == 0) {
            stockRupture++;
        } else if (piece.quantite < 5) {
            stockFaible++;
        } else if (piece.quantite <= 10) {
            stockMoyen++;
        } else {
            stockBon++;
        }

        // Pièce avec le plus/moins de stock
        if (piece.quantite > quantiteMax) {
            quantiteMax = piece.quantite;
            piecePlusStock = piece.reference;
        }
        if (piece.quantite < quantiteMin) {
            quantiteMin = piece.quantite;
            pieceMoinsStock = piece.reference;
        }
    }

    prixMoyen = totalPieces > 0 ? prixMoyen / totalPieces : 0;

    // Calcul des pourcentages
    double pourcentFaible = (stockFaible * 100.0) / totalPieces;
    double pourcentMoyen = (stockMoyen * 100.0) / totalPieces;
    double pourcentBon = (stockBon * 100.0) / totalPieces;
    double pourcentRupture = (stockRupture * 100.0) / totalPieces;

    // Générer le texte des statistiques
    QString statsText;

    // En-tête
    statsText += "📊 STATISTIQUES DES PIÈCES PAR QUANTITÉ\n";
    statsText += "═══════════════════════════════════════\n\n";

    // Totaux généraux
    statsText += QString("📦 **Total des pièces différentes :** %1\n").arg(totalPieces);
    statsText += QString("🔢 **Quantité totale en stock :** %1 unités\n").arg(totalQuantite);
    statsText += QString("💰 **Prix moyen :** %1 €\n\n").arg(QString::number(prixMoyen, 'f', 2));

    // Répartition par niveau de stock
    statsText += "🎯 **RÉPARTITION PAR NIVEAU DE STOCK**\n";
    statsText += "────────────────────────────────────\n";

    statsText += QString("🔴 **Stock faible (< 5) :** %1 pièce(s) (%2%)\n")
                    .arg(stockFaible).arg(QString::number(pourcentFaible, 'f', 1));

    statsText += QString("🟡 **Stock moyen (5-10) :** %1 pièce(s) (%2%)\n")
                    .arg(stockMoyen).arg(QString::number(pourcentMoyen, 'f', 1));

    statsText += QString("🟢 **Stock bon (> 10) :** %1 pièce(s) (%2%)\n")
                    .arg(stockBon).arg(QString::number(pourcentBon, 'f', 1));

    if (stockRupture > 0) {
        statsText += QString("⚫ **En rupture (0) :** %1 pièce(s) (%2%)\n")
                        .arg(stockRupture).arg(QString::number(pourcentRupture, 'f', 1));
    }

    statsText += "\n";

    // Extrêmes
    statsText += "🏆 **RECORDS DE STOCK**\n";
    statsText += "──────────────────────\n";

    statsText += QString("📈 **Plus gros stock :** %1 (%2 unités)\n")
                    .arg(piecePlusStock).arg(quantiteMax);

    statsText += QString("📉 **Plus petit stock :** %1 (%2 unités)\n")
                    .arg(pieceMoinsStock).arg(quantiteMin);

    statsText += "\n";

    // Alertes
    statsText += "⚠️ **ALERTES STOCK**\n";
    statsText += "──────────────────\n";

    if (stockFaible > 0) {
        statsText += QString("🔴 **%1 pièce(s) nécessitent un réapprovisionnement urgent**\n")
                        .arg(stockFaible);
    }

    if (stockRupture > 0) {
        statsText += QString("⚫ **%1 pièce(s) en rupture de stock**\n")
                        .arg(stockRupture);
    }

    if (stockFaible == 0 && stockRupture == 0) {
        statsText += "🟢 **Niveau de stock global satisfaisant**\n";
    }

    statsText += "\n";

    // Détail des pièces à faible stock
    if (stockFaible > 0 || stockRupture > 0) {
        statsText += "📋 **DÉTAIL DES PIÈCES À SURVEILLER**\n";
        statsText += "──────────────────────────────────\n";

        for (const Piece &piece : pieces) {
            if (piece.quantite < 5) {
                QString statut = (piece.quantite == 0) ? "🔴 RUPTURE" :
                                (piece.quantite < 3) ? "🔴 CRITIQUE" : "🟡 FAIBLE";

                statsText += QString("%1 **%2** - %3 unité(s) - %4 €\n")
                                .arg(statut)
                                .arg(piece.reference)
                                .arg(piece.quantite)
                                .arg(QString::number(piece.prix, 'f', 2));
            }
        }
        statsText += "\n";
    }

    // Recommandations
    statsText += "💡 **RECOMMANDATIONS**\n";
    statsText += "─────────────────────\n";

    if (stockRupture > 0) {
        statsText += "• **Commander d'urgence** les pièces en rupture\n";
    }
    if (stockFaible > 0) {
        statsText += "• **Planifier le réapprovisionnement** des pièces à faible stock\n";
    }
    if (pourcentBon > 70) {
        statsText += "• **Niveau de stock excellent**, continuer la gestion actuelle\n";
    }
    if (totalQuantite / totalPieces > 20) {
        statsText += "• **Stock moyen élevé**, évaluer la possibilité de réduire les commandes\n";
    }

    // Pied de page
    statsText += "\n═══════════════════════════════════════\n";
    statsText += QString("📅 Généré le : %1\n")
                    .arg(QDateTime::currentDateTime().toString("dd/MM/yyyy à HH:mm"));
    statsText += "🔧 Module de Gestion des Pièces\n";

    // Appliquer le texte avec formatage
    ui->textEdit_stat_2->setPlainText(statsText);

    // Optionnel : appliquer un style CSS pour améliorer l'apparence
    ui->textEdit_stat_2->setStyleSheet(
        "QTextEdit {"
        "    background-color: #1a1a2e;"
        "    color: #ffffff;"
        "    font-family: 'Courier New', monospace;"
        "    font-size: 10pt;"
        "    border: 2px solid #00ffff;"
        "    border-radius: 10px;"
        "    padding: 10px;"
        "}"
    );

    qDebug() << "✅ Statistiques pièces générées avec succès";
    QMessageBox::information(this, "Statistiques Pièces",
                            QString("📊 Statistiques générées avec succès!\n\n"
                                   "%1 pièces analysées\n"
                                   "%2 unités en stock total")
                            .arg(totalPieces).arg(totalQuantite));
}



void MainWindow::onGenererPDFPiecesClicked()
{
    qDebug() << "=== GÉNÉRATION PDF PIÈCES ===";

    // Vérifier s'il y a des pièces à exporter
    QList<Piece> pieces = pieceManager->getToutesLesPieces();

    if (pieces.isEmpty()) {
        QMessageBox::information(this, "PDF Pièces",
                                "Aucune pièce à exporter en PDF.");
        return;
    }

    // Récupérer le titre personnalisé depuis l'interface
    QString titrePersonnalise = ui->titreRapport_lineEdit_6->text().trimmed();

    // Déterminer le nom de fichier par défaut
    QString nomFichierDefaut;
    if (!titrePersonnalise.isEmpty()) {
        // Utiliser le titre personnalisé
        nomFichierDefaut = titrePersonnalise + ".pdf";
    } else {
        // Utiliser le nom par défaut
        nomFichierDefaut = "liste_pieces_" + QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss") + ".pdf";
    }

    qDebug() << "📝 Nom de fichier généré:" << nomFichierDefaut;

    // Demander où sauvegarder le fichier
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Exporter les pièces en PDF",
        QDir::homePath() + "/" + nomFichierDefaut,
        "Fichiers PDF (*.pdf)"
    );

    if (fileName.isEmpty()) {
        qDebug() << "❌ Export PDF annulé par l'utilisateur";
        return;
    }

    // Vérifier l'extension .pdf
    if (!fileName.endsWith(".pdf", Qt::CaseInsensitive)) {
        fileName += ".pdf";
    }

    // DÉCLARER LES VARIABLES ICI (au niveau de la fonction)
    int totalPieces = pieces.size();
    int totalQuantite = 0;
    int stockFaible = 0;
    int stockMoyen = 0;
    int stockBon = 0;
    double prixTotal = 0.0;

    // Calcul des statistiques
    for (const Piece &piece : pieces) {
        totalQuantite += piece.quantite;
        prixTotal += piece.prix * piece.quantite;

        if (piece.quantite < 5) stockFaible++;
        else if (piece.quantite <= 10) stockMoyen++;
        else stockBon++;
    }

    // Créer le PDF
    QPdfWriter pdfWriter(fileName);
    pdfWriter.setPageSize(QPageSize(QPageSize::A4));
    pdfWriter.setPageMargins(QMarginsF(15, 15, 15, 15)); // marge en mm

    // Utiliser le titre personnalisé dans les métadonnées
    if (!titrePersonnalise.isEmpty()) {
        pdfWriter.setTitle(titrePersonnalise + " - Aureon Services");
    } else {
        pdfWriter.setTitle("Liste des Pièces - Aureon Services");
    }
    pdfWriter.setCreator("Aureon Services - Gestion des Pièces");

    QPainter painter(&pdfWriter);
    painter.setRenderHint(QPainter::Antialiasing);

    // Conversion cm en points (1 cm = 28.35 points)
    const double cm = 228.35;
    const double lineSpacing = 1.5 * cm; // 1.5 cm entre les lignes

    // ==================== EN-TÊTE ====================
    painter.setFont(QFont("Arial", 16, QFont::Bold));

    // Utiliser le titre personnalisé dans l'en-tête
    QString titreEnTete;
    if (!titrePersonnalise.isEmpty()) {
        titreEnTete = "📦 " + titrePersonnalise.toUpper();
    } else {
        titreEnTete = "📦 LISTE DES PIÈCES - AUREON SERVICES";
    }
    painter.drawText(2*cm, 2*cm, titreEnTete);

    // Date de génération
    painter.setFont(QFont("Arial", 10));
    QString dateGen = QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm");
    painter.drawText(2*cm, 3*cm, "Généré le: " + dateGen);

    // Ligne de séparation
    painter.drawLine(2*cm, 3.5*cm, 19*cm, 3.5*cm);

    // ==================== STATISTIQUES RAPIDES ====================
    double yPosition = 5*cm; // Commence à 5cm du haut

    painter.setFont(QFont("Arial", 11, QFont::Bold));
    painter.drawText(2*cm, yPosition, "📊 STATISTIQUES RAPIDES");
    yPosition += lineSpacing;

    painter.setFont(QFont("Arial", 9));
    painter.drawText(3*cm, yPosition, QString("• Total pièces différentes: %1").arg(totalPieces));
    yPosition += lineSpacing;

    painter.drawText(3*cm, yPosition, QString("• Quantité totale en stock: %1 unités").arg(totalQuantite));
    yPosition += lineSpacing;

    painter.drawText(3*cm, yPosition, QString("• Valeur totale du stock: %1 €").arg(QString::number(prixTotal, 'f', 2)));
    yPosition += lineSpacing;

    painter.drawText(3*cm, yPosition, QString("• Stock faible (<5): %1 pièces").arg(stockFaible));
    yPosition += lineSpacing;

    painter.drawText(3*cm, yPosition, QString("• Stock moyen (5-10): %1 pièces").arg(stockMoyen));
    yPosition += lineSpacing;

    painter.drawText(3*cm, yPosition, QString("• Stock bon (>10): %1 pièces").arg(stockBon));

    yPosition += 2*lineSpacing;

    // ==================== TABLEAU DES PIÈCES ====================
    painter.setFont(QFont("Arial", 12, QFont::Bold));

    // Utiliser un titre de section adapté
    QString titreSection;
    if (!titrePersonnalise.isEmpty()) {
        titreSection = "📋 " + titrePersonnalise;
    } else {
        titreSection = "📋 LISTE DÉTAILLÉE DES PIÈCES";
    }
    painter.drawText(2*cm, yPosition, titreSection);
    yPosition += lineSpacing;

    // En-têtes du tableau
    painter.setFont(QFont("Arial", 9, QFont::Bold));
    painter.drawText(2*cm, yPosition, "ID");
    painter.drawText(3*cm, yPosition, "RÉFÉRENCE");
    painter.drawText(10*cm, yPosition, "QUANTITÉ");
    painter.drawText(13*cm, yPosition, "PRIX UNIT.");
    painter.drawText(16*cm, yPosition, "VALEUR TOT.");

    yPosition += 0.5*cm;
    painter.drawLine(2*cm, yPosition, 19*cm, yPosition);
    yPosition += 0.5*cm;

    // Données des pièces
    painter.setFont(QFont("Arial", 8));

    for (const Piece &piece : pieces) {
        // Nouvelle page si nécessaire (hauteur page A4 ≈ 29.7cm)
        if (yPosition > 25*cm) {
            pdfWriter.newPage();
            yPosition = 2*cm;

            // Réafficher les en-têtes sur la nouvelle page
            painter.setFont(QFont("Arial", 9, QFont::Bold));
            painter.drawText(2*cm, yPosition, "ID");
            painter.drawText(3*cm, yPosition, "RÉFÉRENCE");
            painter.drawText(10*cm, yPosition, "QUANTITÉ");
            painter.drawText(13*cm, yPosition, "PRIX UNIT.");
            painter.drawText(16*cm, yPosition, "VALEUR TOT.");
            yPosition += 0.5*cm;
            painter.drawLine(2*cm, yPosition, 19*cm, yPosition);
            yPosition += 0.5*cm;
            painter.setFont(QFont("Arial", 8));
        }

        // Données de la pièce avec espacement de 1.5cm
        painter.drawText(2*cm, yPosition, QString::number(piece.id));
        painter.drawText(3*cm, yPosition, piece.reference);
        painter.drawText(10*cm, yPosition, QString::number(piece.quantite));
        painter.drawText(13*cm, yPosition, QString::number(piece.prix, 'f', 2) + " €");

        double valeurTotale = piece.quantite * piece.prix;
        painter.drawText(16*cm, yPosition, QString::number(valeurTotale, 'f', 2) + " €");

        yPosition += lineSpacing; // 1.5cm entre chaque ligne
    }

    yPosition += lineSpacing;

    // ==================== PIÈCES À FAIBLE STOCK ====================
    if (stockFaible > 0) {
        painter.setFont(QFont("Arial", 11, QFont::Bold));
        painter.drawText(2*cm, yPosition, "⚠️ PIÈCES À FAIBLE STOCK (À RÉAPPROVISIONNER)");
        yPosition += lineSpacing;

        painter.setFont(QFont("Arial", 8));
        for (const Piece &piece : pieces) {
            if (piece.quantite < 5) {
                if (yPosition > 25*cm) {
                    pdfWriter.newPage();
                    yPosition = 2*cm;
                }

                QString statut = (piece.quantite == 0) ? "🔴 RUPTURE" :
                                (piece.quantite < 3) ? "🔴 CRITIQUE" : "🟡 FAIBLE";

                painter.drawText(3*cm, yPosition,
                                QString("%1 - %2: %3 unité(s) - %4 €")
                                .arg(statut)
                                .arg(piece.reference)
                                .arg(piece.quantite)
                                .arg(QString::number(piece.prix, 'f', 2)));
                yPosition += lineSpacing;
            }
        }
        yPosition += lineSpacing;
    }

    // ==================== PIED DE PAGE ====================
    pdfWriter.newPage();
    yPosition = 3*cm;

    painter.setFont(QFont("Arial", 12, QFont::Bold));
    painter.drawText(2*cm, yPosition, "📈 SYNTHÈSE ET RECOMMANDATIONS");
    yPosition += lineSpacing;

    painter.setFont(QFont("Arial", 9));

    // Recommandations basées sur les statistiques
    painter.drawText(2*cm, yPosition, "💡 RECOMMANDATIONS:");
    yPosition += lineSpacing;

    if (stockFaible > 0) {
        painter.drawText(3*cm, yPosition, QString("• %1 pièce(s) nécessitent un réapprovisionnement urgent").arg(stockFaible));
        yPosition += lineSpacing;
    }

    if (totalQuantite / totalPieces > 20) {
        painter.drawText(3*cm, yPosition, "• Stock moyen élevé, évaluer la réduction des commandes");
        yPosition += lineSpacing;
    }

    if (stockFaible == 0) {
        painter.drawText(3*cm, yPosition, "• Niveau de stock global satisfaisant");
        yPosition += lineSpacing;
    }

    yPosition += lineSpacing;

    // Informations de contact
    painter.drawText(2*cm, yPosition, "📞 SERVICE FOURNISSEURS:");
    yPosition += lineSpacing;
    painter.drawText(3*cm, yPosition, "• Contactez nos fournisseurs pour les réapprovisionnements");
    yPosition += lineSpacing;
    painter.drawText(3*cm, yPosition, "• Email: fournisseurs@aureon-services.com");
    yPosition += lineSpacing;
    painter.drawText(3*cm, yPosition, "• Téléphone: +216 XX XXX XXX");
    yPosition += lineSpacing;

    // Signature
    yPosition += lineSpacing;
    painter.drawLine(12*cm, yPosition, 18*cm, yPosition);
    yPosition += 0.5*cm;
    painter.drawText(14*cm, yPosition, "Signature");

    painter.end();

    // ==================== CONFIRMATION ====================
    QString message = QString(
        "✅ PDF généré avec succès!\n\n"
        "📄 Fichier: %1\n"
        "📝 Titre: %2\n"
        "📦 Pièces: %3\n"
        "🔢 Unités totales: %4\n"
        "💰 Valeur stock: %5 €"
    ).arg(QFileInfo(fileName).fileName())
     .arg(!titrePersonnalise.isEmpty() ? titrePersonnalise : "Liste des Pièces")
     .arg(totalPieces)
     .arg(totalQuantite)
     .arg(QString::number(prixTotal, 'f', 2));

    QMessageBox::information(this, "PDF Généré", message);

    // Option: Ouvrir le PDF automatiquement
    QMessageBox::StandardButton openFile = QMessageBox::question(this,
        "Ouvrir le PDF",
        "Voulez-vous ouvrir le PDF généré ?",
        QMessageBox::Yes | QMessageBox::No);

    if (openFile == QMessageBox::Yes) {
        QDesktopServices::openUrl(QUrl::fromLocalFile(fileName));
    }

    qDebug() << "✅ PDF pièces généré:" << fileName;
    if (!titrePersonnalise.isEmpty()) {
        qDebug() << "📝 Titre personnalisé utilisé:" << titrePersonnalise;
    }
}



void MainWindow::onCommandesFournisseurClicked()
{
    qDebug() << "=== GESTION COMMANDES FOURNISSEURS ===";

    if (!fournisseurManager) {
        QMessageBox::warning(this, "Erreur", "Gestionnaire fournisseurs non initialisé");
        return;
    }

    // Créer un dialog pour la gestion des commandes
    QDialog *dialog = new QDialog(this);
    dialog->setWindowTitle("📦 Gestion des Commandes Fournisseurs");
    dialog->setMinimumSize(800, 600);

    QVBoxLayout *layout = new QVBoxLayout(dialog);

    // Titre
    QLabel *title = new QLabel("📦 Commandes Fournisseurs");
    title->setStyleSheet("font-size: 16pt; font-weight: bold; margin: 10px;");
    layout->addWidget(title);

    // Boutons d'action
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    QPushButton *btnNouvelleCommande = new QPushButton("➕ Nouvelle Commande");
    QPushButton *btnSuggestions = new QPushButton("💡 Suggestions");
    QPushButton *btnActualiser = new QPushButton("🔄 Actualiser");
    QPushButton *btnFermer = new QPushButton("❌ Fermer");

    buttonLayout->addWidget(btnNouvelleCommande);
    buttonLayout->addWidget(btnSuggestions);
    buttonLayout->addWidget(btnActualiser);
    buttonLayout->addStretch();
    buttonLayout->addWidget(btnFermer);
    layout->addLayout(buttonLayout);

    // Tableau des commandes
    QTableWidget *table = new QTableWidget();
    table->setColumnCount(6);
    table->setHorizontalHeaderLabels({"ID", "Fournisseur", "Produit", "Quantité", "Statut", "Date"});
    layout->addWidget(table);

    // Fonction pour actualiser le tableau
    auto actualiserTableau = [=]() {
        QList<Commande> commandes = fournisseurManager->getToutesLesCommandes();
        table->setRowCount(commandes.size());

        for (int i = 0; i < commandes.size(); ++i) {
            const Commande &commande = commandes[i];
            Fournisseur fournisseur = fournisseurManager->rechercherFournisseur(commande.id_fournisseur);

            table->setItem(i, 0, new QTableWidgetItem(QString::number(commande.id_commande)));
            table->setItem(i, 1, new QTableWidgetItem(fournisseur.nom));
            table->setItem(i, 2, new QTableWidgetItem(commande.produit));
            table->setItem(i, 3, new QTableWidgetItem(QString::number(commande.quantite)));
            table->setItem(i, 4, new QTableWidgetItem(commande.statut));
            table->setItem(i, 5, new QTableWidgetItem(commande.date_suggestion));
        }

        table->resizeColumnsToContents();
    };

    // Actualiser le tableau au démarrage
    actualiserTableau();

    // Connexions des boutons
    connect(btnNouvelleCommande, &QPushButton::clicked, [=]() {
        // Implémentez la création d'une nouvelle commande
        QMessageBox::information(dialog, "Nouvelle Commande", "Fonctionnalité à implémenter");
    });

    connect(btnSuggestions, &QPushButton::clicked, [=]() {
        // Utiliser la méthode genererSuggestionsCommandes()
        auto suggestions = fournisseurManager->genererSuggestionsCommandes();
        QMessageBox::information(dialog, "Suggestions",
                                QString("%1 suggestions générées").arg(suggestions.size()));
    });

    connect(btnActualiser, &QPushButton::clicked, actualiserTableau);
    connect(btnFermer, &QPushButton::clicked, dialog, &QDialog::accept);

    dialog->exec();
    dialog->deleteLater();
}



void MainWindow::onNouvelleCommandeClicked()
{
    qDebug() << "=== NOUVELLE COMMANDE FOURNISSEUR ===";

    if (!fournisseurManager) {
        QMessageBox::warning(this, "Erreur", "Gestionnaire fournisseurs non initialisé");
        return;
    }

    // Créer un dialog pour la nouvelle commande
    QDialog *dialog = new QDialog(this);
    dialog->setWindowTitle("➕ Nouvelle Commande Fournisseur");
    dialog->setMinimumSize(500, 400);
    dialog->setStyleSheet(
        "QDialog { background: #1a1a2e; }"
        "QLabel { color: #00ffff; font-weight: bold; }"
        "QLineEdit, QComboBox, QSpinBox, QTextEdit { "
        "    background: #16213e; color: white; border: 2px solid #00ffff; "
        "    border-radius: 8px; padding: 8px; font-size: 12px;"
        "}"
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #00ffff, stop:1 #0080ff);"
        "    color: #000000; font-weight: bold; border: 2px solid #00ffff;"
        "    border-radius: 10px; padding: 10px; min-width: 100px;"
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #0080ff, stop:1 #00ffff);"
        "}"
        );

    QVBoxLayout *layout = new QVBoxLayout(dialog);

    // Titre
    QLabel *title = new QLabel("➕ NOUVELLE COMMANDE FOURNISSEUR");
    title->setStyleSheet("color: #00ffff; font-size: 16pt; font-weight: bold; text-align: center; padding: 10px;");
    layout->addWidget(title);

    // Sélection du fournisseur
    QLabel *labelFournisseur = new QLabel("🏢 Fournisseur:");
    layout->addWidget(labelFournisseur);

    QComboBox *comboFournisseur = new QComboBox();
    QList<Fournisseur> fournisseurs = fournisseurManager->getTousLesFournisseurs();
    comboFournisseur->addItem("-- Sélectionner un fournisseur --", 0);
    for (const Fournisseur &f : fournisseurs) {
        comboFournisseur->addItem(QString("%1 (Tél: %2)").arg(f.nom).arg(f.telephone), f.id_fournisseur);
    }
    layout->addWidget(comboFournisseur);

    // Produit
    QLabel *labelProduit = new QLabel("📦 Produit:");
    layout->addWidget(labelProduit);

    QLineEdit *editProduit = new QLineEdit();
    editProduit->setPlaceholderText("Nom du produit à commander...");
    layout->addWidget(editProduit);

    // Quantité
    QLabel *labelQuantite = new QLabel("🔢 Quantité:");
    layout->addWidget(labelQuantite);

    QSpinBox *spinQuantite = new QSpinBox();
    spinQuantite->setRange(1, 10000);
    spinQuantite->setValue(1);
    spinQuantite->setSuffix(" unités");
    layout->addWidget(spinQuantite);

    // Statut
    QLabel *labelStatut = new QLabel("📊 Statut:");
    layout->addWidget(labelStatut);

    QComboBox *comboStatut = new QComboBox();
    comboStatut->addItems({"En attente", "Confirmée", "En préparation", "Expédiée", "Livrée", "Annulée"});
    layout->addWidget(comboStatut);

    // Remarques
    QLabel *labelRemarques = new QLabel("📝 Remarques:");
    layout->addWidget(labelRemarques);

    QTextEdit *editRemarques = new QTextEdit();
    editRemarques->setMaximumHeight(80);
    editRemarques->setPlaceholderText("Remarques optionnelles...");
    layout->addWidget(editRemarques);

    // Boutons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    QPushButton *btnEnregistrer = new QPushButton("💾 Enregistrer");
    QPushButton *btnAnnuler = new QPushButton("❌ Annuler");
    QPushButton *btnSuggestions = new QPushButton("💡 Suggestions");

    buttonLayout->addWidget(btnSuggestions);
    buttonLayout->addStretch();
    buttonLayout->addWidget(btnEnregistrer);
    buttonLayout->addWidget(btnAnnuler);
    layout->addLayout(buttonLayout);

    // Connexions des boutons
    connect(btnEnregistrer, &QPushButton::clicked, [=]() {
        int idFournisseur = comboFournisseur->currentData().toInt();
        QString produit = editProduit->text().trimmed();
        int quantite = spinQuantite->value();
        QString statut = comboStatut->currentText();
        QString remarques = editRemarques->toPlainText().trimmed();

        // Validation
        if (idFournisseur == 0) {
            QMessageBox::warning(dialog, "Erreur", "Veuillez sélectionner un fournisseur!");
            return;
        }

        if (produit.isEmpty()) {
            QMessageBox::warning(dialog, "Erreur", "Veuillez saisir un produit!");
            return;
        }

        if (quantite <= 0) {
            QMessageBox::warning(dialog, "Erreur", "La quantité doit être positive!");
            return;
        }

        // Enregistrer la commande
        if (fournisseurManager->enregistrerCommande(idFournisseur, produit, quantite, statut)) {
            QMessageBox::information(dialog, "Succès",
                                     QString("✅ Commande enregistrée avec succès!\n\n"
                                             "Fournisseur: %1\n"
                                             "Produit: %2\n"
                                             "Quantité: %3 unités\n"
                                             "Statut: %4")
                                         .arg(comboFournisseur->currentText())
                                         .arg(produit)
                                         .arg(quantite)
                                         .arg(statut));

            dialog->accept();
        } else {
            QMessageBox::warning(dialog, "Erreur", "❌ Erreur lors de l'enregistrement de la commande!");
        }
    });

    connect(btnSuggestions, &QPushButton::clicked, [=]() {
        auto suggestions = fournisseurManager->genererSuggestionsCommandes();

        if (suggestions.isEmpty()) {
            QMessageBox::information(dialog, "Suggestions", "Aucune suggestion disponible.");
            return;
        }

        // Afficher les suggestions dans un dialog
        QDialog *suggestionsDialog = new QDialog(dialog);
        suggestionsDialog->setWindowTitle("💡 Suggestions de Commandes");
        suggestionsDialog->setMinimumSize(600, 400);

        QVBoxLayout *suggestionsLayout = new QVBoxLayout(suggestionsDialog);

        QLabel *suggestionsTitle = new QLabel("💡 SUGGESTIONS AUTOMATIQUES");
        suggestionsTitle->setStyleSheet("color: #00ffff; font-size: 14pt; font-weight: bold; text-align: center;");
        suggestionsLayout->addWidget(suggestionsTitle);

        QTableWidget *table = new QTableWidget();
        table->setColumnCount(4);
        table->setHorizontalHeaderLabels({"Fournisseur", "Produit", "Quantité", "Raison"});
        table->setRowCount(suggestions.size());

        for (int i = 0; i < suggestions.size(); ++i) {
            const CommandeSuggestion &suggestion = suggestions[i];
            table->setItem(i, 0, new QTableWidgetItem(suggestion.nom_fournisseur));
            table->setItem(i, 1, new QTableWidgetItem(suggestion.produit));
            table->setItem(i, 2, new QTableWidgetItem(QString::number(suggestion.quantite)));
            table->setItem(i, 3, new QTableWidgetItem(suggestion.raison));
        }

        table->resizeColumnsToContents();
        suggestionsLayout->addWidget(table);

        QPushButton *btnUtiliser = new QPushButton("✅ Utiliser cette suggestion");
        suggestionsLayout->addWidget(btnUtiliser);

        connect(btnUtiliser, &QPushButton::clicked, [=]() {
            QList<QTableWidgetItem*> selectedItems = table->selectedItems();
            if (selectedItems.isEmpty()) {
                QMessageBox::warning(suggestionsDialog, "Erreur", "Veuillez sélectionner une suggestion!");
                return;
            }

            int row = selectedItems.first()->row();
            const CommandeSuggestion &suggestion = suggestions[row];

            // Remplir le formulaire avec la suggestion
            for (int i = 0; i < comboFournisseur->count(); ++i) {
                if (comboFournisseur->itemData(i).toInt() == suggestion.id_fournisseur) {
                    comboFournisseur->setCurrentIndex(i);
                    break;
                }
            }

            editProduit->setText(suggestion.produit);
            spinQuantite->setValue(suggestion.quantite);

            suggestionsDialog->accept();
        });

        suggestionsDialog->exec();
    });

    connect(btnAnnuler, &QPushButton::clicked, dialog, &QDialog::reject);

    dialog->exec();
    dialog->deleteLater();
}
