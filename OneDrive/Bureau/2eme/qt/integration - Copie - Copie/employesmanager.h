#ifndef EMPLOYESMANAGER_H
#define EMPLOYESMANAGER_H

#include <QObject>
#include <QList>
#include <QString>
#include <QMap>

class Employe
{
public:
    // Déclarer explicitement tous les constructeurs
    Employe();
    Employe(QString nom, QString role, QString email, QString password);
    Employe(int id, QString nom, QString role, QString email, QString password);

    // Variables membres
    int id;
    QString nom;
    QString role;
    QString email;
    QString password;
};

class EmployesManager : public QObject
{
    Q_OBJECT

public:
    explicit EmployesManager(QObject *parent = nullptr);

    // Méthodes CRUD
    bool ajouterEmploye(const Employe &employe);
    bool modifierEmploye(int id, const Employe &nouvelEmploye);
    bool supprimerEmploye(int id);
    Employe rechercherEmploye(int id);
    Employe rechercherEmployeParEmail(const QString &email);
    QList<Employe> rechercherEmployes(const QString &critere);
    QList<Employe> getTousLesEmployes() const;

    // Validation
    bool validerEmploye(const Employe &employe, QStringList &erreurs);
    static bool validerEmail(const QString &email);
    static bool validerNom(const QString &nom);
    static bool validerRole(const QString &role);
    static bool validerPassword(const QString &password);
    static bool validerID(const QString &id);
    static QString corrigerEmail(const QString &email);

    // Vérifications
    bool employeExists(const QString &email);
    bool emailExists(const QString &email);
    bool idExists(int id);

    // Recherche et filtrage
    QList<Employe> rechercherParNom(const QString &nom);
    QList<Employe> filtrerParRole(const QString &role);
    QList<Employe> rechercherParRole(const QString &role);

    // Statistiques
    QMap<QString, int> calculerStatsParRole() const;
    int getNombreEmployes() const;
    int getNombreEmployesParRole(const QString &role) const;
    QList<QString> getRolesUniques() const;

    // Base de données
    void chargerEmployesDepuisBDD();
    bool sauvegarderEmployeDansBDD(const Employe &employe);
    bool mettreAJourEmployeDansBDD(int employeId, const Employe &employe);
    bool supprimerEmployeDeBDD(int employeId);
    int getProchainID() const;

    // Utilitaires
    void rafraichirDonnees();
    QList<Employe> trierParNom(bool croissant = true);
    QList<Employe> trierParID(bool croissant = true);
    QList<Employe> trierParRole(bool croissant = true);

    // Authentification
    bool authentifierEmploye(const QString &email, const QString &password);
    Employe getEmployeConnecte() const;

    // Export
    QString genererRapportHTML() const;
    QString genererRapportTexte() const;

signals:
    void employeAjoute(const Employe &employe);
    void employeModifie(const Employe &employe);
    void employeSupprime(const Employe &employe);
    void donneesRafraichies();
    void erreurBDD(const QString &message);
    void authentificationReussie(const Employe &employe);
    void authentificationEchouee();

private:
    QList<Employe> employes;
    Employe employeConnecte;
};

#endif // EMPLOYESMANAGER_H
