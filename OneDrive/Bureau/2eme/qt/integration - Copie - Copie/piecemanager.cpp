#include "piecemanager.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QDebug>
#include <QRegularExpression>
#include <QDateTime>
#include <algorithm>

PieceManager::PieceManager(QObject *parent) : QObject(parent)
{
    chargerPiecesDepuisBDD();
}
QList<Piece> PieceManager::rechercherPieces(const QString &critere)
{
    QList<Piece> resultats;
    QString critereLower = critere.toLower();

    for (const Piece &piece : pieces) {
        if (piece.reference.toLower().contains(critereLower) ||
            QString::number(piece.id).contains(critere) ||
            QString::number(piece.quantite).contains(critere)) {
            resultats.append(piece);
        }
    }

    return resultats;
}

QList<Piece> PieceManager::trierParReference(bool croissant)
{
    QList<Piece> piecesTriees = pieces;

    std::sort(piecesTriees.begin(), piecesTriees.end(),
              [croissant](const Piece &a, const Piece &b) {
                  if (croissant) {
                      return a.reference.toLower() < b.reference.toLower();
                  } else {
                      return a.reference.toLower() > b.reference.toLower();
                  }
              });

    return piecesTriees;
}

QList<Piece> PieceManager::trierParQuantite(bool croissant)
{
    QList<Piece> piecesTriees = pieces;

    std::sort(piecesTriees.begin(), piecesTriees.end(),
              [croissant](const Piece &a, const Piece &b) {
                  if (croissant) {
                      return a.quantite < b.quantite;
                  } else {
                      return a.quantite > b.quantite;
                  }
              });

    return piecesTriees;
}
// ==================== MÉTHODES CRUD ====================

bool PieceManager::ajouterPiece(const Piece &piece)
{
    qDebug() << "=== TENTATIVE AJOUT PIÈCE ===";
    qDebug() << "Référence:" << piece.reference;
    qDebug() << "Quantité:" << piece.quantite;
    qDebug() << "Prix:" << piece.prix;

    // Validation
    QStringList erreurs;
    if (!validerPiece(piece, erreurs)) {
        qDebug() << "❌ Validation échouée:" << erreurs;
        emit erreurBDD("Validation échouée: " + erreurs.join(", "));
        return false;
    }

    // Vérifier doublons
    if (referenceExists(piece.reference)) {
        qDebug() << "❌ Référence déjà existante:" << piece.reference;
        emit erreurBDD("Une pièce avec cette référence existe déjà");
        return false;
    }

    // Sauvegarder en BDD
    if (sauvegarderPieceDansBDD(piece)) {
        // Recharger depuis la BDD pour avoir l'ID généré
        chargerPiecesDepuisBDD();

        qDebug() << "✅ Pièce ajoutée avec succès";
        emit pieceAjoutee(piece);

        // Vérifier stock faible
        if (piece.quantite <= 5) {
            emit stockFaible(piece);
        }

        return true;
    }

    return false;
}

bool PieceManager::modifierPiece(int id, const Piece &nouvellePiece)
{
    qDebug() << "=== MODIFICATION PIÈCE ID:" << id << "===";

    // Validation
    QStringList erreurs;
    if (!validerPiece(nouvellePiece, erreurs)) {
        qDebug() << "❌ Validation échouée:" << erreurs;
        return false;
    }

    // Trouver la pièce
    int index = -1;
    for (int i = 0; i < pieces.size(); ++i) {
        if (pieces[i].id == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        qDebug() << "❌ Pièce non trouvée ID:" << id;
        return false;
    }

    // Vérifier référence dupliquée (exclure pièce actuelle)
    for (const Piece &piece : pieces) {
        if (piece.id != id && piece.reference == nouvellePiece.reference) {
            qDebug() << "❌ Référence déjà utilisée";
            return false;
        }
    }

    // Sauvegarder l'ancienne pièce pour rollback
    Piece anciennePiece = pieces[index];

    // Mettre à jour en BDD
    if (mettreAJourPieceDansBDD(id, nouvellePiece)) {
        // Mettre à jour localement
        pieces[index] = nouvellePiece;
        pieces[index].id = id;

        qDebug() << "✅ Pièce modifiée avec succès";
        emit pieceModifiee(nouvellePiece);

        // Vérifier stock faible
        if (nouvellePiece.quantite <= 5) {
            emit stockFaible(nouvellePiece);
        }

        return true;
    } else {
        // Rollback
        pieces[index] = anciennePiece;
        qDebug() << "❌ Échec modification BDD";
        return false;
    }
}

bool PieceManager::supprimerPiece(int id)
{
    qDebug() << "=== SUPPRESSION PIÈCE ID:" << id << "===";

    // Trouver la pièce
    int index = -1;
    Piece pieceASupprimer;

    for (int i = 0; i < pieces.size(); ++i) {
        if (pieces[i].id == id) {
            index = i;
            pieceASupprimer = pieces[i];
            break;
        }
    }

    if (index == -1) {
        qDebug() << "❌ Pièce non trouvée ID:" << id;
        return false;
    }

    // Supprimer de la BDD
    if (supprimerPieceDeBDD(id)) {
        pieces.removeAt(index);
        qDebug() << "✅ Pièce supprimée avec succès";
        emit pieceSupprimee(pieceASupprimer);
        return true;
    }

    qDebug() << "❌ Échec suppression BDD";
    return false;
}

Piece PieceManager::rechercherPiece(int id)
{
    for (const Piece &piece : pieces) {
        if (piece.id == id) {
            return piece;
        }
    }
    return Piece();
}

Piece PieceManager::rechercherPieceParReference(const QString &reference)
{
    QString refCleaned = reference.trimmed().toUpper();
    for (const Piece &piece : pieces) {
        if (piece.reference.trimmed().toUpper() == refCleaned) {
            return piece;
        }
    }
    return Piece();
}



QList<Piece> PieceManager::getToutesLesPieces() const
{
    return pieces;
}

// ==================== VALIDATION ====================

bool PieceManager::validerPiece(const Piece &piece, QStringList &erreurs) const
{
    erreurs.clear();

    // Validation référence
    if (piece.reference.isEmpty()) {
        erreurs << "La référence est obligatoire";
    } else if (piece.reference.length() < 2) {
        erreurs << "La référence doit contenir au moins 2 caractères";
    } else if (!validerReference(piece.reference)) {
        erreurs << "La référence contient des caractères invalides";
    }

    // Validation quantité
    if (!validerQuantite(piece.quantite)) {
        erreurs << "La quantité doit être un nombre positif";
    }

    // Validation prix
    if (!validerPrix(piece.prix)) {
        erreurs << "Le prix doit être un nombre positif";
    }

    return erreurs.isEmpty();
}

bool PieceManager::validerReference(const QString &reference) const
{
    return validerReferenceStatique(reference);
}

bool PieceManager::validerQuantite(int quantite) const
{
    return validerQuantiteStatique(quantite);
}

bool PieceManager::validerPrix(double prix) const
{
    return validerPrixStatique(prix);
}

bool PieceManager::validerReferenceStatique(const QString &reference)
{
    if (reference.isEmpty()) return false;

    // Référence : lettres, chiffres, tirets, underscore (2-50 caractères)
    QRegularExpression regex("^[A-Za-z0-9_-]{2,50}$");
    return regex.match(reference.trimmed()).hasMatch();
}

bool PieceManager::validerQuantiteStatique(int quantite)
{
    return quantite >= 0 && quantite <= 999999;
}

bool PieceManager::validerPrixStatique(double prix)
{
    return prix >= 0.0 && prix <= 999999.99;
}

// ==================== VÉRIFICATIONS ====================

bool PieceManager::pieceExists(const QString &reference)
{
    return referenceExists(reference);
}

bool PieceManager::referenceExists(const QString &reference)
{
    QString refCleaned = reference.trimmed().toUpper();
    for (const Piece &piece : pieces) {
        if (piece.reference.trimmed().toUpper() == refCleaned) {
            return true;
        }
    }
    return false;
}

// ==================== STATISTIQUES ====================

int PieceManager::getNombrePieces() const
{
    return pieces.size();
}

int PieceManager::getQuantiteTotale() const
{
    int total = 0;
    for (const Piece &piece : pieces) {
        total += piece.quantite;
    }
    return total;
}

double PieceManager::getValeurTotaleStock() const
{
    double total = 0.0;
    for (const Piece &piece : pieces) {
        total += piece.quantite * piece.prix;
    }
    return total;
}

double PieceManager::getPrixMoyen() const
{
    if (pieces.isEmpty()) return 0.0;

    double total = 0.0;
    for (const Piece &piece : pieces) {
        total += piece.prix;
    }
    return total / pieces.size();
}

QMap<QString, int> PieceManager::getStatistiquesStock() const
{
    QMap<QString, int> stats;
    stats["Stock élevé"] = 0;
    stats["Stock moyen"] = 0;
    stats["Stock faible"] = 0;
    stats["Rupture"] = 0;

    for (const Piece &piece : pieces) {
        if (piece.quantite == 0) {
            stats["Rupture"]++;
        } else if (piece.quantite <= 5) {
            stats["Stock faible"]++;
        } else if (piece.quantite <= 20) {
            stats["Stock moyen"]++;
        } else {
            stats["Stock élevé"]++;
        }
    }

    return stats;
}

QList<Piece> PieceManager::getPiecesStockFaible(int seuil) const
{
    QList<Piece> piecesStockFaible;
    for (const Piece &piece : pieces) {
        if (piece.quantite <= seuil) {
            piecesStockFaible.append(piece);
        }
    }
    return piecesStockFaible;
}

// ==================== UTILITAIRES ====================

QString PieceManager::formaterPrix(double prix) const
{
    return QString::number(prix, 'f', 2) + " €";
}

QString PieceManager::getStatutStock(int quantite) const
{
    if (quantite == 0) return "Rupture";
    if (quantite <= 5) return "Stock faible";
    if (quantite <= 20) return "Stock moyen";
    return "Stock élevé";
}

// ==================== TRI ====================





QList<Piece> PieceManager::trierParPrix(bool croissant)
{
    QList<Piece> piecesTries = pieces;
    std::sort(piecesTries.begin(), piecesTries.end(),
              [croissant](const Piece &a, const Piece &b) {
                  return croissant ? (a.prix < b.prix) : (a.prix > b.prix);
              });
    return piecesTries;
}

// ==================== EXPORT ====================

QString PieceManager::genererRapportHTML() const
{
    QString html;
    html += "<html><head><title>Rapport Pièces</title>";
    html += "<style>";
    html += "body { font-family: Arial; margin: 20px; }";
    html += "h1 { color: #2c3e50; }";
    html += "table { width: 100%; border-collapse: collapse; margin: 20px 0; }";
    html += "th, td { border: 1px solid #ddd; padding: 12px; text-align: left; }";
    html += "th { background-color: #3498db; color: white; }";
    html += "tr:nth-child(even) { background-color: #f2f2f2; }";
    html += ".stats { background-color: #ecf0f1; padding: 15px; border-radius: 5px; }";
    html += ".rupture { color: red; font-weight: bold; }";
    html += ".faible { color: orange; font-weight: bold; }";
    html += "</style></head><body>";

    html += "<h1>📊 Rapport des Pièces</h1>";
    html += QString("<p>Généré le: %1</p>").arg(QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"));

    // Statistiques
    html += "<div class='stats'>";
    html += "<h3>📈 Statistiques Globales</h3>";
    html += QString("<p><strong>Total pièces:</strong> %1</p>").arg(getNombrePieces());
    html += QString("<p><strong>Quantité totale:</strong> %1 unités</p>").arg(getQuantiteTotale());
    html += QString("<p><strong>Valeur totale:</strong> %1</p>").arg(formaterPrix(getValeurTotaleStock()));
    html += QString("<p><strong>Prix moyen:</strong> %1</p>").arg(formaterPrix(getPrixMoyen()));

    QMap<QString, int> stats = getStatistiquesStock();
    html += "<h4>Répartition du stock:</h4>";
    for (auto it = stats.begin(); it != stats.end(); ++it) {
        html += QString("<p>• %1: <strong>%2</strong></p>").arg(it.key()).arg(it.value());
    }
    html += "</div>";

    // Tableau des pièces
    html += "<h3>📦 Inventaire des Pièces</h3>";
    html += "<table>";
    html += "<tr><th>ID</th><th>Référence</th><th>Quantité</th><th>Prix</th><th>Valeur</th><th>Statut</th></tr>";

    for (const Piece &piece : pieces) {
        QString statutClass = "";
        if (piece.quantite == 0) statutClass = "rupture";
        else if (piece.quantite <= 5) statutClass = "faible";

        html += QString("<tr>");
        html += QString("<td>%1</td>").arg(piece.id);
        html += QString("<td>%1</td>").arg(piece.reference);
        html += QString("<td class='%1'>%2</td>").arg(statutClass).arg(piece.quantite);
        html += QString("<td>%1</td>").arg(formaterPrix(piece.prix));
        html += QString("<td>%1</td>").arg(formaterPrix(piece.quantite * piece.prix));
        html += QString("<td class='%1'>%2</td>").arg(statutClass).arg(getStatutStock(piece.quantite));
        html += QString("</tr>");
    }

    html += "</table>";
    html += "</body></html>";

    return html;
}

QString PieceManager::genererRapportTexte() const
{
    QString rapport;
    rapport += "📊 RAPPORT DES PIÈCES\n";
    rapport += "====================\n\n";
    rapport += QString("Généré le: %1\n\n").arg(QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"));

    // Statistiques
    rapport += "📈 STATISTIQUES GLOBALES\n";
    rapport += QString("Total pièces: %1\n").arg(getNombrePieces());
    rapport += QString("Quantité totale: %1 unités\n").arg(getQuantiteTotale());
    rapport += QString("Valeur totale: %1\n").arg(formaterPrix(getValeurTotaleStock()));
    rapport += QString("Prix moyen: %1\n\n").arg(formaterPrix(getPrixMoyen()));

    // Liste des pièces
    rapport += "📦 INVENTAIRE\n";
    rapport += "============\n\n";

    for (const Piece &piece : pieces) {
        rapport += QString("ID: %1 | Réf: %2 | Qté: %3 | Prix: %4 | Valeur: %5 | Statut: %6\n")
                       .arg(piece.id)
                       .arg(piece.reference)
                       .arg(piece.quantite)
                       .arg(formaterPrix(piece.prix))
                       .arg(formaterPrix(piece.quantite * piece.prix))
                       .arg(getStatutStock(piece.quantite));
    }

    return rapport;
}

// ==================== RAFRAÎCHISSEMENT ====================

void PieceManager::rafraichirDonnees()
{
    chargerPiecesDepuisBDD();
    qDebug() << "🔄 Données pièces rafraîchies -" << pieces.size() << "pièces";
}

// ==================== BASE DE DONNÉES ====================

void PieceManager::chargerPiecesDepuisBDD()
{
    pieces.clear();

    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");
    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ Base de données non disponible";
        return;
    }

    QSqlQuery query(db);
    QString sql = "SELECT ID_PIECE, REFERENCE, QUANTITE, PRIX FROM PIECES ORDER BY ID_PIECE";

    if (query.exec(sql)) {
        int count = 0;
        while (query.next()) {
            Piece piece;
            piece.id = query.value(0).toInt();
            piece.reference = query.value(1).toString();
            piece.quantite = query.value(2).toInt();
            piece.prix = query.value(3).toDouble();

            pieces.append(piece);
            count++;
        }
        qDebug() << "✅" << count << "pièces chargées depuis la base";
    } else {
        qDebug() << "❌ Erreur chargement pièces:" << query.lastError().text();
    }
}

bool PieceManager::sauvegarderPieceDansBDD(const Piece &piece)
{
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");
    if (!db.isValid() || !db.isOpen()) {
        emit erreurBDD("BDD non disponible");
        return false;
    }

    if (!db.transaction()) {
        emit erreurBDD("Transaction impossible");
        return false;
    }

    QSqlQuery query(db);
    query.prepare("INSERT INTO PIECES (REFERENCE, QUANTITE, PRIX) VALUES (:ref, :qte, :prix)");
    query.bindValue(":ref", piece.reference.trimmed());
    query.bindValue(":qte", piece.quantite);
    query.bindValue(":prix", piece.prix);

    if (!query.exec()) {
        qDebug() << "❌ Erreur insertion:" << query.lastError().text();
        db.rollback();
        emit erreurBDD("Erreur insertion: " + query.lastError().text());
        return false;
    }

    if (!db.commit()) {
        qDebug() << "❌ Erreur commit:" << db.lastError().text();
        db.rollback();
        emit erreurBDD("Erreur commit: " + db.lastError().text());
        return false;
    }

    return true;
}

bool PieceManager::mettreAJourPieceDansBDD(int pieceId, const Piece &piece)
{
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");
    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ BDD non disponible";
        return false;
    }

    QSqlQuery query(db);
    query.prepare("UPDATE PIECES SET REFERENCE = :ref, QUANTITE = :qte, PRIX = :prix WHERE ID_PIECE = :id");
    query.bindValue(":ref", piece.reference.trimmed());
    query.bindValue(":qte", piece.quantite);
    query.bindValue(":prix", piece.prix);
    query.bindValue(":id", pieceId);

    if (query.exec()) {
        int rowsAffected = query.numRowsAffected();
        if (rowsAffected > 0) {
            qDebug() << "✅ Pièce mise à jour - ID:" << pieceId;
            return true;
        } else {
            qDebug() << "⚠️ Aucune pièce mise à jour";
            return false;
        }
    } else {
        qDebug() << "❌ Erreur mise à jour:" << query.lastError().text();
        return false;
    }
}

bool PieceManager::supprimerPieceDeBDD(int pieceId)
{
    QSqlDatabase db = QSqlDatabase::database("Source_Projet2A");
    if (!db.isValid() || !db.isOpen()) {
        qDebug() << "❌ BDD non disponible";
        return false;
    }

    QSqlQuery query(db);
    query.prepare("DELETE FROM PIECES WHERE ID_PIECE = :id");
    query.bindValue(":id", pieceId);

    if (query.exec()) {
        int rowsAffected = query.numRowsAffected();
        if (rowsAffected > 0) {
            qDebug() << "✅ Pièce supprimée - ID:" << pieceId;
            return true;
        } else {
            qDebug() << "⚠️ Aucune pièce supprimée";
            return false;
        }
    } else {
        qDebug() << "❌ Erreur suppression:" << query.lastError().text();
        return false;
    }
}
