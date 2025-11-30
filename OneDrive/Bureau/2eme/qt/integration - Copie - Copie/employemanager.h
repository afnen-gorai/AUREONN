#ifndef EMPLOYESMANAGER_H
#define EMPLOYESMANAGER_H

#include <QObject>
#include <QList>
#include <QString>
#include <QSqlQuery>
#include <QMessageBox>
#include <QRegularExpression>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include <QMap>
#include <QGraphicsScene>
#include <QDate>
#include <QCalendarWidget>
#include <QListWidget>

class Employe
{
public:
    int id;
    QString nom;
    QString role;
    QString email;
    QString password;

    Employe();
    Employe(QString nom, QString role, QString email, QString password);
    Employe(int id, QString nom, QString role, QString email, QString password);
};

namespace Ui {
class MainWindow;
}

class EmployeManager : public QObject
{
    Q_OBJECT

public:
    explicit EmployeManager(Ui::MainWindow *ui, QObject *parent = nullptr);
    ~EmployeManager();

    // Méthodes principales
    void loadEmployesFromDB();
    void actualiserAffichageEmploye();
    void initialiserRechercheEtTri();
    void initialiserCalendrier();
    void appliquerStyleModerne();

    // Authentification
    bool authenticateUser(const QString& username, const QString& role, const QString& password);
    QString getCurrentEmployeeName() const { return currentEmployeeName; }
    QString getCurrentEmployeeRole() const { return currentEmployeeRole; }
    bool isAuthenticated() const { return m_isAuthenticated; }

    // Export
    void exporterVersPDF();
    void exporterVersCSV();

    // Statistiques
    void genererStatistiques();

public slots:
    // CRUD Employés
    void onAjouterEmployeClicked();
    void onSearchEmployeClicked();
    void onModifierEmployeClicked();
    void onSupprimerEmployeClicked();
    void onRefreshEmployeClicked();

    // Recherche et Tri
    void onRechercheEmployeTextChanged();
    void onTrierNomCroissant();
    void onTrierNomDecroissant();
    void onAppliquerFiltres();
    void onReinitialiserFiltres();

    // Export
    void onExporterExcelClicked();

    // Statistiques
    void onActualiserStatsClicked();

    // Calendrier
    void onAjouterEventClicked();
    void onDateSelectionChanged();
    void onDoubleClickEvent();

    // Authentification
    void on_pushButton_login_auth_clicked();
    void on_comboBox_currentIndexChanged(int index);

private:
    Ui::MainWindow *ui;
    QList<Employe> employes;
    QStandardItemModel *modelEmploye;
    QStandardItemModel *modelEmployeAfficher;
    QSortFilterProxyModel *proxyModel;

    // Authentification
    QString currentEmployeeName;
    QString currentEmployeeRole;
    bool m_isAuthenticated;

    // Calendrier
    QMap<QDate, QStringList> eventsMap;

    // Méthodes d'initialisation
    void initialiserControlesSaisieEmploye();
    void connectSignalsEmploye();
    bool connectToOracle();
    bool testConnection();

    // Méthodes de validation
    bool validerEmail(const QString &email);
    bool validerNom(const QString &nom);
    bool validerPassword(const QString &password);
    bool validerID(const QString &id);
    bool validerRole(const QString &role);
    bool validerFormulaireAjoutEmploye(QStringList &erreurs);

    // Méthodes CRUD
    void saveEmployeToDB(const Employe &employe);
    void updateEmployeInDB(int employeId, const Employe &employe);
    void deleteEmployeFromDB(int employeId);
    bool employeExistsInDB(const QString &email);

    // Méthodes statistiques
    void genererGraphiqueCirculaire(const QMap<QString, int>& stats, int total);
    void afficherResumeStats(const QMap<QString, int>& stats, int total);

    // Méthodes calendrier
    void chargerEvents();
    void sauvegarderEvent(const QDate& date, const QString& event);
    void supprimerEvent(const QDate& date, const QString& event);
    void highlightEventDates();
    void sauvegarderEventsDansFichier();
    void chargerEventsDepuisFichier();
    QString getEventsFilePath() const;

    // Méthodes utilitaires
    void viderChampsAjoutEmploye();
    void viderChampsModificationEmploye();
    double qDegreesToRadians(double degrees) { return degrees * M_PI / 180.0; }
};

#endif // EMPLOYESMANAGER_H
