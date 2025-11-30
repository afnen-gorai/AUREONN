#ifndef PANNEMANAGER_H
#define PANNEMANAGER_H

#include <QObject>
#include <QList>
#include <QMap>
#include <QString>
#include <QDateTime>

struct Panne {
    int id = 0;
    QString description = QString();
    int id_objet = 0;
    int id_employee = 0;
    QString statut = QString();
    QDateTime date_panne = QDateTime();
    QDateTime date_estimation = QDateTime();
    bool chrono_actif = false;  // ← AJOUTEZ CETTE LIGNE

    // Constructeurs
    Panne() = default;

    Panne(const QString &description, int id_objet, int id_employee, const QString &statut)
        : description(description), id_objet(id_objet), id_employee(id_employee), statut(statut), chrono_actif(false)
    {
        date_panne = QDateTime::currentDateTime();
    }
};

struct Alerte {
    int id = 0;
    QString message;
    QString type;
    QDateTime date;
    bool lue = false;
    int id_panne = 0;

    Alerte() = default;

    // Constructeur simple
    Alerte(const QString &message, const QString &type, int id_panne)
        : message(message), type(type), id_panne(id_panne), lue(false), date(QDateTime::currentDateTime()) {}

    // ✅ Constructeur complet
    Alerte(int id,
           const QString &message,
           const QString &type,
           const QDateTime &date,
           bool lue,
           int id_panne)
        : id(id),
        message(message),
        type(type),
        date(date),
        lue(lue),
        id_panne(id_panne) {}
};

class PanneManager : public QObject
{
    Q_OBJECT

public:


    explicit PanneManager(QObject *parent = nullptr);
    // Méthodes CRUD
    bool ajouterPanne(const Panne &panne);
    bool modifierPanne(int id, const Panne &nouvellePanne);
    bool supprimerPanne(int id);
    Panne rechercherPanne(int id);
    Panne rechercherPanneParDescription(const QString &description);
    QList<Panne> rechercherPannes(const QString &critere);
    QList<Panne> getToutesLesPannes() const;

    // Validation
    bool validerPanne(const Panne &panne, QStringList &erreurs);
    bool validerDescription(const QString &description);

    // Vérifications
    bool panneExists(const QString &description);
    bool panneIdExists(int id);

    // Statistiques
    QMap<QString, int> calculerStatsParStatut() const;
    int getNombrePannes() const;
    int getNombrePannesParStatut(const QString &statut) const;
    QList<QString> getStatutsUniques() const;
    double getTauxCompletion() const;

    // Gestion du statut
    bool changerStatutPanne(int panneId, const QString &nouveauStatut);
    bool demarrerChronoPourPanne(int panneId);
    QString formaterTempsRestant(const QDateTime &estimation) const;
    void mettreAJourChronometres();

    // Gestion des alertes
    QList<Alerte> getAlertes() const { return alertes; }
    void ajouterAlerte(const Alerte &alerte);
    void supprimerAlertesParPanne(int idPanne);
    void chargerAlertes();
    void sauvegarderAlertes();

    // Tri
    QList<Panne> trierParId(bool croissant = true);
    QList<Panne> trierParDescription(bool croissant = true);
    QList<Panne> trierParStatut(bool croissant = true);

    // Export
    QString genererRapportHTML() const;
    QString genererRapportTexte() const;

    // Rafraîchissement
    void rafraichirDonnees();

    // Génération temps estimation
    QDateTime genererTempsEstimation() const;

signals:
    void panneAjoutee(const Panne &panne);
    void panneModifiee(const Panne &panne);
    void panneSupprimee(const Panne &panne);
    void statutChange(int panneId, const QString &nouveauStatut);
    void chronoTermine(int panneId);
    void alerteAjoutee(const Alerte &alerte);
    void erreurBDD(const QString &message);

private:
    QList<Panne> pannes;
    QList<Alerte> alertes;
    int prochainIdAlerte;

    // Méthodes privées BDD
    void chargerPannesDepuisBDD();
    bool sauvegarderPanneDansBDD(const Panne &panne);
    bool mettreAJourPanneDansBDD(int panneId, const Panne &panne);
    bool supprimerPanneDeBDD(int panneId);
    bool panneExistsExcludingId(int id, const QString &description);

    // Méthodes privées alertes
    void genererNotificationPourPanne(const Panne &panne);
};

#endif // PANNEMANAGER_H
