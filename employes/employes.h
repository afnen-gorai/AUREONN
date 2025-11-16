#ifndef EMPLOYES_H
#define EMPLOYES_H

#include <QStandardPaths>
#include <QFileDialog>
#include <QDesktopServices>
#include <QMainWindow>
#include <QStandardItemModel>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QList>
#include <QString>
#include <QSortFilterProxyModel>
#include <QMap>
#include <QGraphicsScene>
#include <QColor>
#include <QGraphicsEllipseItem>
#include <QGraphicsTextItem>
#include <QGraphicsRectItem>
#include <QMessageBox>
#include <QDebug>
#include <QFont>
#include <cmath>
#include <QFileDialog>
#include <QDesktopServices>
#include <QTextStream>
#include <QFile>
#include <QDate>
#include <QListWidget>
#include <QCalendarWidget>
#include <QTextCharFormat>  // Ajout important pour le calendrier

// ==================== CLASSE EMPLOYE ====================
class Employe
{
public:
    int id;
    QString nom;
    QString role;
    QString email;
    QString password;

    // Constructeurs
    Employe();
    Employe(QString nom, QString role, QString email, QString password);
    Employe(int id, QString nom, QString role, QString email, QString password);
};

// ==================== CLASSE MAINWINDOW ====================
namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    // Fonction utilitaire pour conversion degrés/radians
    double qDegreesToRadians(double degrees) {
        return degrees * M_PI / 180.0;
    }

private slots:
    // Navigation
    void onEmployeClicked();

    // Méthodes Employés
    void onAjouterEmployeClicked();
    void onSearchEmployeClicked();
    void onModifierEmployeClicked();
    void onSupprimerEmployeClicked();
    void onRefreshEmployeClicked();

    // Recherche et tri
    void onRechercheEmployeTextChanged();
    void onTrierNomCroissant();
    void onTrierNomDecroissant();
    void onReinitialiserFiltres();
    void onAppliquerFiltres();

    // Statistiques
    void onActualiserStatsClicked();

    // Export Excel/CSV
    void onExporterExcelClicked();

    // Calendrier
    void onAjouterEventClicked();
    void onDateSelectionChanged();
    void onDoubleClickEvent();  // CORRECTION : Changé de onSupprimerEventClicked

private:
    Ui::MainWindow *ui;
    QList<Employe> employes;
    QStandardItemModel *modelEmploye;
    QStandardItemModel *modelEmployeAfficher;
    QSortFilterProxyModel *proxyModel;

    // Calendrier
    QMap<QDate, QStringList> eventsMap;

    // ==================== MÉTHODES D'INITIALISATION ====================
    void initialiserControlesSaisieEmploye();
    void initialiserRechercheEtTri();
    void initialiserCalendrier();
    void appliquerStyleModerne();
    void initDatabase();
    bool connectToOracle();
    bool testConnection();

    // ==================== MÉTHODES DE VALIDATION ====================
    bool validerEmail(const QString &email);
    bool validerNom(const QString &nom);
    bool validerPassword(const QString &password);
    bool validerID(const QString &id);
    bool validerRole(const QString &role);
    bool validerTelephone(const QString &telephone);
    bool validerFormulaireAjoutEmploye(QStringList &erreurs);

    // ==================== MÉTHODES CRUD EMPLOYÉS ====================
    void loadEmployesFromDB();
    void actualiserAffichageEmploye();
    void saveEmployeToDB(const Employe &employe);
    void updateEmployeInDB(int employeId, const Employe &employe);
    void deleteEmployeFromDB(int employeId);
    bool employeExistsInDB(const QString &email);

    // ==================== MÉTHODES STATISTIQUES ====================
    void genererGraphiqueCirculaire(const QMap<QString, int>& stats, int total);
    void ajouterPourcentageAuCercle(QGraphicsScene *scene, double startAngle, double angle,
                                    double percentage, int diameter, int x, int y, const QColor& segmentColor);
    void ajouterTotalAuCentre(QGraphicsScene *scene, int total, int diameter, int x, int y);
    void ajouterLegende(QGraphicsScene *scene, const QString& role, int count,
                        double percentage, const QColor& color, int index);
    void afficherResumeStats(const QMap<QString, int>& stats, int total);

    // ==================== MÉTHODES EXPORT ====================
    void exporterVersCSV();
    void exporterVersPDF();
    QString nettoyerNomFichier(const QString& nom);

    // ==================== MÉTHODES CALENDRIER ====================
    void chargerEvents();
    void sauvegarderEvent(const QDate& date, const QString& event);
    void supprimerEvent(const QDate& date, const QString& event);
    void highlightEventDates();

    // ==================== MÉTHODES UTILITAIRES ====================
    void forcerAffichageEmployes();
    void viderChampsAjoutEmploye();
    void viderChampsModificationEmploye();
    void debugEmployes();
    void diagnostiquerBaseDonnees();
};

#endif // EMPLOYES_H
