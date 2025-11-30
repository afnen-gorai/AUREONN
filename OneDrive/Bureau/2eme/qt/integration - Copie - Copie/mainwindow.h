#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QProgressDialog>
#include <QDesktopServices>
#include <QShortcut>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include <QStringListModel>
#include <QMap>
#include <QDate>
#include <QTableView>
#include <QDialog>
#include <QTextEdit>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QPixmap>
#include <QGraphicsScene>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QTimer>
#include <QSqlDatabase>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QSqlQuery>
#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QComboBox>
#include <QLineEdit>
#include <QSpinBox>
#include <QTextEdit>
#include <QPushButton>
#include <QMessageBox>
#include <QTableWidget>
#include <QHeaderView>

// Inclusions des managers
#include "clientmanager.h"
#include "employesmanager.h"
#include "objetmanager.h"
#include "pannemanager.h"
#include "fournisseurmanager.h"
#include "piecemanager.h"

// Déclarations forward pour éviter les inclusions circulaires
class EmailManager;
class SMSManager;

// ==================== WIDGET GRAPHIQUE ====================
class CircleChartWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CircleChartWidget(QWidget *parent = nullptr);
    void setData(const QMap<QString, int> &data);
    void updateChart();

    void setDatabase(QSqlDatabase database);
protected:
    void paintEvent(QPaintEvent *event) override;
    void showEvent(QShowEvent *event) override;

private:
    QMap<QString, int> m_data;
    QMap<QString, QColor> m_colors;
};

namespace Ui {
class MainWindow;
}

// ==================== MAINWINDOW ====================
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    MainWindow(const QString &employeeName, const QString &employeeRole, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // ==================== NOUVELLES MÉTHODES ====================
    void onNouvelleCommandeClicked();
    void onGenererPDFPiecesClicked();
    void onAfficherStatsPiecesClicked();
    void onTrierPieceReferenceCroissantClicked();
    void onTrierPieceReferenceDecroissantClicked();
    void onTrierPieceQuantiteCroissantClicked();
    void onTrierPieceQuantiteDecroissantClicked();
    void onRecherchePieceTextChanged(const QString &text);
    void onRechercherPieceClicked();
    void onAnalyzeImageClicked();
    void afficherOngletAuthentification();
    void onDeconnexionClicked();

    // ==================== NAVIGATION ====================
    void onClientClicked();
    void onEmployeClicked();
    void onPanneClicked();
    void onPieceClicked();
    void onFornisseurClicked();
    void onObjetClicked();

    // ==================== CLIENTS ====================
    void on_ajouter_2_clicked();
    void on_searchBtn_2_clicked();
    void on_modifier_clicked();
    void on_suppbtn_2_clicked();
    void on_refreshbtn_2_clicked();
    void onGenererStatsClientsClicked();
    void onRechercherClientClicked();
    void onTrierClientIdCroissantClicked();
    void onTrierClientIdDecroissantClicked();
    void onTrierClientNomCroissantClicked();
    void onTrierClientNomDecroissantClicked();
    void onRechercheClientTextChanged(const QString &text);
    void onGenererPDFClientsClicked();
    void onSelectionnerDepuisTableau();
    void onGenererPDFEmployesClicked();

    // ==================== OBJETS ====================
    void onAjouterObjetClicked();
    void onSearchObjetClicked();
    void onModifierObjetClicked();
    void onSupprimerObjetClicked();
    void onRefreshObjetClicked();
    void onTableObjetClicked(const QModelIndex &index);
    void onRechercherObjetClicked();
    void onTrierTypeCroissantClicked();
    void onTrierTypeDecroissantClicked();
    void onReinitialiserRechercheClicked();
    void onActualiserStatsClicked();
    void onGenererPDFObjetClicked();
    void onGenererHistoriqueClicked();
    void onGenererQRCodeClicked();
    void onActualiserStatsObjetsClicked();

    // ==================== EMPLOYÉS ====================
    void onAjouterEmployeClicked();
    void onSearchEmployeClicked();
    void onModifierEmployeClicked();
    void onSupprimerEmployeClicked();
    void onRefreshEmployeClicked();
    void onRechercheEmployeTextChanged();
    void onTrierEmployeNomCroissant();
    void onTrierEmployeNomDecroissant();
    void onReinitialiserFiltresEmployes();
    void onAppliquerFiltresEmployes();
    void onActualiserStatsEmployesClicked();

    // ==================== PANNES ====================
    void onAjouterPanneClicked();
    void onRechercherPanneClicked();
    void onModifierPanneClicked();
    void onSupprimerPanneClicked();
    void onActualiserPanneClicked();
    void onRechercherObjetPanneClicked();
    void onTrierPanneClicked();
    void onActualiserStatsPannesClicked();
    void onGenererPDFPannesClicked();
    void onSuiviPanneItemClicked(QTreeWidgetItem *item, int column);
    void onChronoTimeout();
    void cacherNotification();

    // ==================== PIÈCES ====================
    void onAjouterPieceClicked();
    void onSearchPieceClicked();
    void onModifierPieceClicked();
    void onSupprimerPieceClicked();
    void onRefreshPieceClicked();

    // ==================== FOURNISSEURS ====================
    void onAjouterFournisseurClicked();
    void onModifierFournisseurClicked();
    void onSupprimerFournisseurClicked();
    void onRechercherFournisseurClicked();
    void onActualiserFournisseurClicked();
    void onExporterFournisseurPDFClicked();
    void onTrierFournisseurNomClicked();
    void onGenererStatsFournisseursClicked();
    void onStatsFournisseurClicked();
    void onCommandesFournisseurClicked();
    void onPDFFournisseurClicked();

    // ==================== COMMANDES ====================
    void onAjouterCommandeClicked();
    void onModifierCommandeClicked();
    void onSupprimerCommandeClicked();
    void onActualiserCommandesClicked();
    void onExporterCommandesPDFClicked();

    // ==================== EMAIL/SMS ====================
    void onEnvoyerEmailClicked();
    void onSelectionnerClientPourEmail();
    void onEnvoyerSMSClicked();
    void onSelectionnerClientPourSMS();
    void onConfigurerSendGridClicked();
    void configurerTwilioSMS();

    // ==================== CALENDRIER ====================
    void onAjouterEventClicked();
    void onDateSelectionChanged();
    void onDoubleClickEvent();

    // ==================== AUTHENTIFICATION ====================
    void on_pushButton_login_auth_clicked();
    void on_comboBox_currentIndexChanged(int index);

    // ==================== CHATBOT ====================
    void onChatbotClicked();

    // ==================== SLOTS AUTOMATIQUES ====================
    void on_pushButton_generer_clicked();
    void on_actualiserStats_pushButton_2_clicked();
    void on_pushButton_actualiser_stats_clicked();
    void on_pushButton_clicked();
    void on_pushButton_envoyer_email_2_clicked();
    void on_pushButton_selectionner_client_clicked();
    void on_pushButton_envoyer_sms_2_clicked();
    void on_pushButton_selectionne_sms_3_clicked();
    void on_pushButton_ajouter_event_clicked();
    void on_imprimer_2_clicked();

    // ==================== SLOTS MANAGERS ====================
    void onEmailSent(int emailId, int status);
    void onSmsSent(int smsId, int status);
    void onEmailEnvoye(const QString &destinataire, const QString &nomClient, bool succes, const QString &erreur);
    void onSMSEnvoye(const QString &numero, const QString &nomClient, bool succes, const QString &erreur);
    void onEnvoiEmailTermine(int succes, int echecs);
    void onEnvoiSMSTermine(int succes, int echecs);
    void onEnvoiTermine(int succes, int echecs);
    void onProgressionEnvoi(int current, int total);
    void onProgressionEnvoiSMS(int current, int total);
    void onTextChangeEmail();

    // ==================== RECHERCHE ET TRI ====================
    void onRechercheDynamiqueTextChanged(const QString &text);
    void onTrierNomCroissant();
    void onTrierNomDecroissant();
    void onAppliquerFiltres();
    void onReinitialiserFiltres();
    void onTrierParIdCroissantClicked();
    void onTrierParNomCroissantClicked();
    void onTrierParNomDecroissantClicked();
    void onTrierParIdDecroissantClicked();

    // ==================== STATISTIQUES ====================
    void onGenererStatsClicked();

private:
    // Nouvelles méthodes pour la connexion ODBC
    bool essayerConfigurationsODBCAlternatives();
    // ==================== MÉTHODES PRIVÉES ====================
    void initialiserManagers();
    void initialiserInterface();
    void initialiserBoutonDeconnexion();
    void connecterSignaux();
    void initialiserGraphiqueStats();
    void initialiserInterfaceMailing();
    void initialiserInterfaceSMS();
    void initialiserAutocompletion();
    void initialiserControlesSaisie();
    void initialiserControlesSaisieEmploye();
    void initialiserControlesSaisieObjet();
    void initialiserControlesSaisiePanne();
    void initialiserQRCodeSystem();
    void initialiserRechercheEtTri();
    void initialiserConfigurationSendGrid();
    void initialiserCalendrier();
    void initialiserNotificationPopup();
    void appliquerStyleModerne();
    void appliquerStylePanne();

    // ==================== MÉTHODES BASE DE DONNÉES ====================
    bool testConnection();
    bool connectToOracle();
    bool initDatabase();
    void initialiserModeSecours();
    void debugDatabaseConnection();

    // ==================== MÉTHODES AFFICHAGE ====================
    void actualiserAffichageClient();
    void actualiserAffichageEmploye();
    void actualiserAffichageObjet();
    void actualiserAffichagePanne();
    void actualiserAffichagePiece();
    void actualiserAffichageFournisseur();
    void actualiserSuiviPanne();
    void afficherClientsDansTableau(const QList<Client> &listeClients, QTableView *tableView);
    void afficherObjetsDansTableau(const QList<Objet> &listeObjets, QTableView *tableView);
    void afficherResultatsRecherchePanne(const QList<Panne> &resultats);
    void afficherQRCodeDansTableau(const QRCodeData &qrData);
    void actualiserTableauQRCode();
    void actualiserAffichageFiltre(const QList<Objet> &objetsAAfficher);
    void configurerApparenceTableaux();

    // ==================== MÉTHODES PIÈCES ====================
    void diagnostiquerTableauxPieces();
    void afficherResultatsRecherchePiece(const QList<Piece> &pieces);
    void debugTableViewPieces();
    void afficherPiecesDansTableau(const QList<Piece> &listePieces);
    void trierEtAfficherPiecesParReference(bool croissant);
    void trierEtAfficherPiecesParQuantite(bool croissant);
    void faireRecherchePieces();
    void trierPiecesParReference(bool croissant);
    void trierPiecesParQuantite(bool croissant);
    void appliquerFiltreRecherche(const QString &recherche);
    void appliquerTri(int colonne, Qt::SortOrder ordre);
    void genererStatistiquesPiecesParQuantite();

    // ==================== MÉTHODES ANALYSE IMAGE ====================
    QString analyserAvecTensorFlow(const QString &imagePath, const QString &labelsPath, const QString &modelPath);
    QString analyserImageIntelligente(const QString &filePath, const QPixmap &pixmap);
    QString analyserImageSimple(const QString &filePath, const QPixmap &pixmap);
    QString analyserDemoIntelligente(const QString &filePath, const QPixmap &pixmap);

    // ==================== MÉTHODES NETTOYAGE ====================
    void viderChampsAjoutClient();
    void viderChampsModificationClient();
    void viderChampsAjoutEmploye();
    void viderChampsModificationEmploye();
    void viderChampsAjoutObjet();
    void viderChampsModificationObjet();
    void viderChampsRechercheObjet();
    void viderChampsTriRecherche();
    void viderChampsAjoutPanne();
    void viderChampsModificationPanne();
    void viderChampsRecherchePanne();
    void viderChampsAjoutPiece();
    void viderChampsModificationPiece();
    void debugEmployesDansBase(QSqlDatabase &db, const QString& usernameRecherche);

    // ==================== MÉTHODES UTILITAIRES ====================
    QString genererHistoriqueObjet(const Objet &objet);
    void exporterHistoriquePDF(const QString &historique);
    void afficherHistoriqueObjet(const QString &historique);
    QString getPremiereLettre(const QString &texte);
    QString getDateActuelle();
    QString formaterNumeroTunisien(const QString &phone);
    QString nettoyerNomFichier(const QString& nom);
    void forcerAffichageEmployes();
    void debugEmployes();
    void diagnostiquerBaseDonnees();
    void logger(const QString &message, bool isError = false);
    void afficherMessage(const QString &titre, const QString &message, bool isError = false);
    void mettreAJourCompteurs();
    void showAuthTab();

    // ==================== MÉTHODES AUTHENTIFICATION ====================
    void appliquerControleAcces();
    void appliquerControleAccesParRole();
    void processManualAuth(const QString& username, const QString& role, const QString& password);
    bool authenticateUser(const QString& username, const QString& role, const QString& password);
    void afficherInfoUtilisateur();
    bool hasFullCalendarAccess() const;
    bool hasReparateurAccess() const;
    bool peutLireEvenements() const;
    bool peutModifierEvenements() const;
    bool peutSupprimerEvenements() const;
    void appliquerControleAccesCalendrier();

    // ==================== MÉTHODES CALENDRIER ====================
    void chargerEvents();
bool sauvegarderEvent(const QDate& date, const QString& event);
    void sauvegarderEventEnMemoire(const QDate& date, const QString& event);
    bool sauvegarderEventDansBaseDeDonnees(const QDate& date, const QString& event);
    void supprimerEvent(const QDate& date, const QString& event);
    bool chargerEventsDepuisBaseDeDonnees();
    void highlightEventDates();

    // ==================== MÉTHODES MESSAGES ====================
    void chargerMessagesPredefinis();
    void chargerMessagesSMSPredefinis();
    QString genererMessageReparation(const QString &nomClient, const QString &clientId);
    QString genererMessageMaintenance(const QString &nomClient, const QString &clientId);
    QString genererMessagePromotion(const QString &nomClient);
    QString genererMessageRappel(const QString &nomClient);
    QString genererSMSReparation(const QString &nomClient, const QString &clientId);
    QString genererSMSMaintenance(const QString &nomClient, const QString &clientId);
    QString genererSMSPromotion(const QString &nomClient);
    QString genererSMSRappel(const QString &nomClient);

    // ==================== MÉTHODES STATISTIQUES ====================
    void genererStatistiquesCRUD();
    void genererGraphiqueCirculaire(const QMap<QString, int>& stats, int total);
    void afficherStatistiquesTableau();
    void afficherResumeStatistiques();
    void afficherStatistiquesDansTextEdit();
    void afficherStatistiquesAnalogiquesCirculaire();
    void dessinerDiagrammeCirculaire(QGraphicsScene *scene, const QList<StatTypeObjet> &stats, const QRectF &zone);
    void afficherResumeStats(const QMap<QString, int>& stats, int total);
    void ajouterPourcentageAuCercle(QGraphicsScene *scene, double startAngle, double angle, double percentage,
                                    int diameter, int x, int y, const QColor& segmentColor);
    void ajouterLegende(QGraphicsScene *scene, const QString& role, int count, double percentage,
                        const QColor& color, int index);
    void ajouterTotalAuCentre(QGraphicsScene *scene, int total, int diameter, int x, int y);
    void genererStatistiquesPannes();
    QMap<QString, int> calculerStatsDepuisMemoire() const;
    void diagnostiquerConnexionPannes();
    QMap<QString, int> obtenirStatsPannesFallback();
    QMap<QString, int> obtenirStatsClientsFallback();
    void forcerAffichageGraphiquePannes();
    void forcerAffichageGraphiqueClients();

    // ==================== MÉTHODES OBJETS ====================
    void afficherDetailsObjet(const Objet &objet);
    bool confirmerSuppression(const Objet &objet);
    void rechercherObjets(const QString &critere);
    void afficherStatistiquesRecherche(int total, int filtres);
    void afficherStatistiquesTriParLettre(const QList<Objet> &objetsTries, bool croissant);

    // ==================== MÉTHODES PANNES ====================
    void afficherNotificationPopup(const QString &message, const QString &type);
    void remplirComboBoxPannes();
    bool validerFormulairePanne(QStringList &erreurs);

    // ==================== MÉTHODES PIÈCES ====================
    bool validerFormulairePiece(QStringList &erreurs);

    // ==================== MÉTHODES CONFIGURATION ====================
    void chargerConfigSendGrid();
    void initialiserConfigurationTwilio();

    // ==================== MÉTHODES RECHERCHE DYNAMIQUE ====================
    void onRechercheDynamiqueObjet(const QString &rechercheText);
    void afficherObjetsDansTableauTri(const QList<Objet> &listeObjets);

    // ==================== MÉTHODES QR CODE ====================
    void afficherCadreQRCode(const Objet &objet, const QPixmap &qrPixmap, const QString &qrText);
    void exporterQRCodeImage(const Objet &objet, const QPixmap &qrPixmap);
    bool validerIDPourQRCode();
    QString genererTexteQRCode(int objetId);
    QPixmap genererQRCodeScannable(const QString &text, int size = 300);
    void dessinerPatternQRStandard(QPainter *painter, int size, int moduleSize);
    QVector<bool> encoderQRStandard(const QString &text);
    bool estModuleModifiable(int x, int y);
    void dessinerModuleQR(QPainter *painter, int x, int y, int moduleSize, bool isBlack);
    void exporterQRCode(const QRCodeData &qrData);
    void afficherDetailsQRCode(const QRCodeData &qrData);
    Objet trouverObjetParID(int objetId);
    void drawQRPositionMarker(QPainter *painter, int x, int y, int size);

    // ==================== MÉTHODES CHATBOT ====================
    void envoyerMessageChatbot(const QString &message, QTextEdit *chatDisplay, QPushButton *sendBtn);
    void traiterReponseChatbot(QNetworkReply *reply, QTextEdit *chatDisplay, QPushButton *sendBtn);
    void ajouterMessageChat(QTextEdit *chatDisplay, const QString &qui, const QString &texte);
    QString getCohereApiKey() const;

    // ==================== MÉTHODES DEBUG ====================
    void debugVisibiliteTableViewQR();
    void naviguerVersOngletQRCode();
    void trouverOngletTableViewQR();
    void debugBoutonRechercheObjet();
    void debugOngletsObjet();
    void corrigerLayoutTableViewQR();

    // ==================== MÉTHODES INITIALISATION ====================
    void initialiserGraphiqueStatsText();
    void diagnostiquerConnexion() const;
    void chargerDonneesInitiales();

    // ==================== MEMBRES PRIVÉS ====================
    Ui::MainWindow *ui;

    // ==================== MANAGERS ====================
    ClientManager *clientManager;
    EmployesManager *employesManager;
    ObjetManager *objetManager;
    PanneManager *panneManager;
    EmailManager *emailManager;
    SMSManager *smsManager;
    FournisseurManager *fournisseurManager;
    PieceManager *pieceManager;

    // ==================== MODÈLES ====================
    QStandardItemModel *modelEmploye;
    QStandardItemModel *modelEmployeAfficher;
    QStandardItemModel *modelObjet;
    QStandardItemModel *modelQRCode;
    QSortFilterProxyModel *proxyModel;
    QStringListModel *completionModel;

    // ==================== COMPOSANTS GRAPHIQUES ====================
    CircleChartWidget *circleChart;
    CircleChartWidget *circleChartClient;

    // ==================== NOTIFICATION POPUP ====================
    QWidget *notificationPopup;
    QLabel *notificationLabel;
    QTimer *notificationTimer;
    QTimer *chronoTimer;
    int panneChronoId;

    // ==================== CHATBOT ====================
    QNetworkAccessManager *chatbotManager;
    QString lastChatModel;

    // ==================== DONNÉES UTILISATEUR ====================
    QString currentEmployeeName;
    QString currentEmployeeRole;
    QString currentSelectedClientId;
    int currentObjetId;
    bool m_isAuthenticated;

    // ==================== CALENDRIER ====================
    QMap<QDate, QStringList> eventsMap;

    // ==================== CONFIGURATION ====================
    QString sendGridApiKey;
    QString sendGridFromEmail;

    // ==================== DONNÉES APPLICATION ====================
    QStringList motsCourants;
    QMap<QString, QString> messagesEmailPredefinis;
    QMap<QString, QString> messagesSMSPredefinis;
    QString destinataireSMS;
    QString destinataireEmail;
    QList<StatTypeObjet> statsTypes;
};

// ==================== EMAILMANAGER SIMPLIFIÉ ====================
class EmailManager : public QObject
{
    Q_OBJECT
public:
    explicit EmailManager(QObject *parent = nullptr) : QObject(parent) {}
    void configurerSendGrid(const QString &apiKey, const QString &fromEmail) {
        Q_UNUSED(apiKey); Q_UNUSED(fromEmail);
    }
    bool sendGridEstConfigure() const { return true; }
    void envoyerEmailClient(const QString &destinataire, const QString &nom,
                            const QString &sujet, const QString &message) {
        Q_UNUSED(destinataire); Q_UNUSED(nom); Q_UNUSED(sujet); Q_UNUSED(message);
        qDebug() << "Email simulé envoyé à :" << destinataire;
    }
signals:
    void emailEnvoye(const QString &destinataire, const QString &nomClient, bool succes, const QString &erreur);
    void progressionEnvoi(int pourcentage);
    void envoiTermine(int succes, int echecs);
};

// ==================== SMSMANAGER SIMPLIFIÉ ====================
class SMSManager : public QObject
{
    Q_OBJECT
public:
    explicit SMSManager(QObject *parent = nullptr) : QObject(parent) {}
    void configurerTwilio(const QString &accountSid, const QString &authToken, const QString &fromNumber) {
        Q_UNUSED(accountSid); Q_UNUSED(authToken); Q_UNUSED(fromNumber);
    }
    void envoyerSMS(const QString &numero, const QString &nom, const QString &message) {
        Q_UNUSED(numero); Q_UNUSED(nom); Q_UNUSED(message);
        qDebug() << "SMS simulé envoyé à :" << numero;
    }
signals:
    void smsEnvoye(const QString &numero, const QString &nomClient, bool succes, const QString &erreur);
    void progressionEnvoi(int pourcentage);
    void envoiTermine(int succes, int echecs);
};

#endif // MAINWINDOW_H
