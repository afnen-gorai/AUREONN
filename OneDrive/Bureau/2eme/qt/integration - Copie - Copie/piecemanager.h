#ifndef PIECEMANAGER_H
#define PIECEMANAGER_H

#include <QObject>
#include <QList>
#include <QMap>
#include <QString>

struct Piece {
    int id = 0;
    QString reference = QString();
    int quantite = 0;
    double prix = 0.0;

    // Constructeur par défaut
    Piece() = default;

    // Constructeur avec paramètres (sans ID)
    Piece(const QString &ref, int qte, double p)
        : id(0), reference(ref), quantite(qte), prix(p) {}

    // Constructeur avec ID
    Piece(int i, const QString &ref, int qte, double p)
        : id(i), reference(ref), quantite(qte), prix(p) {}

    // Méthode de validation
    bool isValid() const {
        return !reference.isEmpty() && quantite >= 0 && prix >= 0.0;
    }
};

class PieceManager : public QObject
{
    Q_OBJECT

public:
    explicit PieceManager(QObject *parent = nullptr);


    // ==================== MÉTHODES CRUD ====================
    bool ajouterPiece(const Piece &piece);
    bool modifierPiece(int id, const Piece &nouvellePiece);
    bool supprimerPiece(int id);
    Piece rechercherPiece(int id);
    Piece rechercherPieceParReference(const QString &reference);
    QList<Piece> rechercherPieces(const QString &critere);
    QList<Piece> getToutesLesPieces() const;

    // ==================== VALIDATION ====================
    bool validerPiece(const Piece &piece, QStringList &erreurs) const;
    bool validerReference(const QString &reference) const;
    bool validerQuantite(int quantite) const;
    bool validerPrix(double prix) const;

    // ==================== VÉRIFICATIONS ====================
    bool pieceExists(const QString &reference);
    bool referenceExists(const QString &reference);

    // ==================== STATISTIQUES ====================
    int getNombrePieces() const;
    int getQuantiteTotale() const;
    double getValeurTotaleStock() const;
    double getPrixMoyen() const;
    QMap<QString, int> getStatistiquesStock() const;
    QList<Piece> getPiecesStockFaible(int seuil = 5) const;

    // ==================== UTILITAIRES ====================
    QString formaterPrix(double prix) const;
    QString getStatutStock(int quantite) const;

    // ==================== TRI ====================
    QList<Piece> trierParReference(bool croissant = true);
    QList<Piece> trierParQuantite(bool croissant = true);
    QList<Piece> trierParPrix(bool croissant = true);

    // ==================== EXPORT ====================
    QString genererRapportHTML() const;
    QString genererRapportTexte() const;

    // ==================== RAFRAÎCHISSEMENT ====================
    void rafraichirDonnees();

signals:
    void pieceAjoutee(const Piece &piece);
    void pieceModifiee(const Piece &piece);
    void pieceSupprimee(const Piece &piece);
    void stockFaible(const Piece &piece);
    void erreurBDD(const QString &message);

private:
    QList<Piece> pieces;

    // ==================== MÉTHODES PRIVÉES ====================
    void chargerPiecesDepuisBDD();
    bool sauvegarderPieceDansBDD(const Piece &piece);
    bool mettreAJourPieceDansBDD(int pieceId, const Piece &piece);
    bool supprimerPieceDeBDD(int pieceId);

    // Méthodes statiques de validation
    static bool validerReferenceStatique(const QString &reference);
    static bool validerQuantiteStatique(int quantite);
    static bool validerPrixStatique(double prix);
};

#endif // PIECEMANAGER_H
