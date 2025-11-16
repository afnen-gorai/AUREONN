#include "connection.h"
#include <QMessageBox>
#include <QDebug>
#include <QSqlError>

Connection::Connection()
{
}

bool Connection::createconnect()
{
    bool test = false;

    if (QSqlDatabase::contains("qt_sql_default_connection")) {
        QSqlDatabase::removeDatabase("qt_sql_default_connection");
    }

    db = QSqlDatabase::addDatabase("QODBC");
    db.setDatabaseName("Source_Projet2A");
    db.setUserName("system");
    db.setPassword("hedi1234");

    qDebug() << "🔌 Connexion avec SYSTEM...";

    if (db.open()) {
        test = true;
        qDebug() << "✅ Connexion Oracle réussie avec SYSTEM!";

        // TEST COMPLET de la table EMPLOYES
        QSqlQuery query(db);

        // 1. Vérifier si la table existe
        if (query.exec("SELECT COUNT(*) FROM USER_TABLES WHERE TABLE_NAME = 'EMPLOYES'")) {
            if (query.next()) {
                int tableExists = query.value(0).toInt();
                qDebug() << "📋 Table EMPLOYES existe:" << (tableExists > 0 ? "OUI" : "NON");
            }
        }

        // 2. Compter les employés
        if (query.exec("SELECT COUNT(*) FROM system.EMPLOYES")) {
            if (query.next()) {
                int count = query.value(0).toInt();
                qDebug() << "👥 Nombre d'employés dans system.EMPLOYES:" << count;

                // 3. Si count = 0 mais que vous voyez des données, il y a un problème de session
                if (count == 0) {
                    qDebug() << "⚠️  Table vide dans Qt mais pleine dans SQL*Plus - Problème de session!";

                    // Essayer de voir ce qu'il y a vraiment
                    if (query.exec("SELECT ID_EMPLOYEE, NOM FROM system.EMPLOYES WHERE ROWNUM <= 5")) {
                        qDebug() << "🔍 Tentative d'affichage des 5 premiers employés:";
                        while (query.next()) {
                            int id = query.value(0).toInt();
                            QString nom = query.value(1).toString();
                            qDebug() << "   - ID:" << id << "Nom:" << nom;
                        }
                    } else {
                        qDebug() << "❌ Impossible de lire les données:" << query.lastError().text();
                    }
                }
            }
        } else {
            qDebug() << "❌ Erreur accès system.EMPLOYES:" << query.lastError().text();
        }

    } else {
        qDebug() << "❌ Échec connexion:" << db.lastError().text();
    }

    return test;
}
bool Connection::testerRequete()
{
    if (!db.isOpen()) {
        qDebug() << "❌ Base non ouverte pour le test";
        return false;
    }

    QSqlQuery query(db);
    query.setForwardOnly(true);

    if (query.exec("SELECT 1 FROM DUAL")) {
        if (query.next()) {
            qDebug() << "✅ Requête TEST réussie - Oracle répond!";
            return true;
        }
    } else {
        qDebug() << "❌ Erreur requête TEST:" << query.lastError().text();
    }
    return false;
}

void Connection::verifierTablesExistantes()
{
    QSqlQuery query(db);
    query.setForwardOnly(true);

    if (query.exec("SELECT COUNT(*) FROM USER_TABLES WHERE TABLE_NAME = 'EMPLOYES'")) {
        if (query.next()) {
            int tableExists = query.value(0).toInt();
            if (tableExists > 0) {
                qDebug() << "✅ Table EMPLOYES trouvée";
                verifierSequenceExistante();
            } else {
                qDebug() << "❌ Table EMPLOYES non trouvée";
                QMessageBox::information(nullptr, "Information",
                                         "La table EMPLOYES n'existe pas.\n"
                                         "L'application utilisera le mode démonstration.");
            }
        }
    } else {
        qDebug() << "❌ Erreur vérification table:" << query.lastError().text();
    }
}

void Connection::verifierSequenceExistante()
{
    QSqlQuery query(db);
    query.setForwardOnly(true);

    if (query.exec("SELECT COUNT(*) FROM USER_SEQUENCES WHERE SEQUENCE_NAME = 'SEQ_EMPLOYES'")) {
        if (query.next()) {
            int seqExists = query.value(0).toInt();
            if (seqExists > 0) {
                qDebug() << "✅ Séquence SEQ_EMPLOYES trouvée";
            } else {
                qDebug() << "⚠️ Séquence SEQ_EMPLOYES non trouvée";
            }
        }
    }
}
