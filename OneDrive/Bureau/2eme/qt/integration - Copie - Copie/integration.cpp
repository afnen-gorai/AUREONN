#include "integration.h"
#include "ui_client.h"  // Votre UI existante

// Inclure vos headers existants SANS les modifier
#include "client.h"
#include "employes.h"

#include <QDebug>
#include <QMessageBox>

Integration::Integration(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::client)  // Utilise votre client.ui existant
    , mainWindowModule(nullptr)  // Vous pouvez l'initialiser si nécessaire
{
    ui->setupUi(this);

    qDebug() << "=== INITIALISATION INTÉGRATION SANS MODIFICATIONS ===";

    // Cacher tous les onglets au début
    ui->client_2->setVisible(false);
    ui->employer_2->setVisible(false);
    ui->objet_2->setVisible(false);
    ui->piece_2->setVisible(false);
    ui->panne_2->setVisible(false);
    ui->fornisseur_2->setVisible(false);

    // CONNEXIONS DE NAVIGATION SEULEMENT
    connect(ui->client_3, &QPushButton::clicked, this, &Integration::onClientClicked);
    connect(ui->employer, &QPushButton::clicked, this, &Integration::onEmployeClicked);
    connect(ui->objet, &QPushButton::clicked, this, &Integration::onObjetClicked);
    connect(ui->piece, &QPushButton::clicked, this, &Integration::onPieceClicked);
    connect(ui->panne, &QPushButton::clicked, this, &Integration::onPanneClicked);
    connect(ui->fornisseur, &QPushButton::clicked, this, &Integration::onFournisseurClicked);

    // Connecter les signaux de vos modules existants
    connecterSignauxClients();
    connecterSignauxEmployes();

    // Afficher l'onglet client par défaut
    onClientClicked();

    qDebug() << "✅ Intégration créée sans modifier les fichiers existants";
}

Integration::~Integration()
{
    delete ui;
}

void Integration::connecterSignauxClients()
{
    qDebug() << "🔗 Connexion des signaux clients...";

    // Ces connexions utilisent vos méthodes existantes
    // Elles pointeront vers vos classes MainWindow existantes
    connect(ui->ajouter_2, &QPushButton::clicked, this, []() {
        qDebug() << "Bouton ajouter client cliqué - À connecter à votre code existant";
        // Ici vous connecterez à votre MainWindow::onAjouterClientClicked existant
    });

    connect(ui->searchBtn_2, &QPushButton::clicked, this, []() {
        qDebug() << "Bouton recherche client cliqué - À connecter à votre code existant";
        // Ici vous connecterez à votre MainWindow::onSearchClientClicked existant
    });

    // Ajouter les autres connexions de la même manière...
}

void Integration::connecterSignauxEmployes()
{
    qDebug() << "🔗 Connexion des signaux employés...";

    connect(ui->ajouter_employer_2, &QPushButton::clicked, this, []() {
        qDebug() << "Bouton ajouter employé cliqué - À connecter à votre code existant";
        // Ici vous connecterez à votre MainWindow::onAjouterEmployeClicked existant
    });

    // Ajouter les autres connexions...
}

// ==================== NAVIGATION UNIQUEMENT ====================

void Integration::onClientClicked()
{
    qDebug() << "📱 Navigation vers Clients (sans modifier l'existant)";

    // Cacher tous les onglets
    ui->client_2->setVisible(false);
    ui->employer_2->setVisible(false);
    ui->objet_2->setVisible(false);
    ui->piece_2->setVisible(false);
    ui->panne_2->setVisible(false);
    ui->fornisseur_2->setVisible(false);

    // Afficher l'onglet client
    ui->client_2->setVisible(true);
    ui->client_2->setCurrentIndex(0);

    // Votre code existant pour actualiser l'affichage continuera à fonctionner
}

void Integration::onEmployeClicked()
{
    qDebug() << "👥 Navigation vers Employés (sans modifier l'existant)";

    // Cacher tous les onglets
    ui->client_2->setVisible(false);
    ui->employer_2->setVisible(false);
    ui->objet_2->setVisible(false);
    ui->piece_2->setVisible(false);
    ui->panne_2->setVisible(false);
    ui->fornisseur_2->setVisible(false);

    // Afficher l'onglet employé
    ui->employer_2->setVisible(true);
    ui->employer_2->setCurrentIndex(0);

    // Votre code existant pour actualiser l'affichage continuera à fonctionner
}

void Integration::onObjetClicked()
{
    qDebug() << "🔧 Navigation vers Objets";

    // Cacher tous les onglets
    ui->client_2->setVisible(false);
    ui->employer_2->setVisible(false);
    ui->objet_2->setVisible(false);
    ui->piece_2->setVisible(false);
    ui->panne_2->setVisible(false);
    ui->fornisseur_2->setVisible(false);

    // Afficher l'onglet objet
    ui->objet_2->setVisible(true);
    ui->objet_2->setCurrentIndex(0);
}

void Integration::onPieceClicked()
{
    qDebug() << "⚙️ Navigation vers Pièces";

    // Cacher tous les onglets
    ui->client_2->setVisible(false);
    ui->employer_2->setVisible(false);
    ui->objet_2->setVisible(false);
    ui->piece_2->setVisible(false);
    ui->panne_2->setVisible(false);
    ui->fornisseur_2->setVisible(false);

    // Afficher l'onglet pièce
    ui->piece_2->setVisible(true);
    ui->piece_2->setCurrentIndex(0);
}

void Integration::onPanneClicked()
{
    qDebug() << "🚨 Navigation vers Pannes";

    // Cacher tous les onglets
    ui->client_2->setVisible(false);
    ui->employer_2->setVisible(false);
    ui->objet_2->setVisible(false);
    ui->piece_2->setVisible(false);
    ui->panne_2->setVisible(false);
    ui->fornisseur_2->setVisible(false);

    // Afficher l'onglet panne
    ui->panne_2->setVisible(true);
    ui->panne_2->setCurrentIndex(0);
}

void Integration::onFournisseurClicked()
{
    qDebug() << "🏭 Navigation vers Fournisseurs";

    // Cacher tous les onglets
    ui->client_2->setVisible(false);
    ui->employer_2->setVisible(false);
    ui->objet_2->setVisible(false);
    ui->piece_2->setVisible(false);
    ui->panne_2->setVisible(false);
    ui->fornisseur_2->setVisible(false);

    // Afficher l'onglet fournisseur
    ui->fornisseur_2->setVisible(true);
    ui->fornisseur_2->setCurrentIndex(0);
}
