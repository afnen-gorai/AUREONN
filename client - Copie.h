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

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

// Structure Client
struct Client {
    int id;
    QString name, phone, email, sex;

    // Constructeur avec ID
    Client(int i, QString n, QString p, QString e, QString s)
        : id(i), name(n), phone(p), email(e), sex(s) {}

    // Constructeur sans ID (pour l'ajout)
    Client(QString n, QString p, QString e, QString s)
        : id(0), name(n), phone(p), email(e), sex(s) {}

    // Constructeur par défaut
    Client() : id(0), name(""), phone(""), email(""), sex("") {}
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

private:
    QMap<QString, int> m_data;
    QMap<QString, QColor> m_colors;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Navigation
    void onClientClicked();

    // Clients
    void onAjouterClientClicked();
    void onSearchClientClicked();
    void onModifierClientClicked();
    void onSupprimerClientClicked();
    void onRefreshClientClicked();

    // Statistiques
    void onGenererStatsClicked();
    void onActualiserStatsClicked();

private:
    Ui::MainWindow *ui;
    QList<Client> clients;
    CircleChartWidget *circleChart;

    // Méthodes de connexion Oracle
    bool connectToOracle();
    void initDatabase();
    bool testConnection();

    // Méthodes CRUD Clients
    void loadClientsFromDB();
    void saveClientToDB(const Client &client);
    void updateClientInDB(int clientId, const Client &client);
    void deleteClientFromDB(int clientId);
    bool clientExistsInDB(const QString &name, const QString &phone);
    QString formaterNumeroTunisien(const QString &phone);

    // Méthodes de contrôle de saisie
    void initialiserControlesSaisie();
    bool validerFormulaireAjout(QStringList &erreurs);

    // Méthodes d'interface
    void appliquerStyleModerne();
    QString getDateActuelle();
    void initialiserGraphiqueStats();

    // Méthodes d'affichage
    void actualiserAffichageClient();

    // Méthodes de nettoyage des champs
    void viderChampsAjoutClient();
    void viderChampsModificationClient();

    // Méthodes de statistiques
    void genererStatistiquesCRUD();
    QMap<QString, int> calculerStatsParSexe();
    QMap<QString, int> calculerStatsOperations();
};

#endif // CLIENT_H
