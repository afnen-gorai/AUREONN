#ifndef FOURNISSEURMANAGER_H
#define FOURNISSEURMANAGER_H

#include <QObject>
#include <QList>
#include <QMap>
#include <QString>
#include <QDate>

struct Fournisseur {
    int id_fournisseur = 0;
    QString nom;
    QString telephone;

    // Constructeurs
    Fournisseur() = default;
    Fournisseur(const QString &nom, const QString &telephone)
        : nom(nom), telephone(telephone) {}
    Fournisseur(int id, const QString &nom, const QString &telephone)
        : id_fournisseur(id), nom(nom), telephone(telephone) {}
};

struct Commande {
    int id_commande = 0;
    int id_fournisseur = 0;
    QString produit;
    int quantite = 1;
    QString statut = "en_attente";
    QString remarques;
    QString date_suggestion;

    Commande() = default;
};

// Structure pour les suggestions de commandes
struct CommandeSuggestion {
    int id_fournisseur;
    QString nom_fournisseur;
    QString produit;
    int quantite;
    QString raison;

    CommandeSuggestion() = default;
};

class FournisseurManager : public QObject
{
    Q_OBJECT

public:
    explicit FournisseurManager(QObject *parent = nullptr);

    // ==================== MÉTHODES CRUD FOURNISSEURS ====================
    bool ajouterFournisseur(const Fournisseur &fournisseur);
    bool modifierFournisseur(int id, const Fournisseur &nouveauFournisseur);
    bool supprimerFournisseur(int id);
    Fournisseur rechercherFournisseur(int fournisseurId);
    Fournisseur rechercherFournisseurParNom(const QString &nom);
    QList<Fournisseur> rechercherFournisseurs(const QString &critere);
    QList<Fournisseur> getTousLesFournisseurs() const;

    // ==================== MÉTHODES CRUD COMMANDES ====================
    bool ajouterCommande(const Commande &commande);
    bool modifierCommande(int id, const Commande &nouvelleCommande);
    bool supprimerCommande(int id);
    Commande rechercherCommande(int id);
    QList<Commande> getToutesLesCommandes() const;
    QList<Commande> getCommandesFournisseur(int idFournisseur);

    // ==================== MÉTHODES SUGGESTIONS COMMANDES ====================
    QList<CommandeSuggestion> genererSuggestionsCommandes();
    bool enregistrerCommande(int idFournisseur, const QString &produit, int quantite, const QString &statut = "En attente");

    // ==================== VALIDATION ====================
    bool validerFournisseur(const Fournisseur &fournisseur, QStringList &erreurs) const;
    bool validerNom(const QString &nom) const;
    bool validerTelephone(const QString &telephone) const;

    // Méthodes statiques pour validation
    static bool validerNomStatique(const QString &nom);
    static bool validerTelephoneStatique(const QString &telephone);

    // ==================== CORRECTION DES DONNÉES ====================
    QString corrigerNumero(const QString &numero);

    // ==================== VÉRIFICATIONS ====================
    bool fournisseurExists(const QString &nom, const QString &telephone);
    bool nomExists(const QString &nom);
    bool telephoneExists(const QString &telephone);
    bool idExists(int id);

    // ==================== STATISTIQUES ====================
    QMap<QString, int> calculerStatsCommandes() const;
    QMap<QString, int> calculerStatsParStatut() const;
    int getNombreFournisseurs() const;
    int getNombreCommandes() const;
    int getNombreCommandesFournisseur(int idFournisseur) const;

    // ==================== STATISTIQUES POUR GRAPHIQUES ====================
    QMap<QString, int> getStatsProduits() const;
    QMap<QString, int> getStatsStatutCommandes() const;
    QMap<QString, int> getStatsFournisseursParCommandes() const;
    int getTotalCommandes() const;
    QList<QString> getTopProduits(int limit = 5) const;
    QList<QString> getTopFournisseurs(int limit = 5) const;

    // ==================== UTILITAIRES ====================
    QString formaterNumeroTunisien(const QString &phone) const;
    void rafraichirDonnees();

    // ==================== TRI ====================
    QList<Fournisseur> trierParNom(bool croissant = true);
    QList<Fournisseur> trierParID(bool croissant = true);
    QList<Commande> trierCommandesParDate(bool croissant = true);

    // ==================== EXPORT ====================
    QString genererRapportHTML() const;
    QString genererRapportTexte() const;
    QString genererRapportCommandesHTML() const;
    QString genererRapportStatsHTML() const;
    QString genererGraphiqueCirculaireHTML(const QMap<QString, int> &data, const QString &titre) const;
    bool exporterPDF(const QString &fileName);

signals:
    void fournisseurAjoute(const Fournisseur &fournisseur);
    void fournisseurModifie(const Fournisseur &fournisseur);
    void fournisseurSupprime(const Fournisseur &fournisseur);
    void commandeAjoutee(const Commande &commande);
    void commandeModifiee(const Commande &commande);
    void commandeSupprimee(const Commande &commande);
    void erreurBDD(const QString &message);
    void donneesRafraichies();

private:
    QList<Fournisseur> fournisseurs;
    QList<Commande> commandes;

    // ==================== MÉTHODES PRIVÉES BDD ====================
    void chargerFournisseursDepuisBDD();
    void chargerCommandesDepuisBDD();
    bool sauvegarderFournisseurDansBDD(const Fournisseur &fournisseur);
    bool mettreAJourFournisseurDansBDD(int id, const Fournisseur &fournisseur);
    bool supprimerFournisseurDeBDD(int id);
    bool sauvegarderCommandeDansBDD(const Commande &commande);
    bool mettreAJourCommandeDansBDD(int id, const Commande &commande);
    bool supprimerCommandeDeBDD(int id);

    int getProchainIDFournisseur() const;
    int getProchainIDCommande() const;
};

#endif // FOURNISSEURMANAGER_H
