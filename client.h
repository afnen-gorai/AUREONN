#ifndef CLIENT_H
#define CLIENT_H

#include <QMainWindow>
#include <QStandardItemModel>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDebug>
#include <QRegularExpression>
#include <QSqlRecord>
#include <QRegularExpressionValidator>
#include <QValidator>
#include <QMap>
#include <QPainter>
#include <QPaintEvent>
#include <QVBoxLayout>
#include <QTableView>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonObject>
#include <QJsonDocument>
#include <QProgressDialog>
#include <QInputDialog>
#include <QTimer>
#include <QRandomGenerator>
#include <QCompleter>
#include <QStringListModel>
#include <QDesktopServices>
#include <QUrlQuery>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

// Structure Client
struct Client {
    int id;
    QString name;
    QString phone;
    QString email;
    QString sex;

    Client(int i, const QString &n, const QString &p, const QString &e, const QString &s)
        : id(i), name(n), phone(p), email(e), sex(s) {}

    Client(const QString &n, const QString &p, const QString &e, const QString &s)
        : id(0), name(n), phone(p), email(e), sex(s) {}

    Client() : id(0), name(""), phone(""), email(""), sex("") {}

    bool operator==(const Client &other) const {
        return id == other.id && name == other.name && email == other.email;
    }
};

// Widget personnalisé pour le graphique circulaire
class CircleChartWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CircleChartWidget(QWidget *parent = nullptr);
    void setData(const QMap<QString, int> &data);
    void updateChart();

protected:
    void paintEvent(QPaintEvent *event) override;
    void showEvent(QShowEvent *event) override;

private:
    QMap<QString, int> m_data;
    QMap<QString, QColor> m_colors;
};

// ==================== GESTIONNAIRE SMS TWILIO ====================
class SMSManager : public QObject
{
    Q_OBJECT

public:
    explicit SMSManager(QObject *parent = nullptr);

    void configurerTwilio(const QString &accountSid, const QString &authToken, const QString &fromNumber);
    void envoyerSMS(const QString &numero, const QString &nomClient, const QString &message);
    bool twilioEstConfigure() const;

    // Validation de numéro
    bool validerNumero(const QString &numero);
    QString formaterNumeroInternational(const QString &numero);

signals:
    void smsEnvoye(const QString &numero, const QString &nomClient, bool succes, const QString &erreur = "");
    void progressionEnvoi(int current, int total);
    void envoiTermine(int succes, int echecs);

private slots:
    void onReponseReseau(QNetworkReply *reply);

private:
    void envoyerViaTwilio(const QString &numero, const QString &nomClient, const QString &message);
    void envoyerViaFallback(const QString &numero, const QString &nomClient, const QString &message);
    // AJOUTEZ CETTE DÉCLARATION :
    void traiterReponseTwilio(QNetworkReply *reply, const QString &numero, const QString &nomClient);
    QNetworkAccessManager *networkManager;
    QMap<QNetworkReply*, QPair<QString, QString>> repliesMap;

    QString twilioAccountSid;
    QString twilioAuthToken;
    QString twilioFromNumber;
};

// ==================== GESTIONNAIRE EMAILS ====================
class EmailManager : public QObject
{
    Q_OBJECT

public:
    explicit EmailManager(QObject *parent = nullptr);

    void envoyerEmailClient(const QString &destinataire, const QString &nomClient,
                            const QString &sujet, const QString &message);
    void envoyerEmailBienvenue(const Client &client);
    void envoyerNewsletterClients(const QList<Client> &clients, const QString &sujet,
                                  const QString &message);

    void configurerSendGrid(const QString &apiKey, const QString &emailExpediteur = "");
    bool sendGridEstConfigure() const { return !sendGridApiKey.isEmpty(); }

    void configurerSMTP(const QString &serveur, int port, const QString &email,
                        const QString &mdp);
    bool estConfigure() const { return smtpConfigure || !sendGridApiKey.isEmpty(); }

    static bool validerEmail(const QString &email);

signals:
    void emailEnvoye(const QString &destinataire, const QString &nomClient,
                     bool succes, const QString &erreur = "");
    void progressionEnvoi(int current, int total);
    void envoiTermine(int succes, int echecs);

private slots:
    void onReponseReseau(QNetworkReply *reply);

private:
    QNetworkAccessManager *networkManager;
    QMap<QNetworkReply*, QPair<QString, QString>> repliesMap;

    QString sendGridApiKey;
    QString sendGridEmailExpediteur;

    QString smtpServer;
    int smtpPort;
    QString emailFrom;
    QString motDePasseSMTP;
    bool smtpConfigure;

    void envoyerViaSendGrid(const QString &destinataire, const QString &nomClient,
                            const QString &sujet, const QString &message);
    void envoyerViaSMTP(const QString &destinataire, const QString &nomClient,
                        const QString &sujet, const QString &message);
    void envoyerViaMailto(const QString &destinataire, const QString &nomClient,
                          const QString &sujet, const QString &message);

    QJsonObject genererPayloadSendGrid(const QString &destinataire, const QString &nomClient,
                                       const QString &sujet, const QString &message);
    void traiterReponseSendGrid(QNetworkReply *reply, const QString &destinataire,
                                const QString &nomClient);
};

// ==================== CLASSE PRINCIPALE ====================
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    bool estNumeroTwilioVerifie(const QString &numero);

private slots:
    // Navigation
    void onClientClicked();

    // Gestion Clients
    void onAjouterClientClicked();
    void onSearchClientClicked();
    void onModifierClientClicked();
    void onSupprimerClientClicked();
    void onRefreshClientClicked();
    void onSelectionnerDepuisTableau();

    // Statistiques
    void onGenererStatsClicked();
    void onActualiserStatsClicked();

    // Recherche et Tri
    void onRechercherClientClicked();
    void onTrierParNomClicked();
    void onTrierParEmailClicked();
    void onTrierParIdCroissantClicked();
    void onTrierParNomCroissantClicked();
    void onTrierParNomDecroissantClicked();

    // PDF
    void onGenererPDFClientClicked();

    // Mailing
    void onEnvoyerEmailClicked();
    void onSelectionnerClientClicked();
    void onEmailEnvoye(const QString &destinataire, const QString &nomClient,
                       bool succes, const QString &erreur);
    void onProgressionEnvoi(int current, int total);
    void onEnvoiTermine(int succes, int echecs);
    void onTextChangeEmail();
    void onConfigurerSendGridClicked();
    void onSelectionnerClientPourEmail();

    // SMS
    void onEnvoyerSMSClicked();
    void onSelectionnerClientPourSMS();
    void onSMSEnvoye(const QString &numero, const QString &nomClient, bool succes, const QString &erreur);
    void configurerTwilioSMS();
    void onProgressionEnvoiSMS(int current, int total);
    void onEnvoiSMSTermine(int succes, int echecs);
    void onSelectionnerDepuisTableauPourSMS();

    // Recherche Dynamique
    void onRechercheDynamiqueTextChanged(const QString &text);

    // Test
    void testerConfigurationSendGrid();
    void testerSendGridAvecNouvelleCle();

private:
    Ui::MainWindow *ui;

    // Données
    QList<Client> clients;

    // Composants
    CircleChartWidget *circleChart;
    QStringListModel *completionModel;
    SMSManager *smsManager;
    EmailManager *emailManager;

    QStringList motsCourants;

    // Base de données
    bool connectToOracle();
    void initDatabase();
    bool testConnection();
    void sauvegarderConfigSendGrid(const QString &apiKey, const QString &email);

    // CRUD Clients
    void loadClientsFromDB();
    void saveClientToDB(const Client &client);
    void updateClientInDB(int clientId, const Client &client);
    void deleteClientFromDB(int clientId);
    bool clientExistsInDB(const QString &name, const QString &phone);
    QString formaterNumeroTunisien(const QString &phone);

    // Validation
    void initialiserControlesSaisie();
    bool validerFormulaireAjout(QStringList &erreurs);
    bool validerEmail(const QString &email);
    QString corrigerEmail(const QString &email);
    bool validerNumeroTelephone(const QString &numero);
    QString corrigerNumero(const QString &numero);

    // Interface
    void appliquerStyleModerne();
    void initialiserGraphiqueStats();
    void initialiserInterfaceMailing();
    void initialiserInterfaceSMS();
    void initialiserAutocompletion();
    void mettreAJourAutocompletion(const QString &texte);

    // Configuration
    void initialiserConfigurationSendGrid();
    void chargerConfigSendGrid();
    void initialiserConfigurationTwilio();

    // Affichage
    void actualiserAffichageClient();
    void afficherClientsDansTableau(const QList<Client> &listeClients,
                                    QTableView *tableView);

    // Nettoyage
    void viderChampsAjoutClient();
    void viderChampsModificationClient();

    // Statistiques
    void genererStatistiquesCRUD();
    QMap<QString, int> calculerStatsParSexe();
    QMap<QString, int> calculerStatsOperations();

    // Mailing
    void envoyerEmailBienvenueApresAjout(const Client &nouveauClient);
    QString genererMessageBienvenue(const Client &client);
    void afficherLogMailing(const QString &message);
    QString genererMessageAutomatique(const QString &nomClient, const QString &typeMessage = "");
    QString genererMessageAutomatiqueSMS(const QString &nomClient, const QString &typeMessage = "");

    // Méthodes de dessin
    void drawStatCard(QPainter &painter, int x, int y, int width, int height,
                      const QString &title, const QString &value, const QString &subtitle,
                      const QColor &color);
    void drawSeparator(QPainter &painter, int x, int y, int width);
    void drawEmptyState(QPainter &painter, int x, int y, int width, int height,
                        const QString &title, const QString &message);

    QString getDateActuelle();
};

#endif // CLIENT_H
