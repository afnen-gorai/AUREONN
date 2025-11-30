#ifndef CLIENTMANAGER_H
#define CLIENTMANAGER_H

#include <QObject>
#include <QList>
#include <QMap>
#include <QString>

struct Client {
    int id = 0;
    QString name = QString();    // ← Ajoutez QString() pour initialisation
    QString phone = QString();   // ← Ajoutez QString() pour initialisation
    QString email = QString();   // ← Ajoutez QString() pour initialisation
    QString sexe = QString();    // ← Ajoutez QString() pour initialisation

    // Constructeur par défaut
    Client() = default;

    // Constructeur avec paramètres (CORRIGÉ)
    Client(const QString &name, const QString &phone, const QString &email, const QString &sexe)
        : id(0), name(name), phone(phone), email(email), sexe(sexe) {}
    //                                                          ^^^^
    //                                                    Maintenant c'est cohérent!

    // Constructeur avec ID
    Client(int id, const QString &name, const QString &phone, const QString &email, const QString &sexe)
        : id(id), name(name), phone(phone), email(email), sexe(sexe) {}

    // Méthode utile pour vérifier si le client est valide
    bool isValid() const {
        return !name.isEmpty() && !phone.isEmpty() && !email.isEmpty() && !sexe.isEmpty();
    }
};

class ClientManager : public QObject
{
    Q_OBJECT

public:
    explicit ClientManager(QObject *parent = nullptr);

    // Méthodes CRUD
    bool ajouterClient(const Client &client);
    bool modifierClient(int id, const Client &nouveauClient);
    bool supprimerClient(int id);
    Client rechercherClient(int id);
    Client rechercherClientParNom(const QString &nom);
    QList<Client> rechercherClients(const QString &critere);
    QList<Client> getTousLesClients() const;

    // Validation
    bool validerClient(const Client &client, QStringList &erreurs) const;
    bool validerEmail(const QString &email) const;
    bool validerTelephone(const QString &telephone) const;
    bool validerNom(const QString &nom) const;
    bool validerSexe(const QString &sexe) const;

    // Correction des données
    QString corrigerEmail(const QString &email);
    QString corrigerNumero(const QString &numero);

    // Vérifications
    bool clientExists(const QString &email, const QString &phone);
    bool emailExists(const QString &email);
    bool phoneExists(const QString &phone);

    // Statistiques
    QMap<QString, int> calculerStatsParSexe() const;
    QMap<QString, int> calculerStatsMensuelles() const;
    int getNombreClients() const;
    int getNombreClientsActifs() const;

    // Utilitaires
    QString formaterNumeroTunisien(const QString &phone) const;
    QString getSexeComplet(const QString &sexe) const;

    // Tri
    QList<Client> trierParNom(bool croissant = true);
    QList<Client> trierParID(bool croissant = true);

    // Export
    QString genererRapportHTML() const;
    QString genererRapportTexte() const;

    // Rafraîchissement
    void rafraichirDonnees();

signals:
    void clientAjoute(const Client &client);
    void clientModifie(const Client &client);
    void clientSupprime(const Client &client);
    void erreurBDD(const QString &message);

private:
    QList<Client> clients;

    // Méthodes privées
    void chargerClientsDepuisBDD();
    bool sauvegarderClientDansBDD(const Client &client);
    bool mettreAJourClientDansBDD(int clientId, const Client &client);
    bool supprimerClientDeBDD(int clientId);

    // Méthodes statiques pour la validation
    static bool validerEmailStatique(const QString &email);
    static bool validerTelephoneStatique(const QString &telephone);
    static bool validerNomStatique(const QString &nom);
    static bool validerSexeStatique(const QString &sexe);
};

#endif // CLIENTMANAGER_H

