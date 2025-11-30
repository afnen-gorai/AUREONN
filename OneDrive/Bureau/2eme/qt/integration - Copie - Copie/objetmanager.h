#ifndef OBJETMANAGER_H
#define OBJETMANAGER_H

#include <QObject>
#include <QList>
#include <QMap>
#include <QString>
#include <QDate>
#include <QPixmap>

struct Objet {
    int id = 0;
    QString type;
    QString modele;
    int id_client = 0;
    QString statut;
    QDate date_ajout;

    // Constructeurs
    Objet() = default;
    Objet(const QString &type, const QString &modele, int id_client = 0, const QString &statut = "Actif")
        : type(type), modele(modele), id_client(id_client), statut(statut) {
        date_ajout = QDate::currentDate();
    }
};

struct QRCodeData {
    int objetId;
    QString type;
    QString modele;
    int idClient;
    QString dateAjout;
    QPixmap qrCodePixmap;
    QString qrText;

    QRCodeData(int id = 0, QString t = "", QString m = "", int idC = 0, QString date = "")
        : objetId(id), type(t), modele(m), idClient(idC), dateAjout(date) {}
};
struct StatTypeObjet {
    QString type;
    int count;
    double percentage;
};

class ObjetManager : public QObject
{
    Q_OBJECT

public:
    explicit ObjetManager(QObject *parent = nullptr);

    // Méthodes CRUD
    bool ajouterObjet(const Objet &objet);
    bool modifierObjet(int id, const Objet &nouvelObjet);
    bool supprimerObjet(int id);
    Objet rechercherObjet(int id);
    Objet rechercherObjetParType(const QString &type);
    QList<Objet> rechercherObjets(const QString &critere);
    QList<Objet> getTousLesObjets() const;

    // Validation
    bool validerObjet(const Objet &objet, QStringList &erreurs);
    bool validerType(const QString &type);
    bool validerModele(const QString &modele);

    // Vérifications
    bool objetExists(const QString &type, const QString &modele);
    bool objetIdExists(int id);

    // Statistiques
    QMap<QString, int> calculerStatsParType() const;  // AJOUTER const
    int getNombreObjets() const;
    int getNombreObjetsParType(const QString &type) const;
    QList<QString> getTypesUniques() const;

    // Utilitaires
    QString getPremiereLettre(const QString &texte) const;

    // Tri
    QList<Objet> trierParType(bool croissant = true);
    QList<Objet> trierParID(bool croissant = true);
    QList<Objet> trierParPremiereLettre(bool croissant = true);

    // Export
    QString genererRapportHTML() const;
    QString genererRapportTexte() const;
    QString genererHistoriqueObjet(int objetId);

    // QR Code
    QList<QRCodeData> getQRCodesGeneres() const { return qrCodesGeneres; }
    void ajouterQRCode(const QRCodeData &qrData);
    QRCodeData rechercherQRCode(int objetId) const;

    // Rafraîchissement
    void rafraichirDonnees();

signals:
    void objetAjoute(const Objet &objet);
    void objetModifie(const Objet &objet);
    void objetSupprime(const Objet &objet);
    void erreurBDD(const QString &message);
    void objetsTries(const QList<Objet> &objets); // ← NOUVEAU
    void objetsRecherches(const QList<Objet> &objets); // ← NOUVEAU
    void donneesObjetRafraichies(); // ← NOUVEAU
private:
    QList<Objet> objets;
    QList<QRCodeData> qrCodesGeneres;

    // Méthodes privées
    void chargerObjetsDepuisBDD();
    bool sauvegarderObjetDansBDD(const Objet &objet);
    bool mettreAJourObjetDansBDD(int objetId, const Objet &objet);
    bool supprimerObjetDeBDD(int objetId);
    bool objetExistsExcludingId(int id, const QString &type, const QString &modele);
};

#endif // OBJETMANAGER_H
