#ifndef EMPLOYES_H
#define EMPLOYES_H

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
#include <QIntValidator>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

// Structure Employe
struct Employe {
    int id;
    QString nom, role, email, password;

    Employe(int i, QString n, QString r, QString e, QString p)
        : id(i), nom(n), role(r), email(e), password(p) {}

    Employe(QString n, QString r, QString e, QString p)
        : id(0), nom(n), role(r), email(e), password(p) {}

    Employe() : id(0), nom(""), role(""), email(""), password("") {}
};

class EmployeManager : public QObject
{
    Q_OBJECT

public:
    explicit EmployeManager(Ui::MainWindow *ui, QObject *parent = nullptr);

    // Méthodes CRUD Employés
    void loadEmployesFromDB();
    void saveEmployeToDB(const Employe &employe);
    void updateEmployeInDB(int employeId, const Employe &employe);
    void deleteEmployeFromDB(int employeId);
    bool employeExistsInDB(const QString &email);

    // Méthodes d'interface
    void actualiserAffichageEmploye();
    void initialiserControlesSaisieEmploye();
    bool validerFormulaireAjoutEmploye(QStringList &erreurs);

    // Getters
    QList<Employe> getEmployes() const { return employes; }

private slots:
    void onAjouterEmployeClicked();
    void onSearchEmployeClicked();
    void onModifierEmployeClicked();
    void onSupprimerEmployeClicked();
    void onRefreshEmployeClicked();

private:
    Ui::MainWindow *ui;
    QList<Employe> employes;

    // Validateurs généraux
    bool validerEmail(const QString &email);
    bool validerTelephone(const QString &telephone);
    bool validerNom(const QString &nom);
    bool validerPassword(const QString &password);
    bool validerID(const QString &id);
    bool validerRole(const QString &role);

    void viderChampsAjoutEmploye();
    void viderChampsModificationEmploye();
};

#endif // EMPLOYES_H
