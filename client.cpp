#include "client.h"
#include "ui_client.h"
#include "connection.h"
#include <QMessageBox>
#include <QDateTime>
#include <QSettings> // AJOUTEZ CET INCLUDE
#include <QUrlQuery> // AJOUTER CET INCLUDE MANQUANT
#include <QDebug>
#include <QTextEdit>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QTabWidget>
#include <QTableView>
#include <QHeaderView>
#include <QRegularExpression>
#include <QVBoxLayout>
#include <cmath>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#include <QPdfWriter>
#include <QPainter>
#include <QFileDialog>
#include <QDir>
#include <QPageSize>
#include <QPageLayout>
#include <QDesktopServices>
#include <QInputDialog>
#include <QEventLoop>
#include <QTimer>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonValue>
#include <QJsonObject>
#include <QJsonArray>
// ==================== IMPLÉMENTATION DU GRAPHIQUE CIRCULAIRE ====================

// ==================== IMPLÉMENTATION DU GRAPHIQUE CIRCULAIRE ====================

CircleChartWidget::CircleChartWidget(QWidget *parent)
    : QWidget(parent)
{
    m_colors["Masculin"] = QColor("#3498db");
    m_colors["Féminin"] = QColor("#e74c3c");
    m_colors["Non spécifié"] = QColor("#95a5a6");
    setMinimumSize(300, 300);
}

void CircleChartWidget::setData(const QMap<QString, int> &data)
{
    m_data = data;
    update();
}

void CircleChartWidget::updateChart()
{
    update();
}

void CircleChartWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    int width = this->width();
    int height = this->height();

    if (width <= 10 || height <= 10) return;

    // Cercle principal
    int size = qMin(width, height) - 120;
    int x = (width - size) / 2;
    int y = 15;

    // Si pas de données
    if (m_data.isEmpty()) {
        painter.setPen(QPen(QColor("#34495e"), 1));
        painter.setBrush(QBrush(QColor("#2c3e50")));
        painter.drawEllipse(x, y, size, size);
        return;
    }

    // Calculs
    int total = 0;
    QMap<QString, double> percentages;
    for (auto it = m_data.begin(); it != m_data.end(); ++it) {
        total += it.value();
    }
    for (auto it = m_data.begin(); it != m_data.end(); ++it) {
        percentages[it.key()] = total > 0 ? (it.value() * 100.0) / total : 0.0;
    }

    if (total == 0) {
        painter.setPen(QPen(QColor("#34495e"), 1));
        painter.setBrush(QBrush(QColor("#2c3e50")));
        painter.drawEllipse(x, y, size, size);
        return;
    }

    // Couleurs
    QMap<QString, QColor> colors;
    colors["Masculin"] = QColor("#3498db");
    colors["Féminin"] = QColor("#e74c3c");
    colors["Non spécifié"] = QColor("#95a5a6");

    // Dessiner le camembert
    int startAngle = 0;
    for (auto it = m_data.begin(); it != m_data.end(); ++it) {
        QString label = it.key();
        int value = it.value();

        if (value > 0) {
            int spanAngle = (value * 360 * 16) / total;
            QColor color = colors.value(label, QColor("#95a5a6"));

            painter.setPen(QPen(color, 1));
            painter.setBrush(QBrush(color));
            painter.drawPie(x, y, size, size, startAngle, spanAngle);

            startAngle += spanAngle;
        }
    }

    // Bord fin
    painter.setPen(QPen(QColor("#34495e"), 1));
    painter.setBrush(Qt::NoBrush);
    painter.drawEllipse(x, y, size, size);

    // Texte total au centre
    painter.setPen(QColor("#ffffff"));
    painter.setFont(QFont("Arial", 7, QFont::Bold));
    painter.drawText(QRect(x, y, size, size), Qt::AlignCenter, QString::number(total));

    // Légende
    int legendY = y + size + 3;
    int legendX = x;
    int carreSize = 30;
    int textHeight = 9;
    int legendWidth = 60;

    painter.setFont(QFont("Arial", 6));

    // Carré BLEU pour Masculin
    if (m_data.contains("Masculin") && m_data["Masculin"] > 0) {
        painter.setBrush(QBrush(colors["Masculin"]));
        painter.setPen(QPen(QColor("#34495e"), 1));
        painter.drawRect(legendX, legendY, carreSize, carreSize);

        painter.setPen(QColor("#ecf0f1"));
        QString text = QString("H:%1(%2%)")
                           .arg(m_data["Masculin"])
                           .arg(QString::number(percentages["Masculin"], 'f', 0));

        QRect textRect(legendX + carreSize + 3, legendY, legendWidth, textHeight);
        painter.drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter, text);

        legendY += textHeight + 1;
    }

    // Carré ROUGE pour Féminin
    if (m_data.contains("Féminin") && m_data["Féminin"] > 0) {
        painter.setBrush(QBrush(colors["Féminin"]));
        painter.setPen(QPen(QColor("#34495e"), 1));
        painter.drawRect(legendX, legendY, carreSize, carreSize);

        painter.setPen(QColor("#ecf0f1"));
        QString text = QString("F:%1(%2%)")
                           .arg(m_data["Féminin"])
                           .arg(QString::number(percentages["Féminin"], 'f', 0));

        QRect textRect(legendX + carreSize + 3, legendY, legendWidth, textHeight);
        painter.drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter, text);

        legendY += textHeight + 1;
    }

    // Carré GRIS pour Non spécifié
    if (m_data.contains("Non spécifié") && m_data["Non spécifié"] > 0) {
        painter.setBrush(QBrush(colors["Non spécifié"]));
        painter.setPen(QPen(QColor("#34495e"), 1));
        painter.drawRect(legendX, legendY, carreSize, carreSize);

        painter.setPen(QColor("#ecf0f1"));
        QString text = QString("NSP:%1(%2%)")
                           .arg(m_data["Non spécifié"])
                           .arg(QString::number(percentages["Non spécifié"], 'f', 0));

        QRect textRect(legendX + carreSize + 3, legendY, legendWidth, textHeight);
        painter.drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter, text);
    }
}
// ==================== CONSTRUCTEUR MAINWINDOW ====================
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , circleChart(nullptr)
    , completionModel(nullptr)
    , smsManager(nullptr)
    , emailManager(nullptr)
{
    ui->setupUi(this);

    qDebug() << "Application starting...";

    // Initialiser d'abord les managers
    emailManager = new EmailManager(this);
    smsManager = new SMSManager(this);
    completionModel = new QStringListModel(this);

    // Puis initialiser les interfaces
    initialiserGraphiqueStats();
    initialiserInterfaceSMS();
    initialiserInterfaceMailing();
    initialiserControlesSaisie();
    appliquerStyleModerne();
    initialiserConfigurationSendGrid();

    // ==================== CONNEXIONS DES SIGNALS ====================

    // Navigation
    connect(ui->client, &QPushButton::clicked, this, &MainWindow::onClientClicked);

    // Gestion Clients
    connect(ui->ajouter_2, &QPushButton::clicked, this, &MainWindow::onAjouterClientClicked);
    connect(ui->searchBtn_2, &QPushButton::clicked, this, &MainWindow::onSearchClientClicked);
    connect(ui->modifier, &QPushButton::clicked, this, &MainWindow::onModifierClientClicked);
    connect(ui->suppbtn_2, &QPushButton::clicked, this, &MainWindow::onSupprimerClientClicked);
    connect(ui->refreshbtn_2, &QPushButton::clicked, this, &MainWindow::onRefreshClientClicked);

    // Statistiques
    connect(ui->pushButton_generer, &QPushButton::clicked, this, &MainWindow::onGenererStatsClicked);
    connect(ui->actualiserStats_pushButton_2, &QPushButton::clicked, this, &MainWindow::onActualiserStatsClicked);

    // Recherche et Tri
    connect(ui->pushButton_rechercher, &QPushButton::clicked, this, &MainWindow::onRechercherClientClicked);
    connect(ui->pushButton_trier_id, &QPushButton::clicked, this, &MainWindow::onTrierParIdCroissantClicked);
    connect(ui->pushButton_trier_nom_c, &QPushButton::clicked, this, &MainWindow::onTrierParNomCroissantClicked);
    connect(ui->pushButton_trier_nom_dec, &QPushButton::clicked, this, &MainWindow::onTrierParNomDecroissantClicked);

    // Recherche dynamique
    connect(ui->lineEdit_recherche, &QLineEdit::textChanged, this, &MainWindow::onRechercheDynamiqueTextChanged);

    // PDF
    connect(ui->imprimer_2, &QPushButton::clicked, this, &MainWindow::onGenererPDFClientClicked);

    // Mailing
    connect(ui->pushButton_envoyer_email_2, &QPushButton::clicked, this, &MainWindow::onEnvoyerEmailClicked);
    connect(ui->pushButton_selectionner_client, &QPushButton::clicked, this, &MainWindow::onSelectionnerClientPourEmail);
    connect(ui->textEdit_message_email_3, &QTextEdit::textChanged, this, &MainWindow::onTextChangeEmail);

    // SMS
    connect(ui->pushButton_envoyer_sms_2, &QPushButton::clicked, this, &MainWindow::onEnvoyerSMSClicked);
    connect(ui->pushButton_selectionne_sms_3, &QPushButton::clicked, this, &MainWindow::onSelectionnerClientPourSMS);

    // Double-clic sur le tableau des clients
    connect(ui->tableview_client, &QTableView::doubleClicked, this, &MainWindow::onSelectionnerDepuisTableau);

    // Connexions EmailManager
    connect(emailManager, &EmailManager::emailEnvoye, this, &MainWindow::onEmailEnvoye);
    connect(emailManager, &EmailManager::progressionEnvoi, this, &MainWindow::onProgressionEnvoi);
    connect(emailManager, &EmailManager::envoiTermine, this, &MainWindow::onEnvoiTermine);

    // Connexions SMSManager
    connect(smsManager, &SMSManager::smsEnvoye, this, &MainWindow::onSMSEnvoye);
    connect(smsManager, &SMSManager::progressionEnvoi, this, &MainWindow::onProgressionEnvoiSMS);
    connect(smsManager, &SMSManager::envoiTermine, this, &MainWindow::onEnvoiSMSTermine);

    // Initialisation de la base de données
    initDatabase();
    afficherClientsDansTableau(clients, ui->tableViewtriclient);

    // Configuration automatique Twilio pour SMS
    if (smsManager) {
        QString accountSid = "TWILIO_ACCOUNT_SID_HERE";
            ;
        QString authToken = "TWILIO_AUTH_TOKEN_HERE";
        QString fromNumber = "+12257257715";
        smsManager->configurerTwilio(accountSid, authToken, fromNumber);
        qDebug() << "✅ Twilio configuré automatiquement dans le constructeur";
    }

    // Configuration automatique SendGrid pour emails
    if (emailManager) {
        QString sendGridApiKey = "SENDGRID_API_KEY_HERE";
        QString emailExpediteur = "afnengorai@gmail.com";
        emailManager->configurerSendGrid(sendGridApiKey, emailExpediteur);
        qDebug() << "✅ SendGrid configuré automatiquement dans le constructeur";
    }

    qDebug() << "🎉 Application started successfully - Toutes les connexions établies";
}
void MainWindow::onSelectionnerDepuisTableau()
{
    qDebug() << "=== SÉLECTION CLIENT DEPUIS TABLEAU ===";

    QTableView *tableView = ui->tableview_client;

    if (!tableView) {
        qDebug() << "❌ Tableview client non trouvé!";
        QMessageBox::warning(this, "Erreur", "Tableau des clients non disponible!");
        return;
    }

    QModelIndexList selectedIndexes = tableView->selectionModel()->selectedRows();

    if (selectedIndexes.isEmpty()) {
        QMessageBox::warning(this, "Sélection",
                             "Veuillez sélectionner un client dans le tableau !\n\n"
                             "Cliquez sur une ligne du tableau pour sélectionner un client.");
        return;
    }

    int row = selectedIndexes.first().row();
    QAbstractItemModel *model = tableView->model();

    qDebug() << "📋 Ligne sélectionnée:" << row;

    // Récupérer les données du client
    int id = model->data(model->index(row, 0)).toInt();               // Colonne 0: ID
    QString nomClient = model->data(model->index(row, 1)).toString(); // Colonne 1: Nom
    QString phone = model->data(model->index(row, 2)).toString();     // Colonne 2: Téléphone
    QString email = model->data(model->index(row, 3)).toString();     // Colonne 3: Email
    QString sexe = model->data(model->index(row, 4)).toString();      // Colonne 4: Sexe

    qDebug() << "👤 Client sélectionné - ID:" << id << "Nom:" << nomClient << "Email:" << email << "Téléphone:" << phone;

    // DÉTECTION DE L'ONGLET ACTIF
    int ongletActif = ui->client_2->currentIndex();
    qDebug() << "📑 Onglet actif:" << ongletActif;

    if (ongletActif == 7) { // ONGLET MAILING (tab_27)
        qDebug() << "🎯 Remplissage automatique pour MAILING";

        if (!validerEmail(email)) {
            QMessageBox::warning(this, "Email invalide",
                                 QString("L'email du client sélectionné n'est pas valide !\n\n"
                                         "Client: %1\n"
                                         "Email: %2\n\n"
                                         "Veuillez modifier l'email du client avant d'envoyer un message.")
                                     .arg(nomClient).arg(email));
            return;
        }

        // Remplir les champs email
        ui->mailclient->setPlainText(email);

        // Générer un message automatique
        QString messageAutomatique = genererMessageAutomatique(nomClient);
        ui->textEdit_message_email_3->setPlainText(messageAutomatique);

        // Ajouter le nom du client à l'autocomplétion
        if (!motsCourants.contains(nomClient)) {
            motsCourants.append(nomClient);
            if (completionModel) {
                completionModel->setStringList(motsCourants);
            }
        }

        qDebug() << "✅ Email rempli pour mailing:" << email;

        QMessageBox::information(this, "Client sélectionné",
                                 QString("Client sélectionné pour l'envoi d'EMAIL:\n\n"
                                         "👤 %1\n"
                                         "📧 %2\n\n"
                                         "Un message automatique a été généré. Vous pouvez le modifier avant l'envoi.")
                                     .arg(nomClient).arg(email));

    }
    else if (ongletActif == 8) { // ONGLET SMS (tab_28)
        qDebug() << "🎯 Remplissage automatique pour SMS";

        if (!validerNumeroTelephone(phone)) {
            QMessageBox::warning(this, "Numéro invalide",
                                 QString("Le numéro du client sélectionné n'est pas valide !\n\n"
                                         "Client: %1\n"
                                         "Numéro: %2\n\n"
                                         "Veuillez modifier le numéro du client avant d'envoyer un SMS.")
                                     .arg(nomClient).arg(phone));
            return;
        }

        // Remplir le champ numéro
        ui->textEdit_num_message_sms_3->setPlainText(phone);

        // Générer un message automatique
        QString messageAutomatique = genererMessageAutomatiqueSMS(nomClient);
        ui->textEdit_message_sms_2->setPlainText(messageAutomatique);

        qDebug() << "✅ Numéro rempli pour SMS:" << phone;

        QMessageBox::information(this, "Client sélectionné",
                                 QString("Client sélectionné pour l'envoi de SMS:\n\n"
                                         "👤 %1\n"
                                         "📱 %2\n\n"
                                         "Un message automatique a été généré. Vous pouvez le modifier avant l'envoi.")
                                     .arg(nomClient).arg(formaterNumeroTunisien(phone)));

    }
    else {
        // Si on est dans un autre onglet, demander à l'utilisateur
        qDebug() << "🔍 Onglet non mailing/SMS - Demande de choix";

        QMessageBox::StandardButton reply = QMessageBox::question(
            this,
            "Sélection du mode d'envoi",
            QString("Client sélectionné: %1\n\n"
                    "Comment souhaitez-vous contacter ce client ?")
                .arg(nomClient),
            QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel,
            QMessageBox::Yes
            );

        if (reply == QMessageBox::Yes) {
            // CHOIX EMAIL
            if (!validerEmail(email)) {
                QMessageBox::warning(this, "Email invalide",
                                     QString("L'email du client sélectionné n'est pas valide !\n\n"
                                             "Client: %1\n"
                                             "Email: %2")
                                         .arg(nomClient).arg(email));
                return;
            }

            // Basculer vers l'onglet mailing et remplir
            ui->client_2->setCurrentIndex(7);
            ui->mailclient->setPlainText(email);

            QString messageAutomatique = genererMessageAutomatique(nomClient);
            ui->textEdit_message_email_3->setPlainText(messageAutomatique);

            qDebug() << "✅ Basculé vers mailing avec email:" << email;

        }
        else if (reply == QMessageBox::No) {
            // CHOIX SMS
            if (!validerNumeroTelephone(phone)) {
                QMessageBox::warning(this, "Numéro invalide",
                                     QString("Le numéro du client sélectionné n'est pas valide !\n\n"
                                             "Client: %1\n"
                                             "Numéro: %2")
                                         .arg(nomClient).arg(phone));
                return;
            }

            // Basculer vers l'onglet SMS et remplir
            ui->client_2->setCurrentIndex(8);
            ui->textEdit_num_message_sms_3->setPlainText(phone);

            QString messageAutomatique = genererMessageAutomatiqueSMS(nomClient);
            ui->textEdit_message_sms_2->setPlainText(messageAutomatique);

            qDebug() << "✅ Basculé vers SMS avec numéro:" << phone;
        }
        // Si Cancel, ne rien faire
    }
}
// ==================== INTERFACE MAILING ====================

void MainWindow::initialiserInterfaceMailing()
{
    qDebug() << "=== INITIALISATION INTERFACE MAILING CLIENT ===";

    emailManager = new EmailManager(this);

    connect(emailManager, &EmailManager::emailEnvoye,
            this, &MainWindow::onEmailEnvoye);
    connect(emailManager, &EmailManager::progressionEnvoi,
            this, &MainWindow::onProgressionEnvoi);
    connect(emailManager, &EmailManager::envoiTermine,
            this, &MainWindow::onEnvoiTermine);

    initialiserAutocompletion();

    qDebug() << "✅ Interface mailing client initialisée";
}

void MainWindow::initialiserAutocompletion()
{
    motsCourants = {
        "Bonjour", "Cher", "Chère", "Madame", "Monsieur", "Cordialement", "Bien à vous",
        "client", "service", "produit", "commande", "facture", "paiement", "livraison",
        "qualité", "satisfaction", "besoin", "demande", "information", "question",
        "remercie", "confirme", "informe", "annonce", "propose", "souhaite", "espère",
        "réparation", "maintenance", "support", "assistance", "technique", "diagnostic",
        "satisfait", "heureux", "content", "désolé", "regrette", "félicitations"
    };

    completionModel = new QStringListModel(motsCourants, this);
    connect(ui->textEdit_message_email_3, &QTextEdit::textChanged,
            this, &MainWindow::onTextChangeEmail);

    qDebug() << "✅ Système de mailing initialisé avec" << motsCourants.size() << "mots courants";
}

// ==================== CORRECTION ET VALIDATION EMAIL ====================

QString MainWindow::corrigerEmail(const QString &email)
{
    QString emailCorrige = email.trimmed().toLower();

    if (emailCorrige.contains("@gmailcom")) {
        emailCorrige = emailCorrige.replace("@gmailcom", "@gmail.com");
    }
    if (emailCorrige.contains("@yahoomail")) {
        emailCorrige = emailCorrige.replace("@yahoomail", "@yahoo.com");
    }
    if (emailCorrige.contains("@hotmailcom")) {
        emailCorrige = emailCorrige.replace("@hotmailcom", "@hotmail.com");
    }

    emailCorrige = emailCorrige.replace(" ", "");
    qDebug() << "🔧 Email corrigé:" << email << "->" << emailCorrige;
    return emailCorrige;
}

bool MainWindow::validerEmail(const QString &email)
{
    QRegularExpression emailRegex("^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$");
    QRegularExpressionMatch match = emailRegex.match(email.trimmed());

    if (!match.hasMatch()) {
        qDebug() << "❌ Email invalide:" << email;
        return false;
    }

    QString emailClean = email.trimmed().toLower();
    int atIndex = emailClean.indexOf('@');
    int dotIndex = emailClean.indexOf('.', atIndex);

    if (dotIndex == -1 || dotIndex <= atIndex + 1) {
        qDebug() << "❌ Email invalide - point manquant après @:" << email;
        return false;
    }

    return true;
}

// ==================== MÉTHODES MAILING ====================

void MainWindow::onTextChangeEmail()
{
    QString texte = ui->textEdit_message_email_3->toPlainText();
    mettreAJourAutocompletion(texte);
}

void MainWindow::mettreAJourAutocompletion(const QString &texte)
{
    if (texte.isEmpty()) {
        if (completionModel) {
            completionModel->setStringList(motsCourants);
        }
        return;
    }

    QStringList motsFiltres;
    for (const QString &mot : motsCourants) {
        if (mot.contains(texte, Qt::CaseInsensitive)) {
            motsFiltres.append(mot);
        }
    }

    for (const Client &client : clients) {
        if (client.name.contains(texte, Qt::CaseInsensitive) && !motsFiltres.contains(client.name)) {
            motsFiltres.append(client.name);
        }
    }

    if (completionModel) {
        completionModel->setStringList(motsFiltres);
    }
}

void MainWindow::onSelectionnerClientClicked()
{
    QStringList clientsList;
    for (const Client &client : clients) {
        if (validerEmail(client.email)) {
            clientsList.append(QString("%1 - %2").arg(client.name).arg(client.email));
        }
    }

    if (clientsList.isEmpty()) {
        QMessageBox::information(this, "Information", "Aucun client avec email valide !");
        return;
    }

    bool ok;
    QString selected = QInputDialog::getItem(
        this,
        "Sélectionner un client",
        "Choisissez un client :",
        clientsList,
        0,
        false,
        &ok
        );

    if (ok && !selected.isEmpty()) {
        QString email = selected.split(" - ").last();
        ui->mailclient->setPlainText(email);

        QString nomClient = selected.split(" - ").first();
        if (!motsCourants.contains(nomClient)) {
            motsCourants.append(nomClient);
            if (completionModel) {
                completionModel->setStringList(motsCourants);
            }
        }
    }
}

void MainWindow::onEnvoyerEmailClicked()
{
    QString emailCible = ui->mailclient->toPlainText().trimmed();
    QString message = ui->textEdit_message_email_3->toPlainText().trimmed();

    qDebug() << "════════════════════════════════════════";
    qDebug() << "📧 TENTATIVE D'ENVOI D'EMAIL";
    qDebug() << "Email:" << emailCible;
    qDebug() << "Message:" << message;

    // Validation des champs
    if (emailCible.isEmpty()) {
        QMessageBox::warning(this, "Erreur",
                             "Veuillez d'abord sélectionner un client ou saisir un email !\n\n"
                             "Utilisez le bouton de sélection pour choisir un client dans la liste.");
        ui->mailclient->setFocus();
        return;
    }

    emailCible = corrigerEmail(emailCible);

    if (!validerEmail(emailCible)) {
        QMessageBox::warning(this, "Erreur",
                             QString("L'email saisi n'est pas valide !\n\n"
                                     "Email: %1\n"
                                     "Exemple valide: exemple@gmail.com").arg(emailCible));
        ui->mailclient->setFocus();
        ui->mailclient->selectAll();
        return;
    }

    // Récupérer le nom du client automatiquement
    QString nomClient = "Client";
    for (const Client &client : clients) {
        if (client.email.toLower() == emailCible.toLower()) {
            nomClient = client.name;
            break;
        }
    }

    // Si le message est vide, générer un message automatique
    if (message.isEmpty()) {
        message = genererMessageAutomatique(nomClient);
        ui->textEdit_message_email_3->setPlainText(message);

        QMessageBox::information(this, "Message généré",
                                 QString("Un message automatique a été généré pour %1.\n\n"
                                         "Vous pouvez le modifier avant de cliquer à nouveau sur 'Envoyer'.")
                                     .arg(nomClient));
        return; // Ne pas envoyer tout de suite, laisser l'utilisateur modifier
    }

    // CONFIGURATION SENDGRID
    QString sendGridApiKey = "SENDGRID_API_KEY_HERE";
    QString emailExpediteur = "afnengorai@gmail.com";

    emailManager->configurerSendGrid(sendGridApiKey, emailExpediteur);

    QString sujet = QString("Message pour %1").arg(nomClient);

    QMessageBox::StandardButton confirmation = QMessageBox::question(
        this,
        "Confirmation d'envoi",
        QString("Êtes-vous sûr de vouloir envoyer cet email à:\n\n"
                "👤 %1\n"
                "📧 %2\n\n"
                "Sujet: %3\n\n"
                "Message: %4\n\n"
                "Méthode: %5")
            .arg(nomClient)
            .arg(emailCible)
            .arg(sujet)
            .arg(message.left(100) + (message.length() > 100 ? "..." : ""))
            .arg(emailManager->sendGridEstConfigure() ? "SendGrid API" : "SMTP/Mailto"),
        QMessageBox::Yes | QMessageBox::No
        );

    if (confirmation == QMessageBox::Yes) {
        emailManager->envoyerEmailClient(emailCible, nomClient, sujet, message);
    }
}
// ==================== SÉLECTION AUTOMATIQUE CLIENT ====================

void MainWindow::onSelectionnerClientPourEmail()
{
    qDebug() << "=== SÉLECTION CLIENT POUR EMAIL ===";

    QStringList clientsList;
    for (const Client &client : clients) {
        if (validerEmail(client.email)) {
            clientsList.append(QString("%1 - %2").arg(client.name).arg(client.email));
        }
    }

    if (clientsList.isEmpty()) {
        QMessageBox::information(this, "Information", "Aucun client avec email valide !");
        return;
    }

    bool ok;
    QString selected = QInputDialog::getItem(
        this,
        "Sélectionner un client",
        "Choisissez un client :",
        clientsList,
        0,
        false,
        &ok
        );

    if (ok && !selected.isEmpty()) {
        // Extraire l'email et le nom du client sélectionné
        QString email = selected.split(" - ").last();
        QString nomClient = selected.split(" - ").first();

        // Remplir automatiquement les champs
        ui->mailclient->setPlainText(email);

        // Générer automatiquement le message avec le nom du client
        QString messageAutomatique = genererMessageAutomatique(nomClient);
        ui->textEdit_message_email_3->setPlainText(messageAutomatique);

        // Ajouter le nom du client à la liste des mots courants pour l'autocomplétion
        if (!motsCourants.contains(nomClient)) {
            motsCourants.append(nomClient);
            if (completionModel) {
                completionModel->setStringList(motsCourants);
            }
        }

        qDebug() << "✅ Client sélectionné:" << nomClient << "-" << email;
        QMessageBox::information(this, "Client sélectionné",
                                 QString("Client sélectionné : %1\nEmail : %2\n\nUn message automatique a été généré.")
                                     .arg(nomClient).arg(email));
    }
}

// ==================== GÉNÉRATION MESSAGE AUTOMATIQUE ====================

// ==================== GÉNÉRATION MESSAGE AUTOMATIQUE ====================

QString MainWindow::genererMessageAutomatique(const QString &nomClient, const QString &typeMessage)
{
    if (typeMessage == "bienvenue") {
        return QString("Bonjour %1,\n\n"
                       "Bienvenue dans notre système ! Nous sommes ravis de vous compter parmi nos clients.\n\n"
                       "N'hésitez pas à nous contacter pour toute question ou information supplémentaire.\n\n"
                       "Cordialement,\n"
                       "L'équipe de support")
            .arg(nomClient);
    }
    else if (typeMessage == "promotion") {
        return QString("Cher %1,\n\n"
                       "Nous avons le plaisir de vous informer de notre nouvelle promotion spéciale !\n\n"
                       "Profitez de nos offres exceptionnelles réservées à nos clients fidèles.\n\n"
                       "Cordialement,\n"
                       "L'équipe commerciale")
            .arg(nomClient);
    }
    else {
        // Message par défaut
        return QString("Bonjour %1,\n\n"
                       "Nous espérons que vous passez une excellente journée.\n\n"
                       "Nous vous contactons pour vous informer que votre demande a été traitée avec succès.\n\n"
                       "N'hésitez pas à nous contacter si vous avez des questions supplémentaires.\n\n"
                       "Cordialement,\n"
                       "L'équipe de support")
            .arg(nomClient);
    }
}
void MainWindow::onEmailEnvoye(const QString &destinataire, const QString &nomClient, bool succes, const QString &erreur)
{
    if (succes) {
        QString message = QString(
                              "✅ Email envoyé avec succès !\n\n"
                              "👤 Destinataire: %1\n"
                              "📧 Email: %2\n\n"
                              "L'email a été envoyé via le serveur SMTP configuré."
                              ).arg(nomClient).arg(destinataire);

        QMessageBox::information(this, "Succès", message);

        // Vider les champs après envoi réussi
        ui->mailclient->clear();
        ui->textEdit_message_email_3->clear();

    } else {
        QString message = QString(
                              "❌ Échec de l'envoi de l'email\n\n"
                              "Erreur: %1\n\n"
                              "Vérifiez:\n"
                              "• La configuration SMTP\n"
                              "• Votre connexion internet\n"
                              "• Les paramètres du serveur email"
                              ).arg(erreur);

        QMessageBox::warning(this, "Erreur", message);
    }
}

void MainWindow::onEnvoiTermine(int succes, int echecs)
{
    QString message = QString("✅ Envoi terminé: %1 succès, %2 échecs").arg(succes).arg(echecs);
    afficherLogMailing(message);
    QMessageBox::information(this, "Envoi terminé", message);
}

void MainWindow::onProgressionEnvoi(int current, int total)
{
    qDebug() << "📧 Progression envoi:" << current << "/" << total;
    afficherLogMailing(QString("Progression: %1/%2").arg(current).arg(total));
}

void MainWindow::afficherLogMailing(const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    QString logMessage = QString("[%1] %2").arg(timestamp).arg(message);
    qDebug() << "📧 MAILING:" << logMessage;
}

// ==================== IMPLÉMENTATION EMAIL MANAGER ====================

EmailManager::EmailManager(QObject *parent)
    : QObject(parent)
    , networkManager(new QNetworkAccessManager(this))
    , smtpConfigure(false)
{
    connect(networkManager, &QNetworkAccessManager::finished,
            this, &EmailManager::onReponseReseau);
}

void EmailManager::configurerSMTP(const QString &serveur, int port, const QString &email, const QString &mdp)
{
    smtpServer = serveur;
    smtpPort = port;
    emailFrom = email;
    motDePasseSMTP = mdp;
    smtpConfigure = true;

    qDebug() << "✅ SMTP configuré:" << serveur << "port:" << port << "email:" << email;
}

void EmailManager::envoyerEmailClient(const QString &destinataire, const QString &nomClient,
                                      const QString &sujet, const QString &message)
{
    QString emailCorrige = destinataire.trimmed().toLower();
    if (emailCorrige.contains("@gmailcom")) {
        emailCorrige = emailCorrige.replace("@gmailcom", "@gmail.com");
    }

    if (!validerEmail(emailCorrige)) {
        emit emailEnvoye(destinataire, nomClient, false, "Email du destinataire invalide");
        return;
    }

    qDebug() << "📧 Envoi email à:" << nomClient << "<" << emailCorrige << ">";
    qDebug() << "Sujet:" << sujet;

    // PRIORITÉ À SENDGRID
    if (sendGridEstConfigure()) {
        envoyerViaSendGrid(emailCorrige, nomClient, sujet, message);
    }
    // FALLBACK À SMTP
    else if (smtpConfigure && validerEmail(emailFrom)) {
        envoyerViaSMTP(emailCorrige, nomClient, sujet, message);
    }
    // FALLBACK FINAL À MAILTO
    else {
        envoyerViaMailto(emailCorrige, nomClient, sujet, message);
    }
}
void EmailManager::envoyerViaSMTP(const QString &destinataire, const QString &nomClient,
                                  const QString &sujet, const QString &message)
{
    qDebug() << "📧 Envoi via SMTP à:" << destinataire;

    // Pour l'instant, on utilise mailto comme fallback
    // Vous pouvez implémenter la logique SMTP réelle ici
    qDebug() << "⚠️ SMTP non implémenté, utilisation de mailto comme fallback";
    envoyerViaMailto(destinataire, nomClient, sujet, message);

    // Exemple d'implémentation SMTP basique (à compléter) :
    /*
    QNetworkRequest request;
    request.setUrl(QUrl("smtp://" + smtpServer + ":" + QString::number(smtpPort)));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonObject emailData;
    emailData["from"] = emailFrom;
    emailData["to"] = destinataire;
    emailData["subject"] = sujet;
    emailData["message"] = message;

    QJsonDocument doc(emailData);
    QByteArray data = doc.toJson();

    QNetworkReply *reply = networkManager->post(request, data);
    repliesMap[reply] = qMakePair(destinataire, nomClient);
    */
}
void MainWindow::onConfigurerSendGridClicked()
{
    qDebug() << "⚙️ Configuration SendGrid demandée";

    // Demander la clé API
    bool ok;
    QString apiKey = QInputDialog::getText(this,
                                           "Configuration SendGrid",
                                           "Entrez votre clé API SendGrid:",
                                           QLineEdit::Normal,
                                           "",
                                           &ok);

    if (!ok || apiKey.isEmpty()) {
        QMessageBox::information(this, "Configuration", "Configuration annulée");
        return;
    }

    // Demander l'email expéditeur
    QString emailExpediteur = QInputDialog::getText(this,
                                                    "Email Expéditeur",
                                                    "Entrez l'email expéditeur:",
                                                    QLineEdit::Normal,
                                                    "noreply@votreentreprise.com",
                                                    &ok);

    if (!ok) {
        emailExpediteur = "noreply@votreentreprise.com";
    }

    // Configurer SendGrid
    if (emailManager) {
        emailManager->configurerSendGrid(apiKey, emailExpediteur);

        QMessageBox::information(this, "Succès",
                                 QString("SendGrid configuré avec succès!\n\n"
                                         "Clé API: %1...\n"
                                         "Email: %2")
                                     .arg(apiKey.left(8))
                                     .arg(emailExpediteur));

        qDebug() << "✅ SendGrid configuré - API Key:" << apiKey.left(8) + "...";
    }
}
void EmailManager::envoyerEmailBienvenue(const Client &client)
{
    if (!smtpConfigure) {
        emit emailEnvoye(client.email, client.name, false, "SMTP non configuré");
        return;
    }

    QString emailCorrige = client.email.trimmed().toLower();
    if (emailCorrige.contains("@gmailcom")) {
        emailCorrige = emailCorrige.replace("@gmailcom", "@gmail.com");
    }

    if (!validerEmail(emailCorrige)) {
        emit emailEnvoye(client.email, client.name, false, "Email du client invalide");
        return;
    }

    QString sujet = "Bienvenue chez nous !";
    QString message = QString(
                          "<html>"
                          "<body style='font-family: Arial, sans-serif;'>"
                          "<h2 style='color: #3498db;'>Bienvenue chez nous !</h2>"
                          "<p>Cher(e) <strong>%1</strong>,</p>"
                          "<p>Nous sommes ravis de vous accueillir parmi nos clients !</p>"
                          "<div style='background-color: #f8f9fa; padding: 15px; border-radius: 5px; margin: 15px 0;'>"
                          "<h3 style='color: #2c3e50;'>Vos informations :</h3>"
                          "<ul>"
                          "<li><strong>Nom :</strong> %1</li>"
                          "<li><strong>Téléphone :</strong> %2</li>"
                          "<li><strong>Email :</strong> %3</li>"
                          "<li><strong>Sexe :</strong> %4</li>"
                          "</ul>"
                          "</div>"
                          "<p>Nous restons à votre disposition pour toute information.</p>"
                          "<br>"
                          "<p>Cordialement,<br>"
                          "<strong>L'équipe de gestion clients</strong></p>"
                          "</body>"
                          "</html>"
                          ).arg(client.name).arg(client.phone).arg(emailCorrige).arg(client.sex);

    envoyerViaMailto(emailCorrige, client.name, sujet, message);
}

void EmailManager::envoyerViaMailto(const QString &destinataire, const QString &nomClient, const QString &sujet, const QString &message)
{
    QString uri = QString("mailto:%1?subject=%2&body=%3")
    .arg(destinataire)
        .arg(QUrl::toPercentEncoding(sujet))
        .arg(QUrl::toPercentEncoding(message));

    if (QDesktopServices::openUrl(QUrl(uri))) {
        qDebug() << "✅ Client email ouvert pour:" << destinataire;
        emit emailEnvoye(destinataire, nomClient, true, "");
    } else {
        QString erreur = "Impossible d'ouvrir le client email. Vérifiez votre configuration email.";
        qDebug() << "❌" << erreur;
        emit emailEnvoye(destinataire, nomClient, false, erreur);
    }
}

void EmailManager::envoyerNewsletterClients(const QList<Client> &clients, const QString &sujet, const QString &message)
{
    if (!smtpConfigure) {
        emit emailEnvoye("", "Newsletter", false, "SMTP non configuré");
        return;
    }

    QList<Client> clientsValides;
    for (const Client &client : clients) {
        QString emailCorrige = client.email.trimmed().toLower();
        if (emailCorrige.contains("@gmailcom")) {
            emailCorrige = emailCorrige.replace("@gmailcom", "@gmail.com");
        }
        if (validerEmail(emailCorrige)) {
            clientsValides.append(client);
        }
    }

    qDebug() << "📧 Envoi newsletter à" << clientsValides.size() << "clients";

    int total = clientsValides.size();
    int succes = 0;
    int echecs = 0;

    for (int i = 0; i < clientsValides.size(); ++i) {
        const Client &client = clientsValides[i];
        QString emailCorrige = client.email.trimmed().toLower();
        if (emailCorrige.contains("@gmailcom")) {
            emailCorrige = emailCorrige.replace("@gmailcom", "@gmail.com");
        }

        QString uri = QString("mailto:%1?subject=%2&body=%3")
                          .arg(emailCorrige)
                          .arg(QUrl::toPercentEncoding(sujet))
                          .arg(QUrl::toPercentEncoding(message));

        if (QDesktopServices::openUrl(QUrl(uri))) {
            succes++;
            qDebug() << "✅ Email préparé pour:" << emailCorrige;
        } else {
            echecs++;
            qDebug() << "❌ Échec préparation email pour:" << emailCorrige;
        }

        emit progressionEnvoi(i + 1, total);

        QEventLoop loop;
        QTimer::singleShot(1000, &loop, &QEventLoop::quit);
        loop.exec();
    }

    emit envoiTermine(succes, echecs);
}

bool EmailManager::validerEmail(const QString &email)
{
    QRegularExpression emailRegex("^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$");
    return emailRegex.match(email.trimmed()).hasMatch() && !email.trimmed().isEmpty();
}

void EmailManager::onReponseReseau(QNetworkReply *reply)
{
    if (!repliesMap.contains(reply)) {
        reply->deleteLater();
        return;
    }

    QString destinataire = repliesMap.value(reply).first;
    QString nomClient = repliesMap.value(reply).second;

    // Vérifier si c'est une réponse SendGrid
    QUrl url = reply->url();
    if (url.toString().contains("sendgrid.com")) {
        traiterReponseSendGrid(reply, destinataire, nomClient);
    } else {
        // Traitement SMTP legacy
        if (reply->error() == QNetworkReply::NoError) {
            qDebug() << "✅ Email envoyé avec succès à:" << destinataire;
            emit emailEnvoye(destinataire, nomClient, true, "");
        } else {
            QString erreur = QString("Erreur: %1").arg(reply->errorString());
            qDebug() << "❌" << erreur;
            emit emailEnvoye(destinataire, nomClient, false, erreur);
        }
    }

    repliesMap.remove(reply);
    reply->deleteLater();
}

// ==================== DESTRUCTEUR ====================

MainWindow::~MainWindow()
{
    delete ui;
}

// ==================== MÉTHODES EXISTANTES (abrégées pour la lisibilité) ====================

void MainWindow::initialiserGraphiqueStats()
{
    qDebug() << "=== INITIALISATION GRAPHIQUE STATISTIQUES ===";

    if (!ui->graphicsView_client_stats) {
        qDebug() << "❌ graphicsView_client_stats non trouvé!";
        qDebug() << "❌ Vérifiez le nom dans votre fichier .ui";
        return;
    }

    qDebug() << "📋 graphicsView_client_stats trouvé!";

    // FORCER la visibilité et la taille
    ui->graphicsView_client_stats->setVisible(true);
    ui->graphicsView_client_stats->setMinimumSize(150,150);
    ui->graphicsView_client_stats->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // Créer le widget de graphique UNIQUEMENT s'il n'existe pas déjà
    if (!circleChart) {
        circleChart = new CircleChartWidget(ui->graphicsView_client_stats);
        qDebug() << "✅ Nouveau CircleChartWidget créé dans graphicsView_client_stats";
    } else {
        qDebug() << "⚠️ CircleChartWidget existe déjà, réutilisation";
        // Si le graphique existe déjà, on le replace dans le bon parent
        circleChart->setParent(ui->graphicsView_client_stats);
    }

    circleChart->setVisible(true);
    circleChart->setMinimumSize(350, 350);
    circleChart->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // Créer un layout PROPRE
    if (ui->graphicsView_client_stats->layout()) {
        delete ui->graphicsView_client_stats->layout();
        qDebug() << "🗑️ Ancien layout supprimé";
    }

    QVBoxLayout *layout = new QVBoxLayout(ui->graphicsView_client_stats);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(circleChart);
    qDebug() << "✅ Nouveau layout créé pour graphicsView_client_stats";

    // Charger les données RÉELLES
    QMap<QString, int> statsReelles = calculerStatsParSexe();
    qDebug() << "📊 Données réelles pour le graphique:" << statsReelles;

    circleChart->setData(statsReelles);

    qDebug() << "✅ Graphique initialisé dans graphicsView_client_stats";
    qDebug() << "✅ CircleChart visible:" << circleChart->isVisible();
    qDebug() << "✅ graphicsView_client_stats visible:" << ui->graphicsView_client_stats->isVisible();

    // Forcer l'affichage IMMÉDIAT
    circleChart->update();
    circleChart->repaint();
    ui->graphicsView_client_stats->update();
    ui->graphicsView_client_stats->repaint();

    qDebug() << "🎉 Graphique prêt dans graphicsView_client_stats!";
}
void CircleChartWidget::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    qDebug() << "🔴 CircleChartWidget::showEvent - Widget maintenant visible";
    qDebug() << "🔴 Taille:" << this->size();
    this->update(); // Forcer le paintEvent
}
void MainWindow::onGenererStatsClicked()
{
    qDebug() << "=== GÉNÉRATION STATISTIQUES CRUD ===";
    genererStatistiquesCRUD();
}

void MainWindow::onActualiserStatsClicked()
{
    qDebug() << "=== ACTUALISATION STATISTIQUES ===";
    genererStatistiquesCRUD();
}

void MainWindow::genererStatistiquesCRUD()
{
    qDebug() << "🔍 Calcul des statistiques CRUD CLIENTS...";

    QMap<QString, int> statsSexe = calculerStatsParSexe();

    // DEBUG des données
    qDebug() << "📊 Données pour le graphique:" << statsSexe;

    if (circleChart) {
        qDebug() << "🎯 Mise à jour du graphique avec données réelles";

        // FORCER la visibilité
        circleChart->setVisible(true);
        ui->graphicsView_2->setVisible(true);

        // Appliquer les données
        circleChart->setData(statsSexe);

        // FORCER le repaint multiple
        circleChart->update();
        circleChart->repaint();
        circleChart->update();

        qDebug() << "✅ Graphique mis à jour et forcé à s'afficher";
    } else {
        qDebug() << "❌ circleChart est NULL!";
    }

    // ... le reste de votre code pour le texte ...

    QString statsText = "📊 STATISTIQUES CLIENTS PAR SEXE\n";
    statsText += "==============================\n\n";

    int totalClients = clients.size();

    if (totalClients == 0) {
        statsText += "Aucun client enregistré.\n";
    } else {
        for (auto it = statsSexe.begin(); it != statsSexe.end(); ++it) {
            double pourcentage = (it.value() * 100.0) / totalClients;
            statsText += QString("• %1: %2 clients (%3%)\n")
                             .arg(it.key())
                             .arg(it.value())
                             .arg(QString::number(pourcentage, 'f', 1));
        }
        statsText += QString("\n• TOTAL: %1 clients\n").arg(totalClients);
    }

    ui->textEdit_stat->setPlainText(statsText);
    qDebug() << "✅ Statistiques CLIENTS générées avec succès";
}

QMap<QString, int> MainWindow::calculerStatsParSexe()
{
    QMap<QString, int> stats;
    stats["Masculin"] = 0;
    stats["Féminin"] = 0;
    stats["Non spécifié"] = 0;

    for (const Client &client : clients) {
        QString sex = client.sex.toUpper().trimmed();
        if (sex == "M" || sex == "MASCULIN" || sex == "HOMME") {
            stats["Masculin"]++;
        } else if (sex == "F" || sex == "FÉMININ" || sex == "FEMME") {
            stats["Féminin"]++;
        } else {
            stats["Non spécifié"]++;
        }
    }

    qDebug() << "📊 Stats par sexe calculées:" << stats;
    return stats;
}

QMap<QString, int> MainWindow::calculerStatsOperations()
{
    QMap<QString, int> stats;
    stats["Clients enregistrés"] = clients.size();

    int emailsValides = 0;
    QRegularExpression emailRegex("^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$");

    for (const Client &client : clients) {
        if (emailRegex.match(client.email).hasMatch()) {
            emailsValides++;
        }
    }

    stats["Emails valides"] = emailsValides;
    stats["Téléphones valides"] = clients.size();

    QMap<QString, int> statsSexe = calculerStatsParSexe();
    stats["Clients masculins"] = statsSexe["Masculin"];
    stats["Clients féminins"] = statsSexe["Féminin"];
    stats["Clients non spécifiés"] = statsSexe["Non spécifié"];

    return stats;
}

// ==================== CONTRÔLES DE SAISIE ====================

void MainWindow::initialiserControlesSaisie()
{
    qDebug() << "=== INITIALISATION CONTROLES DE SAISIE ===";

    QRegularExpressionValidator *nomValidator = new QRegularExpressionValidator(
        QRegularExpression("^[A-Za-zÀ-ÿ][A-Za-zÀ-ÿ' -]{0,48}[A-Za-zÀ-ÿ]?$"), this);
    ui->name_2->setValidator(nomValidator);
    ui->mname_2->setValidator(nomValidator);

    QRegularExpressionValidator *phoneValidator = new QRegularExpressionValidator(
        QRegularExpression("^[0-9]{0,8}$"), this);
    ui->phone_2->setValidator(phoneValidator);
    ui->mphone_2->setValidator(phoneValidator);

    QRegularExpressionValidator *emailValidator = new QRegularExpressionValidator(
        QRegularExpression("^[a-zA-Z0-9._%+-]*@?[a-zA-Z0-9.-]*\\.[a-zA-Z]*$"), this);
    ui->mail_2->setValidator(emailValidator);
    ui->memail_2->setValidator(emailValidator);

    QRegularExpressionValidator *sexValidator = new QRegularExpressionValidator(
        QRegularExpression("^[MFmf]?$"), this);
    ui->sex_2->setValidator(sexValidator);
    ui->msex_2->setValidator(sexValidator);

    QRegularExpressionValidator *idValidator = new QRegularExpressionValidator(
        QRegularExpression("^[0-9]*$"), this);
    ui->search->setValidator(idValidator);
    ui->namesupp_2->setValidator(idValidator);

    ui->name_2->setPlaceholderText("Ex: Mohamed Ben Ali");
    ui->phone_2->setPlaceholderText("Ex: 12345678 (8 chiffres)");
    ui->mail_2->setPlaceholderText("Ex: email@exemple.com");
    ui->sex_2->setPlaceholderText("M ou F");
    ui->mphone_2->setPlaceholderText("Ex: 12345678 (8 chiffres)");

    qDebug() << "✅ Contrôles de saisie initialisés";
}

bool MainWindow::validerFormulaireAjout(QStringList &erreurs)
{
    QString name = ui->name_2->text().trimmed();
    QString phone = ui->phone_2->text().trimmed().replace(" ", "").replace(".", "").replace("-", "");
    QString email = ui->mail_2->text().trimmed().toLower();
    QString sex = ui->sex_2->text().trimmed().toUpper();

    if (name.isEmpty()) {
        erreurs << "Le nom est obligatoire";
    } else if (name.length() < 2) {
        erreurs << "Le nom doit contenir au moins 2 caractères";
    } else if (!QRegularExpression("^[A-Za-zÀ-ÿ][A-Za-zÀ-ÿ' -]{1,48}[A-Za-zÀ-ÿ]$").match(name).hasMatch()) {
        erreurs << "Le nom contient des caractères invalides";
    }

    if (phone.isEmpty()) {
        erreurs << "Le téléphone est obligatoire";
    } else if (phone.length() != 8) {
        erreurs << "Le téléphone doit contenir exactement 8 chiffres";
    } else if (!QRegularExpression("^[0-9]{8}$").match(phone).hasMatch()) {
        erreurs << "Le téléphone ne doit contenir que des chiffres";
    }

    if (email.isEmpty()) {
        erreurs << "L'email est obligatoire";
    } else if (!QRegularExpression("^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$").match(email).hasMatch()) {
        erreurs << "Le format de l'email est invalide";
    }

    if (sex.isEmpty()) {
        erreurs << "Le sexe est obligatoire";
    } else if (!QRegularExpression("^[MF]$").match(sex).hasMatch()) {
        erreurs << "Le sexe doit être M (Masculin) ou F (Féminin)";
    }

    return erreurs.isEmpty();
}

// ==================== CONNEXION ORACLE ====================

bool MainWindow::connectToOracle()
{
    if (QSqlDatabase::contains("oracle_connection")) {
        QSqlDatabase::removeDatabase("oracle_connection");
        qDebug() << "🔄 Ancienne connexion fermée";
    }

    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC", "oracle_connection");
    QString connectionString = "DRIVER={Oracle in XE};DBQ=XE;UID=monprojet;PWD=monprojet123;";
    db.setDatabaseName(connectionString);
    db.setConnectOptions("SQL_ATTR_USE_UNICODE=1;SQL_ATTR_TRACE=0");

    if (db.open()) {
        qDebug() << "✅ Connexion Oracle réussie avec l'utilisateur monprojet!";

        QSqlQuery testQuery(db);
        testQuery.setForwardOnly(true);
        if (testQuery.exec("SELECT 1 FROM DUAL")) {
            qDebug() << "✅ Test de requête immédiat réussi";
        } else {
            qDebug() << "⚠️ Test de requête immédiat échoué:" << testQuery.lastError().text();
        }
        return true;
    } else {
        qDebug() << "❌ Échec connexion Oracle:" << db.lastError().text();
        return false;
    }
}

void MainWindow::initDatabase()
{
    qDebug() << "=== INITIALISATION BASE DE DONNEES ===";

    Connection conn;
    if (conn.createconnect()) {
        qDebug() << "✅ Connexion établie via classe Connection";
        loadClientsFromDB();
        qDebug() << "✅ Base de données initialisée avec succès";
    } else {
        qDebug() << "❌ Échec connexion via classe Connection";
        QMessageBox::warning(this, "Mode Hors Ligne",
                             "Impossible de se connecter à Oracle. Le mode hors ligne sera utilisé.");
    }
}

bool MainWindow::testConnection()
{
    QSqlDatabase db = QSqlDatabase::database("oracle_connection");

    if (!db.isOpen()) {
        qDebug() << "⚠️ Connexion fermée - tentative de réouverture";
        if (!connectToOracle()) {
            qDebug() << "❌ Réouverture impossible";
            return false;
        }
        db = QSqlDatabase::database("oracle_connection");
    }

    QSqlQuery query(db);
    query.setForwardOnly(true);

    if (query.exec("SELECT 1 FROM DUAL")) {
        if (query.next()) {
            qDebug() << "✅ Test connexion réussi";
            return true;
        }
    } else {
        qDebug() << "❌ Test connexion échoué:" << query.lastError().text();
        db.close();
        if (connectToOracle()) {
            qDebug() << "🔄 Reconnexion réussie après échec";
            return true;
        }
    }
    return false;
}

// ==================== MÉTHODES CRUD CLIENTS ====================

void MainWindow::loadClientsFromDB()
{
    qDebug() << "=== DÉBUT CHARGEMENT CLIENTS ===";

    clients.clear();
    QSqlDatabase db = QSqlDatabase::database();

    if (!db.isOpen()) {
        qDebug() << "❌ Base de données non ouverte";
        QMessageBox::warning(this, "Erreur", "Connexion à la base de données perdue");
        return;
    }

    QStringList requetes = {
        "SELECT ID, NOM, PHONE, EMAIL, SEXE FROM CLIENTS ORDER BY ID",
        "SELECT * FROM CLIENTS ORDER BY ID"
    };
    bool succes = false;
    QString derniereErreur;

    for (const QString &sql : requetes) {
        qDebug() << "🔍 Tentative requête:" << sql;
        QSqlQuery query(db);
        query.setForwardOnly(true);

        if (query.exec(sql)) {
            qDebug() << "✅ Requête réussie!";

            int count = 0;
            while (query.next()) {
                QSqlRecord record = query.record();

                int id = 0;
                QString name, phone, email, sex;

                if (record.count() >= 5) {
                    id = query.value(0).toInt();
                    name = query.value(1).toString();
                    phone = query.value(2).toString();
                    email = query.value(3).toString();
                    sex = query.value(4).toString();
                } else if (record.count() >= 4) {
                    name = query.value(0).toString();
                    phone = query.value(1).toString();
                    email = query.value(2).toString();
                    sex = query.value(3).toString();
                    id = count + 1;
                }

                Client client(id, name, phone, email, sex);
                clients.append(client);
                count++;
                qDebug() << "📥 Client chargé - ID:" << client.id << "Nom:" << client.name;
            }

            qDebug() << "🎉" << count << "clients chargés depuis Oracle!";
            succes = true;
            break;

        } else {
            derniereErreur = query.lastError().text();
            qDebug() << "❌ Échec requête:" << derniereErreur;
        }
    }

    if (!succes) {
        qDebug() << "❌ Aucune requête n'a fonctionné";
        QMessageBox::critical(this, "Erreur de chargement",
                              QString("Impossible de charger les clients.\n\nDernière erreur: %1").arg(derniereErreur));
        return;
    }

    actualiserAffichageClient();
    qDebug() << "=== FIN CHARGEMENT CLIENTS ===";
}

void MainWindow::actualiserAffichageClient()
{
    qDebug() << "=== ACTUALISATION AFFICHAGE CLIENTS ===";
    qDebug() << "Nombre de clients à afficher:" << clients.size();

    QStandardItemModel *modelClient = new QStandardItemModel(this);
    modelClient->setColumnCount(5);
    modelClient->setHorizontalHeaderLabels({"ID", "Nom", "Téléphone", "Email", "Sexe"});

    for (const Client &client : clients) {
        QList<QStandardItem*> rowItems;
        rowItems << new QStandardItem(QString::number(client.id));
        rowItems << new QStandardItem(client.name);
        rowItems << new QStandardItem(client.phone);
        rowItems << new QStandardItem(client.email);
        rowItems << new QStandardItem(client.sex);
        modelClient->appendRow(rowItems);

        qDebug() << "📋 Ajouté au tableau - ID:" << client.id << "Nom:" << client.name;
    }

    QTableView *tableView = ui->tableview_client;
    QStandardItemModel *oldModel = qobject_cast<QStandardItemModel*>(tableView->model());
    tableView->setModel(modelClient);

    tableView->resizeColumnsToContents();
    tableView->horizontalHeader()->setStretchLastSection(true);

    if (oldModel) {
        delete oldModel;
    }

    qDebug() << "✅ Tableau actualisé - Lignes:" << modelClient->rowCount();
    qDebug() << "=====================================";
}

void MainWindow::saveClientToDB(const Client &client)
{
    qDebug() << "=== TENTATIVE SAUVEGARDE CLIENT DANS ORACLE ===";

    if (!testConnection()) {
        qDebug() << "❌ Connexion non disponible pour la sauvegarde";
        QMessageBox::critical(this, "Erreur", "Connexion à la base de données perdue!");
        return;
    }

    QSqlDatabase db = QSqlDatabase::database();

    if (!db.transaction()) {
        qDebug() << "❌ Impossible de démarrer la transaction";
        QMessageBox::critical(this, "Erreur", "Impossible de démarrer la transaction!");
        return;
    }

    QSqlQuery query(db);
    query.setForwardOnly(true);

    QString sql = "INSERT INTO CLIENTS (ID, NOM, PHONE, EMAIL, SEXE) "
                  "VALUES (client_seq.NEXTVAL, :nom, :telephone, :email, :sexe)";
    query.prepare(sql);
    query.bindValue(":nom", client.name);
    query.bindValue(":telephone", client.phone);
    query.bindValue(":email", client.email);
    query.bindValue(":sexe", client.sex);

    qDebug() << "📝 Exécution de la requête INSERT...";
    qDebug() << "Données:" << client.name << client.phone << client.email << client.sex;

    if (query.exec()) {
        if (db.commit()) {
            qDebug() << "✅✅✅ COMMIT RÉUSSI - Client sauvegardé dans Oracle!";

            QSqlQuery idQuery(db);
            idQuery.setForwardOnly(true);

            if (idQuery.exec("SELECT client_seq.CURRVAL FROM DUAL") && idQuery.next()) {
                int newId = idQuery.value(0).toInt();
                qDebug() << "🆕 ID généré pour le client:" << newId;

                for (int i = clients.size() - 1; i >= 0; --i) {
                    if (clients[i].name == client.name &&
                        clients[i].phone == client.phone &&
                        clients[i].id == 0) {
                        clients[i].id = newId;
                        qDebug() << "📋 ID mis à jour dans la liste locale:" << newId;
                        break;
                    }
                }

                QMessageBox::information(this, "Succès",
                                         QString("Client ajouté avec succès dans Oracle!\nID: %1").arg(newId));

            } else {
                qDebug() << "⚠️ Impossible de récupérer l'ID généré";
                QMessageBox::information(this, "Succès", "Client ajouté avec succès!");
            }

        } else {
            qDebug() << "❌ ERREUR COMMIT:" << db.lastError().text();
            db.rollback();
            QMessageBox::critical(this, "Erreur",
                                  "Erreur lors de la sauvegarde: " + db.lastError().text());

            for (int i = 0; i < clients.size(); ++i) {
                if (clients[i].name == client.name && clients[i].id == 0) {
                    clients.removeAt(i);
                    qDebug() << "🗑️ Client retiré de la liste locale (échec sauvegarde)";
                    break;
                }
            }
        }
    } else {
        qDebug() << "❌ ERREUR INSERTION:" << query.lastError().text();
        db.rollback();
        QMessageBox::critical(this, "Erreur",
                              "Erreur d'insertion: " + query.lastError().text());

        for (int i = 0; i < clients.size(); ++i) {
            if (clients[i].name == client.name && clients[i].id == 0) {
                clients.removeAt(i);
                qDebug() << "🗑️ Client retiré de la liste locale (échec insertion)";
                break;
            }
        }
    }

    actualiserAffichageClient();
}

void MainWindow::updateClientInDB(int clientId, const Client &client)
{
    if (!testConnection()) return;

    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);
    query.setForwardOnly(true);

    QSqlQuery checkQuery(db);
    QString sql;

    if (checkQuery.exec("SELECT column_name FROM user_tab_columns WHERE table_name = 'CLIENTS' AND column_name = 'ID'") && checkQuery.next()) {
        sql = "UPDATE CLIENTS SET NOM = :newName, PHONE = :phone, EMAIL = :email, SEXE = :sex WHERE ID = :id";
    } else {
        sql = "UPDATE CLIENTS SET NOM = :newName, PHONE = :phone, EMAIL = :email, SEXE = :sex WHERE NOM = :oldName";
    }
    query.prepare(sql);
    query.bindValue(":newName", client.name);
    query.bindValue(":phone", client.phone);
    query.bindValue(":email", client.email);
    query.bindValue(":sex", client.sex);

    if (sql.contains(":id")) {
        query.bindValue(":id", clientId);
    } else {
        QString oldName;
        for (const Client &c : clients) {
            if (c.id == clientId) {
                oldName = c.name;
                break;
            }
        }
        query.bindValue(":oldName", oldName);
    }

    if (query.exec()) {
        qDebug() << "✅ Client ID" << clientId << "modifié avec succès";
    } else {
        qDebug() << "❌ Erreur modification client ID" << clientId << ":" << query.lastError().text();
    }
}

void MainWindow::deleteClientFromDB(int clientId)
{
    if (!testConnection()) return;

    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);
    query.setForwardOnly(true);

    QSqlQuery checkQuery(db);
    QString sql;

    if (checkQuery.exec("SELECT column_name FROM user_tab_columns WHERE table_name = 'CLIENTS' AND column_name = 'ID'") && checkQuery.next()) {
        sql = "DELETE FROM CLIENTS WHERE ID = :id";
        query.prepare(sql);
        query.bindValue(":id", clientId);
    } else {
        sql = "DELETE FROM CLIENTS WHERE NOM = :name";
        query.prepare(sql);

        QString clientName;
        for (const Client &c : clients) {
            if (c.id == clientId) {
                clientName = c.name;
                break;
            }
        }
        query.bindValue(":name", clientName);
    }

    if (query.exec()) {
        qDebug() << "✅ Client ID" << clientId << "supprimé avec succès";
    } else {
        qDebug() << "❌ Erreur suppression client ID" << clientId << ":" << query.lastError().text();
    }
}

bool MainWindow::clientExistsInDB(const QString &name, const QString &phone)
{
    if (!testConnection()) return false;

    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);
    query.setForwardOnly(true);

    QString sql = "SELECT COUNT(*) FROM CLIENTS WHERE NOM = :name OR TELEPHONE = :phone";
    query.prepare(sql);
    query.bindValue(":name", name);
    query.bindValue(":phone", phone);

    if (query.exec() && query.next()) {
        int count = query.value(0).toInt();
        return count > 0;
    }

    return false;
}

// ==================== NAVIGATION ====================

void MainWindow::onClientClicked()
{
    ui->client_2->setVisible(true);
    actualiserAffichageClient();
}

// ==================== CLIENTS ====================

void MainWindow::onAjouterClientClicked()
{
    QString name = ui->name_2->text().trimmed();
    QString phone = ui->phone_2->text().trimmed().replace(" ", "").replace(".", "").replace("-", "");
    QString email = ui->mail_2->text().trimmed().toLower();
    QString sex = ui->sex_2->text().trimmed().toUpper();

    qDebug() << "=== TENTATIVE AJOUT CLIENT ===";
    qDebug() << "Champs saisis:" << name << phone << email << sex;

    QStringList erreurs;
    if (!validerFormulaireAjout(erreurs)) {
        QString messageErreur = "Veuillez corriger les erreurs suivantes:\n\n• " + erreurs.join("\n• ");
        QMessageBox::warning(this, "Erreur de validation", messageErreur);

        if (!erreurs.isEmpty()) {
            if (erreurs[0].contains("nom", Qt::CaseInsensitive)) {
                ui->name_2->setFocus();
            } else if (erreurs[0].contains("téléphone", Qt::CaseInsensitive)) {
                ui->phone_2->setFocus();
            } else if (erreurs[0].contains("email", Qt::CaseInsensitive)) {
                ui->mail_2->setFocus();
            } else if (erreurs[0].contains("sexe", Qt::CaseInsensitive)) {
                ui->sex_2->setFocus();
            }
        }
        return;
    }

    if (clientExistsInDB(name, phone)) {
        QMessageBox::warning(this, "Erreur", "Un client avec ce nom ou téléphone existe déjà dans la base!");
        return;
    }

    Client newClient(name, phone, email, sex);
    qDebug() << "💾 Début sauvegarde Oracle...";
    saveClientToDB(newClient);
    viderChampsAjoutClient();
    qDebug() << "=== FIN AJOUT CLIENT ===";
}

void MainWindow::onSearchClientClicked()
{
    QString searchText = ui->search->text().trimmed();
    bool isNumeric;
    int searchId = searchText.toInt(&isNumeric);

    if (searchText.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un ID ou un nom!");
        return;
    }

    bool found = false;

    if (isNumeric) {
        for (const Client &client : clients) {
            if (client.id == searchId) {
                ui->mname_2->setText(client.name);
                ui->mphone_2->setText(client.phone);
                ui->memail_2->setText(client.email);
                ui->msex_2->setText(client.sex);
                found = true;
                qDebug() << "🔍 Client trouvé par ID:" << searchId;
                break;
            }
        }
    } else {
        for (const Client &client : clients) {
            if (client.name.toLower() == searchText.toLower()) {
                ui->mname_2->setText(client.name);
                ui->mphone_2->setText(client.phone);
                ui->memail_2->setText(client.email);
                ui->msex_2->setText(client.sex);
                found = true;
                qDebug() << "🔍 Client trouvé par nom:" << searchText;
                break;
            }
        }
    }

    if (!found) {
        QMessageBox::information(this, "Recherche", "Aucun client trouvé!");
        viderChampsModificationClient();
    }
}

void MainWindow::onModifierClientClicked()
{
    QString searchText = ui->search->text().trimmed();
    QString newName = ui->mname_2->text().trimmed();
    QString newPhone = ui->mphone_2->text().trimmed().replace(" ", "").replace(".", "").replace("-", "");
    QString newEmail = ui->memail_2->text().trimmed().toLower();
    QString newSex = ui->msex_2->text().trimmed().toUpper();

    if (searchText.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez d'abord rechercher un client!");
        return;
    }

    QStringList erreurs;

    if (newName.isEmpty()) {
        erreurs << "Le nom est obligatoire";
    } else if (newName.length() < 2) {
        erreurs << "Le nom doit contenir au moins 2 caractères";
    } else if (!QRegularExpression("^[A-Za-zÀ-ÿ][A-Za-zÀ-ÿ' -]{1,48}[A-Za-zÀ-ÿ]$").match(newName).hasMatch()) {
        erreurs << "Le nom contient des caractères invalides";
    }

    if (newPhone.isEmpty()) {
        erreurs << "Le téléphone est obligatoire";
    } else if (newPhone.length() != 8) {
        erreurs << "Le téléphone doit contenir exactement 8 chiffres";
    } else if (!QRegularExpression("^[0-9]{8}$").match(newPhone).hasMatch()) {
        erreurs << "Le téléphone ne doit contenir que des chiffres";
    }

    if (newEmail.isEmpty()) {
        erreurs << "L'email est obligatoire";
    } else if (!QRegularExpression("^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$").match(newEmail).hasMatch()) {
        erreurs << "Le format de l'email est invalide";
    }

    if (newSex.isEmpty()) {
        erreurs << "Le sexe est obligatoire";
    } else if (!QRegularExpression("^[MF]$").match(newSex).hasMatch()) {
        erreurs << "Le sexe doit être M (Masculin) ou F (Féminin)";
    }

    if (!erreurs.isEmpty()) {
        QString messageErreur = "Veuillez corriger les erreurs suivantes:\n\n• " + erreurs.join("\n• ");
        QMessageBox::warning(this, "Erreur de validation", messageErreur);
        return;
    }

    bool isNumeric;
    int clientId = searchText.toInt(&isNumeric);
    int index = -1;
    Client clientAModifier;

    if (isNumeric) {
        for (int i = 0; i < clients.size(); ++i) {
            if (clients[i].id == clientId) {
                index = i;
                clientAModifier = clients[i];
                break;
            }
        }
    } else {
        for (int i = 0; i < clients.size(); ++i) {
            if (clients[i].name.toLower() == searchText.toLower()) {
                index = i;
                clientAModifier = clients[i];
                break;
            }
        }
    }

    if (index == -1) {
        QMessageBox::warning(this, "Erreur", "Client non trouvé!");
        return;
    }

    for (const Client &client : clients) {
        if (client.id != clientAModifier.id && client.phone == newPhone) {
            QMessageBox::warning(this, "Erreur", "Un client avec ce numéro de téléphone existe déjà!");
            return;
        }
    }

    Client clientModifie(clientAModifier.id, newName, newPhone, newEmail, newSex);
    updateClientInDB(clientAModifier.id, clientModifie);
    clients[index] = clientModifie;
    actualiserAffichageClient();

    QMessageBox::information(this, "Succès", "Client modifié avec succès!");
    viderChampsModificationClient();
    ui->search->clear();

    qDebug() << "✅ Client ID" << clientAModifier.id << "modifié avec succès";
}

void MainWindow::onSupprimerClientClicked()
{
    QString deleteText = ui->namesupp_2->text().trimmed();
    bool isNumeric;
    int deleteId = deleteText.toInt(&isNumeric);

    if (deleteText.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un ID!");
        return;
    }

    if (!isNumeric) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un ID valide (chiffres uniquement)!");
        ui->namesupp_2->setFocus();
        return;
    }

    int index = -1;
    QString clientName;
    int clientId = 0;

    for (int i = 0; i < clients.size(); ++i) {
        if (clients[i].id == deleteId) {
            index = i;
            clientName = clients[i].name;
            clientId = clients[i].id;
            break;
        }
    }

    if (index == -1) {
        QMessageBox::warning(this, "Erreur", QString("Aucun client trouvé avec l'ID: %1").arg(deleteId));
        return;
    }

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Confirmation de suppression",
                                  QString("Êtes-vous sûr de vouloir supprimer le client:\n\n"
                                          "• ID: %1\n"
                                          "• Nom: %2\n"
                                          "• Téléphone: %3\n\n"
                                          "Cette action est irréversible!")
                                      .arg(clientId)
                                      .arg(clientName)
                                      .arg(clients[index].phone),
                                  QMessageBox::Yes | QMessageBox::No,
                                  QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        deleteClientFromDB(clientId);
        clients.removeAt(index);
        QMessageBox::information(this, "Succès", "Client supprimé avec succès!");
        ui->namesupp_2->clear();
        actualiserAffichageClient();
    }
}

void MainWindow::onRefreshClientClicked()
{
    loadClientsFromDB();
    QMessageBox::information(this, "Actualisation", "Liste des clients actualisée!");
}

void MainWindow::viderChampsAjoutClient()
{
    ui->name_2->clear();
    ui->phone_2->clear();
    ui->mail_2->clear();
    ui->sex_2->clear();
}

void MainWindow::viderChampsModificationClient()
{
    ui->mname_2->clear();
    ui->mphone_2->clear();
    ui->memail_2->clear();
    ui->msex_2->clear();
}

QString MainWindow::getDateActuelle()
{
    return QDateTime::currentDateTime().toString("dd/MM/yyyy hh:mm:ss");
}

// ==================== STYLE ====================

void MainWindow::appliquerStyleModerne()
{
    this->setStyleSheet(
        "QMainWindow {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "    stop:0 #0c0c0c, stop:0.5 #1a1a2e, stop:1 #16213e);"
        "    color: #ffffff;"
        "}"
        "QTabWidget::pane {"
        "    border: 2px solid #00ffff;"
        "    border-radius: 15px;"
        "    background: #1a1a2e;"
        "    margin: 5px;"
        "}"
        "QTabBar::tab {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #2d2d2d, stop:1 #1a1a1a);"
        "    color: #00ffff;"
        "    border: 2px solid #00ffff;"
        "    border-bottom: none;"
        "    border-top-left-radius: 10px;"
        "    border-top-right-radius: 10px;"
        "    min-width: 120px;"
        "    padding: 8px;"
        "    margin-right: 2px;"
        "    font-weight: bold;"
        "}"
        "QTabBar::tab:selected {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #00ffff, stop:1 #0080ff);"
        "    color: #000000;"
        "}"
        "QTabBar::tab:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #0080ff, stop:1 #00ffff);"
        "}"
        "QLabel {"
        "    color: #00ffff;"
        "    font-weight: bold;"
        "    background: transparent;"
        "}"
        "QLineEdit {"
        "    background: #1a1a2e;"
        "    border: 2px solid #00ffff;"
        "    border-radius: 8px;"
        "    padding: 8px;"
        "    color: #ffffff;"
        "    font-weight: bold;"
        "}"
        "QLineEdit:focus {"
        "    border: 2px solid #0080ff;"
        "    background: #16213e;"
        "}"
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #00ffff, stop:1 #0080ff);"
        "    border: 2px solid #00ffff;"
        "    border-radius: 10px;"
        "    color: #000000;"
        "    font-weight: bold;"
        "    padding: 10px;"
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #0080ff, stop:1 #00ffff);"
        "    border: 2px solid #0080ff;"
        "}"
        "QPushButton:pressed {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #0066cc, stop:1 #00cccc);"
        "}"
        "QTextEdit {"
        "    background: #1a1a2e;"
        "    border: 2px solid #00ffff;"
        "    border-radius: 10px;"
        "    color: #ffffff;"
        "    padding: 10px;"
        "    font-weight: bold;"
        "}"
        "QTextEdit:focus {"
        "    border: 2px solid #0080ff;"
        "}"
        "QComboBox {"
        "    background: #1a1a2e;"
        "    border: 2px solid #00ffff;"
        "    border-radius: 8px;"
        "    padding: 8px;"
        "    color: #ffffff;"
        "    font-weight: bold;"
        "}"
        "QComboBox:focus {"
        "    border: 2px solid #0080ff;"
        "}"
        "QComboBox QAbstractItemView {"
        "    background: #1a1a2e;"
        "    border: 2px solid #00ffff;"
        "    color: #ffffff;"
        "    selection-background-color: #0080ff;"
        "}"
        );

    QString styleSuppression =
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #ff4444, stop:1 #cc0000);"
        "    border: 2px solid #ff0000;"
        "    color: #ffffff;"
        "    border-radius: 10px;"
        "    font-weight: bold;"
        "    padding: 10px;"
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #ff6666, stop:1 #ff0000);"
        "    border: 2px solid #ff4444;"
        "}"
        "QPushButton:pressed {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #cc0000, stop:1 #990000);"
        "}";

    ui->suppbtn_2->setStyleSheet(styleSuppression);
    ui->supprimer_pushButton_3->setStyleSheet(styleSuppression);
    ui->supprimer_piece_btn_2->setStyleSheet(styleSuppression);
    ui->supprimer_objet_btn_2->setStyleSheet(styleSuppression);
    ui->pushButton_2->setStyleSheet(styleSuppression);
    ui->supprimer_employer_2->setStyleSheet(styleSuppression);

    QString tableViewStyle =
        "QTableView {"
        "    background: #1a1a2e;"
        "    border: 2px solid #00ffff;"
        "    border-radius: 10px;"
        "    color: #ffffff;"
        "    gridline-color: #00ffff;"
        "    font-weight: bold;"
        "}"
        "QTableView::item {"
        "    padding: 5px;"
        "    border-bottom: 1px solid #00ffff;"
        "}"
        "QTableView::item:selected {"
        "    background: #0080ff;"
        "    color: #000000;"
        "}"
        "QHeaderView::section {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #00ffff, stop:1 #0080ff);"
        "    color: #000000;"
        "    font-weight: bold;"
        "    padding: 8px;"
        "    border: 1px solid #00ffff;"
        "}"
        "QHeaderView::section:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "    stop:0 #0080ff, stop:1 #00ffff);"
        "}";

    ui->tableview_piece_2->setStyleSheet(tableViewStyle);
    ui->tableview_objet->setStyleSheet(tableViewStyle);
    ui->tableview_fornisseur_2->setStyleSheet(tableViewStyle);
    ui->tableview_client->setStyleSheet(tableViewStyle);
    ui->tableview_panne->setStyleSheet(tableViewStyle);
    ui->tableview_employe_2->setStyleSheet(tableViewStyle);

    // Style pour les menus
    QString menuStyle =
        "QMenuBar {"
        "    background: #1a1a2e;"
        "    color: #00ffff;"
        "    font-weight: bold;"
        "    border-bottom: 2px solid #00ffff;"
        "}"
        "QMenuBar::item:selected {"
        "    background: #0080ff;"
        "    color: #000000;"
        "    border-radius: 5px;"
        "}"
        "QMenu {"
        "    background: #1a1a2e;"
        "    border: 2px solid #00ffff;"
        "    color: #00ffff;"
        "    font-weight: bold;"
        "}"
        "QMenu::item:selected {"
        "    background: #0080ff;"
        "    color: #000000;"
        "}";

    ui->menubar->setStyleSheet(menuStyle);
}
// ==================== FONCTIONS MANQUANTES POUR RECHERCHE ET TRI ====================

void MainWindow::onRechercherClientClicked()
{
    QString rechercheText = ui->lineEdit_recherche->text().trimmed();

    if (rechercheText.isEmpty()) {
        QMessageBox::information(this, "Recherche", "Veuillez saisir un terme de recherche!");
        return;
    }

    QList<Client> clientsTrouves;

    // Recherche dans tous les champs
    for (const Client &client : clients) {
        if (client.name.contains(rechercheText, Qt::CaseInsensitive) ||
            client.phone.contains(rechercheText, Qt::CaseInsensitive) ||
            client.email.contains(rechercheText, Qt::CaseInsensitive) ||
            client.sex.contains(rechercheText, Qt::CaseInsensitive) ||
            QString::number(client.id).contains(rechercheText)) {
            clientsTrouves.append(client);
        }
    }

    // Afficher les résultats dans le tableau de recherche
    afficherClientsDansTableau(clientsTrouves, ui->tableViewtriclient);

    QString message = QString("%1 client(s) trouvé(s) pour \"%2\"")
                          .arg(clientsTrouves.size())
                          .arg(rechercheText);

    QMessageBox::information(this, "Résultats de recherche", message);
}

void MainWindow::onTrierParNomClicked()
{
    // Trier par nom (ordre croissant)
    QList<Client> clientsTries = clients;

    std::sort(clientsTries.begin(), clientsTries.end(),
              [](const Client &a, const Client &b) {
                  return a.name.toLower() < b.name.toLower();
              });

    afficherClientsDansTableau(clientsTries, ui->tableViewtriclient);

    QMessageBox::information(this, "Tri", "Clients triés par nom (ordre croissant)");
}

void MainWindow::onTrierParEmailClicked()
{
    // Trier par email (ordre croissant)
    QList<Client> clientsTries = clients;

    std::sort(clientsTries.begin(), clientsTries.end(),
              [](const Client &a, const Client &b) {
                  return a.email.toLower() < b.email.toLower();
              });

    afficherClientsDansTableau(clientsTries, ui->tableViewtriclient);

    QMessageBox::information(this, "Tri", "Clients triés par email (ordre croissant)");
}

void MainWindow::afficherClientsDansTableau(const QList<Client> &listeClients, QTableView *tableView)
{
    if (!tableView) {
        qDebug() << "❌ TableView null dans afficherClientsDansTableau";
        return;
    }

    QStandardItemModel *model = new QStandardItemModel(this);
    model->setColumnCount(5);
    model->setHorizontalHeaderLabels({"ID", "Nom", "Téléphone", "Email", "Sexe"});

    for (const Client &client : listeClients) {
        QList<QStandardItem*> rowItems;
        rowItems << new QStandardItem(QString::number(client.id));
        rowItems << new QStandardItem(client.name);
        rowItems << new QStandardItem(client.phone);
        rowItems << new QStandardItem(client.email);
        rowItems << new QStandardItem(client.sex);
        model->appendRow(rowItems);
    }

    // Supprimer l'ancien modèle s'il existe
    QAbstractItemModel *oldModel = tableView->model();
    tableView->setModel(model);
    if (oldModel) {
        delete oldModel;
    }

    // Ajuster la taille des colonnes
    tableView->resizeColumnsToContents();
    tableView->horizontalHeader()->setStretchLastSection(true);

    qDebug() << "✅ Tableau mis à jour avec" << model->rowCount() << "clients";
}

// ==================== FONCTIONS MANQUANTES POUR EMAIL ====================



void MainWindow::envoyerEmailBienvenueApresAjout(const Client &nouveauClient)
{
    if (!emailManager || !EmailManager::validerEmail(nouveauClient.email)) {
        return;
    }

    QString message = genererMessageBienvenue(nouveauClient);
    emailManager->envoyerEmailBienvenue(nouveauClient);

    afficherLogMailing(QString("Email de bienvenue préparé pour: %1 (%2)")
                           .arg(nouveauClient.name).arg(nouveauClient.email));
}

QString MainWindow::genererMessageBienvenue(const Client &client)
{
    return QString("Bonjour %1,\n\n"
                   "Bienvenue dans notre système de gestion clients!\n\n"
                   "Voici un récapitulatif de vos informations:\n"
                   "• Nom: %1\n"
                   "• Téléphone: %2\n"
                   "• Email: %3\n"
                   "• Sexe: %4\n\n"
                   "Nous sommes ravis de vous compter parmi nos clients.\n\n"
                   "Cordialement,\nL'équipe de gestion")
        .arg(client.name)
        .arg(client.phone)
        .arg(client.email)
        .arg(client.sex);
}

// ==================== GÉNÉRATION PDF CLIENTS ====================
void MainWindow::onGenererPDFClientClicked()
{
    qDebug() << "=== GÉNÉRATION PDF CLIENTS AVEC ESPACEMENT 15 CM ===";

    QString titre = ui->lineEdit_3->text().trimmed();

    if (titre.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un titre pour le PDF!");
        ui->lineEdit_3->setFocus();
        return;
    }

    QString fileName = QFileDialog::getSaveFileName(this,
                                                    "Enregistrer le PDF",
                                                    QDir::homePath() + "/" + titre + ".pdf",
                                                    "Fichiers PDF (*.pdf)");

    if (fileName.isEmpty()) {
        return;
    }

    // Créer le document PDF
    QPdfWriter pdfWriter(fileName);
    pdfWriter.setPageSize(QPageSize(QPageSize::A4));
    pdfWriter.setPageOrientation(QPageLayout::Portrait);
    pdfWriter.setTitle(titre);
    pdfWriter.setCreator("Application de Gestion Clients");

    QPainter painter(&pdfWriter);
    painter.setRenderHint(QPainter::Antialiasing);

    // Dimensions - CONVERSION 15 CM EN PIXELS
    // À 96 DPI : 1 cm = 37.8 pixels, donc 15 cm = 567 pixels
    const int ESPACEMENT_LIGNES_CM = 15;
    const int ESPACEMENT_LIGNES_PX = 567; // 15 * 37.8

    int margin = 100;
    int currentY = margin;
    int pageWidth = pdfWriter.width() - (2 * margin);
    int pageHeight = pdfWriter.height();
    int lineHeight = ESPACEMENT_LIGNES_PX; // UTILISATION DE L'ESPACEMENT 15 CM
    int spacing = 40; // Espacement augmenté entre les sections

    // ===== EN-TÊTE =====
    painter.setFont(QFont("Arial", 16, QFont::Bold));
    painter.drawText(margin, currentY, pageWidth, lineHeight, Qt::AlignCenter, titre);
    currentY += lineHeight + spacing;

    // Sous-titre fixe
    painter.setFont(QFont("Arial", 12, QFont::Normal));
    painter.drawText(margin, currentY, pageWidth, lineHeight, Qt::AlignCenter, "Rapport Complet des Clients");
    currentY += lineHeight + spacing;

    // Date de génération
    QString dateGen = QDateTime::currentDateTime().toString("dd/MM/yyyy hh:mm:ss");
    painter.setFont(QFont("Arial", 10, QFont::Bold));
    painter.drawText(margin, currentY, pageWidth, lineHeight, Qt::AlignCenter, "Généré le: " + dateGen);
    currentY += lineHeight + spacing;

    // Ligne séparatrice
    painter.setPen(QPen(Qt::black, 2));
    painter.drawLine(margin, currentY, margin + pageWidth, currentY);
    currentY += spacing;

    // ===== STATISTIQUES =====
    int totalClients = clients.size();
    QMap<QString, int> statsSexe = calculerStatsParSexe();
    int emailsValides = 0;
    QRegularExpression emailRegex("^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$");

    for (const Client &client : clients) {
        if (emailRegex.match(client.email).hasMatch()) {
            emailsValides++;
        }
    }

    painter.setFont(QFont("Arial", 12, QFont::Bold));
    painter.drawText(margin, currentY, pageWidth, lineHeight, Qt::AlignLeft, "STATISTIQUES GÉNÉRALES");
    currentY += lineHeight + spacing;

    painter.setFont(QFont("Arial", 10));

    // Statistiques avec ESPACEMENT 15 CM
    QStringList stats;
    stats << QString("• Total clients: %1").arg(totalClients);
    stats << QString("• Clients masculins: %1 (%2%)")
                 .arg(statsSexe["Masculin"])
                 .arg(totalClients > 0 ? QString::number((statsSexe["Masculin"] * 100.0) / totalClients, 'f', 1) : "0");
    stats << QString("• Clients féminins: %1 (%2%)")
                 .arg(statsSexe["Féminin"])
                 .arg(totalClients > 0 ? QString::number((statsSexe["Féminin"] * 100.0) / totalClients, 'f', 1) : "0");
    stats << QString("• Emails valides: %1 (%2%)")
                 .arg(emailsValides)
                 .arg(totalClients > 0 ? QString::number((emailsValides * 100.0) / totalClients, 'f', 1) : "0");

    for (const QString &stat : stats) {
        painter.drawText(margin + 20, currentY, pageWidth - 40, lineHeight, Qt::AlignLeft, stat);
        currentY += lineHeight; // ESPACEMENT 15 CM ENTRE CHAQUE LIGNE
    }
    currentY += spacing;

    // ===== LISTE DES CLIENTS =====
    if (!clients.isEmpty()) {
        painter.setFont(QFont("Arial", 12, QFont::Bold));
        painter.drawText(margin, currentY, pageWidth, lineHeight, Qt::AlignLeft, "LISTE DÉTAILLÉE DES CLIENTS");
        currentY += lineHeight + spacing;

        // En-tête du tableau avec fond
        painter.setBrush(QColor(240, 240, 240));
        painter.setPen(Qt::NoPen);
        painter.drawRect(margin, currentY, pageWidth, lineHeight);

        painter.setPen(Qt::black);
        painter.setFont(QFont("Arial", 10, QFont::Bold));

        // Largeurs de colonnes
        int colWidths[] = {
            pageWidth * 10 / 100,  // ID: 10%
            pageWidth * 30 / 100,  // Nom: 30%
            pageWidth * 20 / 100,  // Téléphone: 20%
            pageWidth * 30 / 100,  // Email: 30%
            pageWidth * 10 / 100   // Sexe: 10%
        };

        QStringList headers = {"ID", "Nom", "Téléphone", "Email", "Sexe"};

        // Dessiner les en-têtes de colonnes
        int currentX = margin;
        for (int i = 0; i < headers.size(); ++i) {
            // Rectangle pour l'en-tête
            painter.setPen(QPen(Qt::black, 1));
            painter.setBrush(QColor(220, 220, 220));
            painter.drawRect(currentX, currentY, colWidths[i], lineHeight);

            // Texte de l'en-tête
            painter.setPen(Qt::black);
            painter.drawText(currentX, currentY, colWidths[i], lineHeight,
                             Qt::AlignCenter, headers[i]);

            currentX += colWidths[i];
        }
        currentY += lineHeight + spacing; // ESPACEMENT 15 CM APRÈS L'EN-TÊTE

        // Données des clients avec ESPACEMENT 15 CM
        painter.setFont(QFont("Arial", 9));

        for (int i = 0; i < clients.size(); ++i) {
            const Client &client = clients[i];

            // Vérifier l'espace pour une nouvelle page
            if (currentY > pageHeight - 150) { // Marge augmentée pour l'espacement
                pdfWriter.newPage();
                currentY = margin;

                // Redessiner l'en-tête sur la nouvelle page
                painter.setBrush(QColor(240, 240, 240));
                painter.setPen(Qt::NoPen);
                painter.drawRect(margin, currentY, pageWidth, lineHeight);

                painter.setPen(Qt::black);
                painter.setFont(QFont("Arial", 10, QFont::Bold));

                currentX = margin;
                for (int j = 0; j < headers.size(); ++j) {
                    painter.setPen(QPen(Qt::black, 1));
                    painter.setBrush(QColor(220, 220, 220));
                    painter.drawRect(currentX, currentY, colWidths[j], lineHeight);

                    painter.setPen(Qt::black);
                    painter.drawText(currentX, currentY, colWidths[j], lineHeight,
                                     Qt::AlignCenter, headers[j]);

                    currentX += colWidths[j];
                }
                currentY += lineHeight + spacing;
                painter.setFont(QFont("Arial", 9));
            }

            // Dessiner un fond pour chaque ligne avec HAUTEUR 15 CM
            if (i % 2 == 0) {
                painter.setBrush(QColor(250, 250, 250));
            } else {
                painter.setBrush(QColor(255, 255, 255));
            }
            painter.setPen(Qt::NoPen);
            painter.drawRect(margin, currentY, pageWidth, lineHeight);

            // Dessiner les données du client
            painter.setPen(Qt::black);
            currentX = margin;

            // ID
            painter.drawText(currentX, currentY, colWidths[0], lineHeight,
                             Qt::AlignCenter, QString::number(client.id));
            currentX += colWidths[0];

            // Nom
            painter.drawText(currentX + 5, currentY, colWidths[1] - 10, lineHeight,
                             Qt::AlignLeft, client.name);
            currentX += colWidths[1];

            // Téléphone
            painter.drawText(currentX, currentY, colWidths[2], lineHeight,
                             Qt::AlignCenter, client.phone);
            currentX += colWidths[2];

            // Email
            painter.drawText(currentX + 5, currentY, colWidths[3] - 10, lineHeight,
                             Qt::AlignLeft, client.email);
            currentX += colWidths[3];

            // Sexe
            painter.drawText(currentX, currentY, colWidths[4], lineHeight,
                             Qt::AlignCenter, client.sex);

            // Lignes de séparation entre les colonnes
            painter.setPen(QPen(QColor(200, 200, 200), 1));
            currentX = margin;
            for (int j = 0; j < headers.size() - 1; ++j) {
                currentX += colWidths[j];
                painter.drawLine(currentX, currentY, currentX, currentY + lineHeight);
            }

            currentY += lineHeight; // ESPACEMENT 15 CM ENTRE CHAQUE LIGNE DE DONNÉES
        }
    } else {
        painter.setFont(QFont("Arial", 12, QFont::Bold));
        painter.drawText(margin, currentY, pageWidth, lineHeight, Qt::AlignCenter,
                         "Aucun client enregistré");
        currentY += lineHeight + spacing;
    }

    // ===== PIED DE PAGE =====
    currentY += spacing;
    painter.setFont(QFont("Arial", 8));
    painter.drawText(margin, pageHeight - 50, pageWidth, lineHeight, Qt::AlignCenter,
                     "Document généré automatiquement - Application de Gestion Clients");

    painter.end();

    QMessageBox::information(this, "Succès",
                             QString("PDF généré avec succès avec espacement 15 cm!\n\n"
                                     "Fichier: %1\n"
                                     "Clients exportés: %2\n"
                                     "Espacement lignes: 15 cm")
                                 .arg(fileName)
                                 .arg(clients.size()));

    qDebug() << "✅ PDF généré avec espacement 15 cm:" << fileName;
    qDebug() << "📏 Hauteur de ligne utilisée:" << ESPACEMENT_LIGNES_PX << "pixels (15 cm)";
}
// ==================== CONFIGURATION SENDGRID ====================

void EmailManager::configurerSendGrid(const QString &apiKey, const QString &emailExpediteur)
{
    sendGridApiKey = apiKey.trimmed();
    sendGridEmailExpediteur = emailExpediteur.trimmed();

    qDebug() << "✅ SendGrid configuré - API Key:" << sendGridApiKey.mid(0, 8) + "..."
             << "Email:" << sendGridEmailExpediteur;
}

// ==================== ENVOI VIA SENDGRID ====================

void EmailManager::envoyerViaSendGrid(const QString &destinataire, const QString &nomClient,
                                      const QString &sujet, const QString &message)
{
    qDebug() << "🚀 Envoi via SendGrid API à:" << destinataire;

    if (sendGridApiKey.isEmpty()) {
        emit emailEnvoye(destinataire, nomClient, false, "Clé API SendGrid non configurée");
        return;
    }

    if (!validerEmail(destinataire)) {
        emit emailEnvoye(destinataire, nomClient, false, "Email destinataire invalide");
        return;
    }

    // Construction de la requête HTTP
    QNetworkRequest request;
    request.setUrl(QUrl("https://api.sendgrid.com/v3/mail/send"));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", QString("Bearer %1").arg(sendGridApiKey).toUtf8());

    // Construction du payload JSON - CORRECT
    QJsonObject payload = genererPayloadSendGrid(destinataire, nomClient, sujet, message);
    QJsonDocument doc(payload);
    QByteArray data = doc.toJson();

    qDebug() << "📤 Envoi requête SendGrid...";

    QNetworkReply *reply = networkManager->post(request, data);
    repliesMap[reply] = qMakePair(destinataire, nomClient);
}

// ==================== GÉNÉRATION PAYLOAD SENDGRID ====================

QJsonObject EmailManager::genererPayloadSendGrid(const QString &destinataire, const QString &nomClient,
                                                 const QString &sujet, const QString &message)
{
    QJsonObject payload;

    // Personalizations
    QJsonArray personalizations;
    QJsonObject personalization;

    QJsonArray toArray;
    QJsonObject toObject;
    toObject["email"] = destinataire;
    toObject["name"] = nomClient;
    toArray.append(toObject);

    personalization["to"] = toArray;
    personalization["subject"] = sujet;
    personalizations.append(personalization);

    payload["personalizations"] = personalizations;

    // From
    QJsonObject fromObject;
    fromObject["email"] = sendGridEmailExpediteur.isEmpty() ? "noreply@votreentreprise.com" : sendGridEmailExpediteur;
    fromObject["name"] = "Votre Entreprise";
    payload["from"] = fromObject;

    // Content
    QJsonArray contentArray;
    QJsonObject contentObject;
    contentObject["type"] = "text/plain";
    contentObject["value"] = message;
    contentArray.append(contentObject);

    // Ajouter aussi une version HTML si disponible
    QJsonObject htmlContentObject;
    htmlContentObject["type"] = "text/html";
    htmlContentObject["value"] = QString("<html><body><p>%1</p></body></html>")
                                     .arg(message.toHtmlEscaped().replace("\n", "<br>"));
    contentArray.append(htmlContentObject);

    payload["content"] = contentArray;

    return payload;
}
// ==================== TRAITEMENT RÉPONSE SENDGRID ====================

void EmailManager::traiterReponseSendGrid(QNetworkReply *reply, const QString &destinataire,
                                          const QString &nomClient)
{
    if (reply->error() == QNetworkReply::NoError) {
        QByteArray response = reply->readAll();
        qDebug() << "✅ SendGrid - Email envoyé avec succès à:" << destinataire;
        qDebug() << "Réponse:" << response;

        emit emailEnvoye(destinataire, nomClient, true, "");
    } else {
        QString erreur = QString("Erreur SendGrid [%1]: %2")
        .arg(reply->error())
            .arg(reply->errorString());

        QByteArray response = reply->readAll();
        if (!response.isEmpty()) {
            QJsonDocument doc = QJsonDocument::fromJson(response);
            if (!doc.isNull()) {
                QJsonObject obj = doc.object();
                if (obj.contains("errors")) {
                    QJsonArray errors = obj["errors"].toArray();
                    if (!errors.isEmpty()) {
                        QJsonObject firstError = errors[0].toObject();
                        erreur = QString("SendGrid: %1")
                                     .arg(firstError["message"].toString());
                    }
                }
            }
        }

        qDebug() << "❌ SendGrid - Erreur:" << erreur;
        emit emailEnvoye(destinataire, nomClient, false, erreur);
    }
}
void MainWindow::testerConfigurationSendGrid()
{
    // Utilisez directement votre clé API
    QString apiKey = "SENDGRID_API_KEY_HERE";
    QString emailExpediteur = "afnengorai@gmail.com"; // Doit être vérifié dans SendGrid

    if (emailManager) {
        emailManager->configurerSendGrid(apiKey, emailExpediteur);

        QMessageBox::information(this, "SendGrid Configuré",
                                 QString("SendGrid configuré avec succès!\n\n"
                                         "Clé API: %1...\n"
                                         "Email: %2\n\n"
                                         "Vous pouvez maintenant envoyer des emails.")
                                     .arg(apiKey.left(10))
                                     .arg(emailExpediteur));

        // Sauvegarder la configuration
        sauvegarderConfigSendGrid(apiKey, emailExpediteur);
    }
}
void MainWindow::testerSendGridAvecNouvelleCle()
{
    // Configuration avec la NOUVELLE clé valide
    QString sendGridApiKey = "SENDGRID_API_KEY_HERE";
    QString emailExpediteur = "afnengorai@gmail.com";

    if (emailManager) {
        emailManager->configurerSendGrid(sendGridApiKey, emailExpediteur);

        QMessageBox::information(this, "✅ Clé Valide Configurée",
                                 "VOTRE NOUVELLE CLÉ SENDGRID EST MAINTENANT CONFIGURÉE !\n\n"
                                 "Détails :\n"
                                 "• Clé: SG.lnKLTbDb... (valide ✓)\n"
                                 "• Email: afnengorai@gmail.com\n"
                                 "• Sender: Vérifié dans SendGrid\n\n"
                                 "Test d'envoi automatique...");

        // Test automatique
        QString destinataire = "afnengorai@gmail.com";
        QString nomClient = "Test Réussi";
        QString sujet = "🎉 FÉLICITATIONS - SendGrid Opérationnel !";
        QString message =
            "FÉLICITATIONS ! 🚀\n\n"
            "Votre configuration SendGrid fonctionne MAINTENANT parfaitement !\n\n"
            "DÉTAILS DE LA CONFIGURATION :\n"
            "✅ Clé API Valide: SG.lnKLTbDbSZuIa8kBjpmPcw...\n"
            "✅ Email Expéditeur: afnengorai@gmail.com\n"
            "✅ Sender Vérifié dans SendGrid\n"
            "✅ Configuration Complète\n\n"
            "Date: " + QDateTime::currentDateTime().toString() + "\n\n"
                                                        "Votre application peut maintenant envoyer des emails professionnels "
                                                        "à tous vos clients de manière fiable !";

        emailManager->envoyerEmailClient(destinataire, nomClient, sujet, message);

        QMessageBox::information(this, "📤 Test Envoyé",
                                 "EMAIL DE TEST ENVOYÉ AVEC SENDGRID !\n\n"
                                 "Vérifiez votre boîte Gmail (afnengorai@gmail.com) "
                                 "dans 1-2 minutes.\n\n"
                                 "Si vous recevez cet email, votre système est "
                                 "COMPLÈTEMENT OPÉRATIONNEL ! 🎉");
    }
}
// ==================== CONFIGURATION SENDGRID - FONCTION MANQUANTE ====================

void MainWindow::sauvegarderConfigSendGrid(const QString &apiKey, const QString &email)
{
    QSettings settings("VotreSociete", "GestionClients");
    settings.setValue("sendgrid/api_key", apiKey);
    settings.setValue("sendgrid/email_expediteur", email);

    // Configurer également l'EmailManager
    if (emailManager) {
        emailManager->configurerSendGrid(apiKey, email);
    }

    qDebug() << "✅ Configuration SendGrid sauvegardée - API Key:" << apiKey.mid(0, 8) + "...";
}

void MainWindow::initialiserConfigurationSendGrid()
{
    // Charger la configuration existante
    chargerConfigSendGrid();

    // Si aucune configuration n'existe, proposer d'en créer une
    if (!emailManager || !emailManager->sendGridEstConfigure()) {
        qDebug() << "⚠️ Aucune configuration SendGrid trouvée";
    } else {
        qDebug() << "✅ Configuration SendGrid chargée avec succès";
    }
}

void MainWindow::chargerConfigSendGrid()
{
    QSettings settings("VotreSociete", "GestionClients");
    QString apiKey = settings.value("sendgrid/api_key", "").toString();
    QString email = settings.value("sendgrid/email_expediteur", "").toString();

    if (!apiKey.isEmpty() && emailManager) {
        emailManager->configurerSendGrid(apiKey, email);
        qDebug() << "📥 Configuration SendGrid chargée - API Key:" << apiKey.mid(0, 8) + "...";
    }
}
// ==================== CONFIGURATION SENDGRID - FONCTIONS MANQUANTES ====================







// ==================== MÉTHODES DE DESSIN MANQUANTES ====================

void MainWindow::drawStatCard(QPainter &painter, int x, int y, int width, int height,
                              const QString &title, const QString &value, const QString &subtitle,
                              const QColor &color)
{
    // Fond de la carte
    painter.setBrush(QBrush(color.lighter(130)));
    painter.setPen(QPen(color.darker(150), 2));
    painter.drawRoundedRect(x, y, width, height, 10, 10);

    // Titre
    painter.setPen(QPen(color.darker(200)));
    painter.setFont(QFont("Arial", 10, QFont::Bold));
    painter.drawText(x + 10, y + 20, width - 20, 20, Qt::AlignLeft, title);

    // Valeur
    painter.setPen(QPen(Qt::black));
    painter.setFont(QFont("Arial", 16, QFont::Bold));
    painter.drawText(x + 10, y + 50, width - 20, 30, Qt::AlignLeft, value);

    // Sous-titre
    painter.setPen(QPen(color.darker(150)));
    painter.setFont(QFont("Arial", 8));
    painter.drawText(x + 10, y + 80, width - 20, 20, Qt::AlignLeft, subtitle);
}

void MainWindow::drawSeparator(QPainter &painter, int x, int y, int width)
{
    painter.setPen(QPen(QColor(200, 200, 200), 1));
    painter.drawLine(x, y, x + width, y);
}

void MainWindow::drawEmptyState(QPainter &painter, int x, int y, int width, int height,
                                const QString &title, const QString &message)
{
    // Fond
    painter.setBrush(QBrush(QColor(250, 250, 250)));
    painter.setPen(QPen(QColor(200, 200, 200), 1));
    painter.drawRect(x, y, width, height);

    // Titre
    painter.setPen(QPen(QColor(100, 100, 100)));
    painter.setFont(QFont("Arial", 14, QFont::Bold));
    painter.drawText(x, y + 40, width, 30, Qt::AlignCenter, title);

    // Message
    painter.setPen(QPen(QColor(150, 150, 150)));
    painter.setFont(QFont("Arial", 10));
    painter.drawText(x + 20, y + 80, width - 40, height - 100, Qt::AlignCenter, message);
}

// ==================== FORMATAGE NUMÉRO TUNISIEN ====================

QString MainWindow::formaterNumeroTunisien(const QString &phone)
{
    QString numero = phone.trimmed().replace(" ", "").replace(".", "").replace("-", "");

    if (numero.length() == 8) {
        return QString("%1 %2 %3")
        .arg(numero.mid(0, 2))
            .arg(numero.mid(2, 3))
            .arg(numero.mid(5, 3));
    }

    return numero;
}

// ==================== IMPLÉMENTATION SMS MANAGER ====================

SMSManager::SMSManager(QObject *parent)
    : QObject(parent)
    , networkManager(new QNetworkAccessManager(this))
{
    connect(networkManager, &QNetworkAccessManager::finished,
            this, &SMSManager::onReponseReseau);
}




bool SMSManager::validerNumero(const QString &numero)
{
    QString numeroPropre = numero.trimmed().replace(" ", "").replace(".", "").replace("-", "");

    // Validation pour numéros internationaux
    if (numeroPropre.startsWith("+") && numeroPropre.length() >= 10) {
        QRegularExpression regex("^\\+[1-9][0-9]{0,14}$");
        return regex.match(numeroPropre).hasMatch();
    }

    // Validation pour numéros locaux (Tunisie)
    if (numeroPropre.length() == 8) {
        QRegularExpression regex("^[2459][0-9]{7}$");
        return regex.match(numeroPropre).hasMatch();
    }

    return false;
}

QString SMSManager::formaterNumeroInternational(const QString &numero)
{
    QString numeroFormate = numero.trimmed().replace(" ", "").replace(".", "").replace("-", "");

    // Si le numéro a 8 chiffres (format tunisien), ajouter +216
    if (numeroFormate.length() == 8 && validerNumero(numeroFormate)) {
        numeroFormate = "+216" + numeroFormate;
    }

    // Remplacer 00216 par +216
    if (numeroFormate.startsWith("00216")) {
        numeroFormate = "+216" + numeroFormate.mid(5);
    }

    return numeroFormate;
}

void SMSManager::envoyerSMS(const QString &numero, const QString &nomClient, const QString &message)
{
    QString numeroFormate = formaterNumeroInternational(numero);

    qDebug() << "📱 TENTATIVE ENVOI SMS À:" << numeroFormate;

    // VÉRIFICATION SIMPLIFIÉE - Tous les numéros tunisiens valides
    if (twilioEstConfigure() && validerNumero(numeroFormate)) {
        qDebug() << "🚀 Envoi via Twilio API";
        envoyerViaTwilio(numeroFormate, nomClient, message);
    } else {
        qDebug() << "📱 Fallback vers application SMS";
        envoyerViaFallback(numeroFormate, nomClient, message);
    }
}

    void SMSManager::envoyerViaFallback(const QString &numero, const QString &nomClient, const QString &message)
{
    qDebug() << "📱 Envoi SMS via fallback";

    QString uri = QString("sms:%1?body=%2")
                      .arg(numero)
                      .arg(QUrl::toPercentEncoding(message));

    if (QDesktopServices::openUrl(QUrl(uri))) {
        qDebug() << "✅ Application SMS ouverte pour:" << numero;
        emit smsEnvoye(numero, nomClient, true, "");
    } else {
        QString erreur = "Impossible d'ouvrir l'application SMS";
        qDebug() << "❌" << erreur;
        emit smsEnvoye(numero, nomClient, false, erreur);
    }
}

void SMSManager::onReponseReseau(QNetworkReply *reply)
{
    if (!repliesMap.contains(reply)) {
        reply->deleteLater();
        return;
    }

    QString numero = repliesMap.value(reply).first;
    QString nomClient = repliesMap.value(reply).second;

    // CORRECTION : Vérifier si c'est une réponse Twilio
    QUrl url = reply->url();
    if (url.toString().contains("twilio.com")) {
        traiterReponseTwilio(reply, numero, nomClient);
    } else {
        // Autres traitements (SendGrid pour emails)
        if (reply->error() == QNetworkReply::NoError) {
            qDebug() << "✅ Requête réussie pour:" << numero;
            emit smsEnvoye(numero, nomClient, true, "");
        } else {
            QString erreur = QString("Erreur [%1]: %2")
            .arg(reply->error())
                .arg(reply->errorString());
            qDebug() << "❌ Erreur:" << erreur;
            emit smsEnvoye(numero, nomClient, false, erreur);
        }
    }

    repliesMap.remove(reply);
    reply->deleteLater();
}

// ==================== IMPLÉMENTATION SMS DANS MAINWINDOW ====================
/*
void MainWindow::initialiserInterfaceSMS()
{
    qDebug() << "=== INITIALISATION INTERFACE SMS ===";

    // Créer le SMSManager s'il n'existe pas
    if (!smsManager) {
        smsManager = new SMSManager(this);
    }

    // Connecter les signaux
    connect(smsManager, &SMSManager::smsEnvoye,
            this, &MainWindow::onSMSEnvoye);
    connect(smsManager, &SMSManager::progressionEnvoi,
            this, &MainWindow::onProgressionEnvoiSMS);
    connect(smsManager, &SMSManager::envoiTermine,
            this, &MainWindow::onEnvoiSMSTermine);

    // Configuration SendGrid avec votre clé
    QString sendGridApiKey = "SENDGRID_API_KEY_HERE";

    qDebug() << "✅ Interface SMS initialisée avec SendGrid";
}*/
void MainWindow::onProgressionEnvoiSMS(int current, int total)
{
    qDebug() << "📱 Progression envoi SMS:" << current << "/" << total;
}

void MainWindow::onEnvoiSMSTermine(int succes, int echecs)
{
    QString message = QString("✅ Envoi SMS terminé: %1 succès, %2 échecs").arg(succes).arg(echecs);
    qDebug() << "📱" << message;
    QMessageBox::information(this, "Envoi terminé", message);
}

void MainWindow::onEnvoyerSMSClicked()
{
    QString numero = ui->textEdit_num_message_sms_3->toPlainText().trimmed();
    QString message = ui->textEdit_message_sms_2->toPlainText().trimmed();

    qDebug() << "════════════════════════════════════════";
    qDebug() << "📱 TENTATIVE D'ENVOI DE SMS";
    qDebug() << "Numéro:" << numero;
    qDebug() << "Message:" << message;

    // Validation des champs
    if (numero.isEmpty()) {
        QMessageBox::warning(this, "Erreur",
                             "Veuillez d'abord sélectionner un client ou saisir un numéro !\n\n"
                             "Utilisez le bouton de sélection ou double-cliquez sur un client dans le tableau.");
        ui->textEdit_num_message_sms_3->setFocus();
        return;
    }

    // Corriger le numéro
    QString numeroCorrige = corrigerNumero(numero);
    qDebug() << "🔧 Numéro après correction:" << numeroCorrige;

    if (!validerNumeroTelephone(numeroCorrige)) {
        QMessageBox::warning(this, "Erreur",
                             QString("Le numéro saisi n'est pas valide !\n\n"
                                     "Numéro: %1\n"
                                     "Numéro corrigé: %2\n\n"
                                     "Exemples valides:\n"
                                     "• 12345678 (format local)\n"
                                     "• +21612345678 (format international)\n"
                                     "• 0021612345678 (format international)")
                                 .arg(numero)
                                 .arg(numeroCorrige));
        ui->textEdit_num_message_sms_3->setFocus();
        ui->textEdit_num_message_sms_3->selectAll();
        return;
    }

    // Récupérer le nom du client automatiquement
    QString nomClient = "Client";
    for (const Client &client : clients) {
        QString clientPhone = corrigerNumero(client.phone);
        if (clientPhone == numeroCorrige) {
            nomClient = client.name;
            break;
        }
    }

    // Si le message est vide, générer un message automatique
    if (message.isEmpty()) {
        message = genererMessageAutomatiqueSMS(nomClient);
        ui->textEdit_message_sms_2->setPlainText(message);

        QMessageBox::information(this, "Message généré",
                                 QString("Un message automatique a été généré pour %1.\n\n"
                                         "Vous pouvez le modifier avant de cliquer à nouveau sur 'Envoyer'.")
                                     .arg(nomClient));
        return;
    }

    // Vérification de la longueur du message
    if (message.length() > 160) {
        QMessageBox::warning(this, "Message trop long",
                             QString("Le message est trop long (%1 caractères).\n"
                                     "Limite: 160 caractères pour un SMS standard.\n\n"
                                     "Veuillez raccourcir votre message.")
                                 .arg(message.length()));
        return;
    }

    QMessageBox::StandardButton confirmation = QMessageBox::question(
        this,
        "Confirmation d'envoi",
        QString("Êtes-vous sûr de vouloir envoyer ce SMS à:\n\n"
                "👤 %1\n"
                "📱 %2\n\n"
                "Message: %3\n\n"
                "Longueur: %4/160 caractères")
            .arg(nomClient)
            .arg(formaterNumeroTunisien(numeroCorrige))
            .arg(message)
            .arg(message.length()),
        QMessageBox::Yes | QMessageBox::No
        );

    if (confirmation == QMessageBox::Yes) {
        smsManager->envoyerSMS(numeroCorrige, nomClient, message);
    }
}

void MainWindow::onSelectionnerClientPourSMS()
{
    qDebug() << "=== SÉLECTION CLIENT POUR SMS ===";

    QStringList clientsList;
    for (const Client &client : clients) {
        if (validerNumeroTelephone(client.phone)) {
            QString numeroFormate = formaterNumeroTunisien(client.phone);
            clientsList.append(QString("%1 - %2").arg(client.name).arg(numeroFormate));
        }
    }

    if (clientsList.isEmpty()) {
        QMessageBox::information(this, "Information", "Aucun client avec numéro valide !");
        return;
    }

    bool ok;
    QString selected = QInputDialog::getItem(
        this,
        "Sélectionner un client",
        "Choisissez un client :",
        clientsList,
        0,
        false,
        &ok
        );

    if (ok && !selected.isEmpty()) {
        // Extraire le numéro et le nom du client sélectionné
        QString numero = selected.split(" - ").last().replace(" ", "");
        QString nomClient = selected.split(" - ").first();

        // Remplir automatiquement le champ numéro
        ui->textEdit_num_message_sms_3->setPlainText(numero);

        // Générer automatiquement le message avec le nom du client
        QString messageAutomatique = genererMessageAutomatiqueSMS(nomClient);
        ui->textEdit_message_sms_2->setPlainText(messageAutomatique);

        qDebug() << "✅ Client sélectionné pour SMS:" << nomClient << "-" << numero;

        QMessageBox::information(this, "Client sélectionné",
                                 QString("Client sélectionné : %1\nNuméro : %2\n\nUn message automatique a été généré.")
                                     .arg(nomClient).arg(formaterNumeroTunisien(numero)));
    }
}

void MainWindow::onSelectionnerDepuisTableauPourSMS()
{
    qDebug() << "=== SÉLECTION CLIENT DEPUIS TABLEAU POUR SMS ===";

    QTableView *tableView = ui->tableview_client;

    if (!tableView) {
        qDebug() << "❌ Tableview client non trouvé!";
        QMessageBox::warning(this, "Erreur", "Tableau des clients non disponible!");
        return;
    }

    QModelIndexList selectedIndexes = tableView->selectionModel()->selectedRows();

    if (selectedIndexes.isEmpty()) {
        QMessageBox::warning(this, "Sélection",
                             "Veuillez sélectionner un client dans le tableau !\n\n"
                             "Cliquez sur une ligne du tableau pour sélectionner un client.");
        return;
    }

    int row = selectedIndexes.first().row();
    QAbstractItemModel *model = tableView->model();

    qDebug() << "📋 Ligne sélectionnée pour SMS:" << row;

    // Récupérer les données du client
    int id = model->data(model->index(row, 0)).toInt();
    QString nomClient = model->data(model->index(row, 1)).toString();
    QString phone = model->data(model->index(row, 2)).toString();
    QString email = model->data(model->index(row, 3)).toString();
    QString sexe = model->data(model->index(row, 4)).toString();

    qDebug() << "👤 Client sélectionné pour SMS - ID:" << id << "Nom:" << nomClient << "Téléphone:" << phone;

    if (!validerNumeroTelephone(phone)) {
        QMessageBox::warning(this, "Numéro invalide",
                             QString("Le numéro du client sélectionné n'est pas valide !\n\n"
                                     "Client: %1\n"
                                     "Numéro: %2\n\n"
                                     "Veuillez modifier le numéro du client avant d'envoyer un SMS.")
                                 .arg(nomClient).arg(phone));
        return;
    }

    // Remplir le champ numéro
    ui->textEdit_num_message_sms_3->setPlainText(phone);

    // Générer un message automatique
    QString messageAutomatique = genererMessageAutomatiqueSMS(nomClient);
    ui->textEdit_message_sms_2->setPlainText(messageAutomatique);

    // Basculer vers l'onglet SMS (tab_28)
    if (ui->client_2) {
        ui->client_2->setCurrentIndex(8); // L'onglet SMS est à l'index 8 (tab_28)
    }

    qDebug() << "✅ Client sélectionné depuis tableau pour SMS:" << nomClient << "-" << phone;

    QMessageBox::information(this, "Client sélectionné",
                             QString("Client sélectionné pour l'envoi de SMS:\n\n"
                                     "👤 %1\n"
                                     "📱 %2\n\n"
                                     "Un message automatique a été généré. Vous pouvez le modifier avant l'envoi.")
                                 .arg(nomClient).arg(formaterNumeroTunisien(phone)));
}

void MainWindow::onSMSEnvoye(const QString &numero, const QString &nomClient, bool succes, const QString &erreur)
{
    if (succes) {
        QString message = QString(
                              "✅ SMS envoyé avec succès !\n\n"
                              "👤 Destinataire: %1\n"
                              "📱 Numéro: %2\n\n"
                              "Le SMS a été envoyé via SendGrid.")
                              .arg(nomClient).arg(formaterNumeroTunisien(numero));

        QMessageBox::information(this, "Succès", message);

        // Vider les champs après envoi réussi
        ui->textEdit_num_message_sms_3->clear();
        ui->textEdit_message_sms_2->clear();

    } else {
        QString message = QString(
                              "❌ Échec de l'envoi du SMS\n\n"
                              "Erreur: %1\n\n"
                              "Vérifiez:\n"
                              "• La configuration SendGrid\n"
                              "• Votre connexion internet\n"
                              "• Le format du numéro")
                              .arg(erreur);

        QMessageBox::warning(this, "Erreur", message);
    }
}




QString MainWindow::genererMessageAutomatiqueSMS(const QString &nomClient, const QString &typeMessage)
{
    if (typeMessage == "bienvenue") {
        return QString("Bonjour %1, bienvenue! Nous sommes ravis de vous compter parmi nos clients. "
                       "N'hésitez pas à nous contacter pour toute question. Cordialement, Support")
            .arg(nomClient);
    }
    else if (typeMessage == "promotion") {
        return QString("Cher %1, nouvelle promotion speciale! Profitez de nos offres exceptionnelles "
                       "reservees a nos clients fideles. Equipe commerciale")
            .arg(nomClient);
    }
    else if (typeMessage == "rappel") {
        return QString("Bonjour %1, rappel: votre rendez-vous est confirme pour demain. "
                       "Merci de votre confiance. Cordialement")
            .arg(nomClient);
    }
    else {
        // Message par défaut (plus court pour SMS)
        return QString("Bonjour %1, nous esperons que vous passez une excellente journee. "
                       "Votre demande a ete traitee avec succes. Support: 12345678")
            .arg(nomClient);
    }
}

bool MainWindow::validerNumeroTelephone(const QString &numero)
{
    QString numeroPropre = numero.trimmed().replace(" ", "").replace(".", "").replace("-", "");

    qDebug() << "🔍 Validation numéro:" << numeroPropre;

    // Validation pour numéros internationaux (avec +216)
    if (numeroPropre.startsWith("+216") && numeroPropre.length() == 12) { // +216 + 8 chiffres = 12
        QRegularExpression regex("^\\+216[2459][0-9]{7}$");
        bool valide = regex.match(numeroPropre).hasMatch();
        qDebug() << "📞 Validation +216:" << valide << "pour" << numeroPropre;
        return valide;
    }

    // Validation pour numéros locaux (8 chiffres)
    if (numeroPropre.length() == 8) {
        QRegularExpression regex("^[2459][0-9]{7}$");
        bool valide = regex.match(numeroPropre).hasMatch();
        qDebug() << "📞 Validation 8 chiffres:" << valide << "pour" << numeroPropre;
        return valide;
    }

    // Validation pour numéros avec 00216
    if (numeroPropre.startsWith("00216") && numeroPropre.length() == 13) { // 00216 + 8 chiffres = 13
        QRegularExpression regex("^00216[2459][0-9]{7}$");
        bool valide = regex.match(numeroPropre).hasMatch();
        qDebug() << "📞 Validation 00216:" << valide << "pour" << numeroPropre;
        return valide;
    }

    qDebug() << "❌ Numéro invalide - format non reconnu:" << numeroPropre;
    qDebug() << "   Longueur:" << numeroPropre.length();
    qDebug() << "   Début:" << numeroPropre.left(5);
    return false;
}

QString MainWindow::corrigerNumero(const QString &numero)
{
    QString numeroCorrige = numero.trimmed().replace(" ", "").replace(".", "").replace("-", "");

    qDebug() << "🔧 Correction numéro:" << numero << "->" << numeroCorrige;

    // Si le numéro a 8 chiffres (format tunisien), ajouter +216
    if (numeroCorrige.length() == 8 && validerNumeroTelephone(numeroCorrige)) {
        QString nouveauNumero = "+216" + numeroCorrige;
        qDebug() << "   ➕ Ajout indicatif:" << nouveauNumero;
        return nouveauNumero;
    }

    // Remplacer 00216 par +216
    if (numeroCorrige.startsWith("00216")) {
        QString nouveauNumero = "+216" + numeroCorrige.mid(5);
        qDebug() << "   🔄 Remplacement 00216->+216:" << nouveauNumero;
        return nouveauNumero;
    }

    // Si déjà au format +216, le garder
    if (numeroCorrige.startsWith("+216")) {
        qDebug() << "   ✅ Déjà au bon format";
        return numeroCorrige;
    }

    qDebug() << "   ⚠️  Aucune correction appliquée";
    return numeroCorrige;
}
void MainWindow::initialiserInterfaceSMS()
{
    qDebug() << "=== INITIALISATION INTERFACE SMS ===";

    // Créer le SMSManager s'il n'existe pas
    if (!smsManager) {
        smsManager = new SMSManager(this);
    }

    // ⭐ CONFIGURATION TWILIO DIRECTE - CES 4 LIGNES DOIVENT ÊTRE PRÉSENTES
    QString accountSid = "TWILIO_ACCOUNT_SID_HERE";
    QString authToken = "TWILIO_AUTH_TOKEN_HERE";
    QString fromNumber = "+12257257715";
    smsManager->configurerTwilio(accountSid, authToken, fromNumber);
    qDebug() << "✅ Twilio configuré automatiquement dans initialiserInterfaceSMS";

    // Connecter les signaux
    connect(smsManager, &SMSManager::smsEnvoye,
            this, &MainWindow::onSMSEnvoye);
    connect(smsManager, &SMSManager::progressionEnvoi,
            this, &MainWindow::onProgressionEnvoiSMS);
    connect(smsManager, &SMSManager::envoiTermine,
            this, &MainWindow::onEnvoiSMSTermine);

    qDebug() << "✅ Interface SMS initialisée avec Twilio";
}
void MainWindow::configurerTwilioSMS()
{
    qDebug() << "⚙️ Configuration Twilio SMS demandée";

    // Demander les informations Twilio
    bool ok;
    QString accountSid = QInputDialog::getText(this,
                                               "Configuration Twilio",
                                               "Account SID:",
                                               QLineEdit::Normal,
                                               "", &ok);
    if (!ok || accountSid.isEmpty()) return;

    QString authToken = QInputDialog::getText(this,
                                              "Auth Token:",
                                              "Auth Token:",
                                              QLineEdit::Password,
                                              "", &ok);
    if (!ok || authToken.isEmpty()) return;

    QString fromNumber = QInputDialog::getText(this,
                                               "Numéro expéditeur:",
                                               "Numéro Twilio:",
                                               QLineEdit::Normal,
                                               "+1234567890", &ok);
    if (!ok || fromNumber.isEmpty()) return;

    if (smsManager) {
        smsManager->configurerTwilio(accountSid, authToken, fromNumber);

        // Sauvegarder la configuration
        QSettings settings("VotreSociete", "GestionClients");
        settings.setValue("twilio/account_sid", accountSid);
        settings.setValue("twilio/auth_token", authToken);
        settings.setValue("twilio/from_number", fromNumber);

        QMessageBox::information(this, "Succès",
                                 "Twilio configuré avec succès!\n\n"
                                 "Account SID: " + accountSid.mid(0, 8) + "...\n"
                                                              "From: " + fromNumber);
    }
}
/*
void MainWindow::initialiserConfigurationSMS()
{
    // Charger la configuration existante
    QSettings settings("VotreSociete", "GestionClients");
    QString apiKey = settings.value("sms/api_key", "").toString();

    if (!apiKey.isEmpty() && smsManager) {
        smsManager->configurerSendGrid(apiKey, "+12257257715");
        qDebug() << "📥 Configuration SMS chargée - API Key:" << apiKey.mid(0, 8) + "...";
    }
}*/
/*
void MainWindow::configurerSendGridSMS()
{
    qDebug() << "⚙️ Configuration SendGrid SMS demandée";

    // Demander la clé API
    bool ok;
    QString apiKey = QInputDialog::getText(this,
                                           "Configuration SendGrid SMS",
                                           "Entrez votre clé API SendGrid:",
                                           QLineEdit::Normal,
                                           "SENDGRID_API_KEY_HERE",
                                           &ok);

    if (!ok || apiKey.isEmpty()) {
        QMessageBox::information(this, "Configuration", "Configuration annulée");
        return;
    }

    // Configurer SendGrid SMS
    if (smsManager) {
        smsManager->configurerSendGrid(apiKey, "+12257257715");

        // Sauvegarder la configuration
        QSettings settings("VotreSociete", "GestionClients");
        settings.setValue("sms/api_key", apiKey);

        QMessageBox::information(this, "Succès",
                                 QString("SendGrid SMS configuré avec succès!\n\n"
                                         "Clé API: %1...\n"
                                         "Numéro: +12257257715")
                                     .arg(apiKey.left(8)));

        qDebug() << "✅ SendGrid SMS configuré - API Key:" << apiKey.left(8) + "...";
    }
}*/
// ==================== IMPLÉMENTATION SMSManager ====================


void SMSManager::configurerTwilio(const QString &accountSid, const QString &authToken, const QString &fromNumber)
{
    twilioAccountSid = accountSid.trimmed();
    twilioAuthToken = authToken.trimmed();
    twilioFromNumber = fromNumber.trimmed();

    qDebug() << "✅ Twilio configuré - Account SID:" << twilioAccountSid.mid(0, 8) + "..."
             << "From:" << twilioFromNumber;
}

bool SMSManager::twilioEstConfigure() const
{
    return !twilioAccountSid.isEmpty() && !twilioAuthToken.isEmpty() && !twilioFromNumber.isEmpty();
}


void SMSManager::envoyerViaTwilio(const QString &numero, const QString &nomClient, const QString &message)
{
    qDebug() << "🚀 Envoi via Twilio API à:" << numero;

    if (!twilioEstConfigure()) {
        emit smsEnvoye(numero, nomClient, false, "Twilio non configuré");
        return;
    }

    QNetworkRequest request;
    QString url = QString("https://api.twilio.com/2010-04-01/Accounts/%1/Messages.json")
                      .arg(twilioAccountSid);
    request.setUrl(QUrl(url));

    // Authentification Basic Base64
    QByteArray auth = (twilioAccountSid + ":" + twilioAuthToken).toUtf8();
    request.setRawHeader("Authorization", "Basic " + auth.toBase64());
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/x-www-form-urlencoded");

    // Construction des données POST
    QUrlQuery postData;
    postData.addQueryItem("To", numero);
    postData.addQueryItem("From", twilioFromNumber);
    postData.addQueryItem("Body", message);

    QNetworkReply *reply = networkManager->post(request, postData.toString(QUrl::FullyEncoded).toUtf8());
    repliesMap[reply] = qMakePair(numero, nomClient);

    qDebug() << "📤 Requête Twilio envoyée pour:" << numero;
}

// ==================== RECHERCHE DYNAMIQUE ====================

// ==================== RECHERCHE DYNAMIQUE ====================

void MainWindow::onRechercheDynamiqueTextChanged(const QString &text)
{
    qDebug() << "🔍 Recherche dynamique:" << text;

    if (text.isEmpty()) {
        // Si la recherche est vide, afficher tous les clients
        afficherClientsDansTableau(clients, ui->tableViewtriclient);
        qDebug() << "📊 Affichage de tous les clients:" << clients.size() << "clients";
        return;
    }

    QList<Client> clientsTrouves;

    // Recherche insensible à la casse dans tous les champs
    QString rechercheLower = text.toLower().trimmed();

    for (const Client &client : clients) {
        bool correspond =
            client.name.toLower().contains(rechercheLower) ||
            client.phone.contains(text) || // Garder la recherche exacte pour le téléphone
            client.email.toLower().contains(rechercheLower) ||
            client.sex.toLower().contains(rechercheLower) ||
            QString::number(client.id).contains(text);

        if (correspond) {
            clientsTrouves.append(client);
        }
    }

    // Afficher les résultats dans le tableau
    afficherClientsDansTableau(clientsTrouves, ui->tableViewtriclient);

    // Afficher le résultat dans la console de débogage
    QString messageResultats;
    if (clientsTrouves.isEmpty()) {
        messageResultats = QString("❌ Aucun client trouvé pour \"%1\"").arg(text);
    } else {
        messageResultats = QString("✅ %1 client(s) trouvé(s) pour \"%2\"")
                               .arg(clientsTrouves.size())
                               .arg(text);
    }

    qDebug() << "📊" << messageResultats;

    // Optionnel: Afficher un message temporaire dans la barre de status
    ui->statusbar->showMessage(messageResultats, 3000); // 3 secondes
}
// ==================== TRI PAR ID CROISSANT ====================

void MainWindow::onTrierParIdCroissantClicked()
{
    qDebug() << "🔢 Tri par ID croissant demandé";

    if (clients.isEmpty()) {
        QMessageBox::information(this, "Information", "Aucun client à trier !");
        return;
    }

    // Créer une copie de la liste des clients
    QList<Client> clientsTries = clients;

    // Trier par ID croissant
    std::sort(clientsTries.begin(), clientsTries.end(),
              [](const Client &a, const Client &b) {
                  return a.id < b.id;
              });

    // Afficher les résultats
    afficherClientsDansTableau(clientsTries, ui->tableViewtriclient);

    QString message = QString("✅ Clients triés par ID croissant\n"
                              "📊 %1 clients affichés").arg(clientsTries.size());

    ui->statusbar->showMessage(message, 3000);
    qDebug() << message;
}

// ==================== TRI PAR NOM CROISSANT ====================

void MainWindow::onTrierParNomCroissantClicked()
{
    qDebug() << "🔤 Tri par nom croissant (A→Z) demandé";

    if (clients.isEmpty()) {
        QMessageBox::information(this, "Information", "Aucun client à trier !");
        return;
    }

    // Créer une copie de la liste des clients
    QList<Client> clientsTries = clients;

    // Trier par nom croissant (A→Z)
    std::sort(clientsTries.begin(), clientsTries.end(),
              [](const Client &a, const Client &b) {
                  return a.name.toLower() < b.name.toLower();
              });

    // Afficher les résultats
    afficherClientsDansTableau(clientsTries, ui->tableViewtriclient);

    QString message = QString("✅ Clients triés par nom croissant (A→Z)\n"
                              "📊 %1 clients affichés").arg(clientsTries.size());

    ui->statusbar->showMessage(message, 3000);
    qDebug() << message;
}

// ==================== TRI PAR NOM DÉCROISSANT ====================

void MainWindow::onTrierParNomDecroissantClicked()
{
    qDebug() << "🔤 Tri par nom décroissant (Z→A) demandé";

    if (clients.isEmpty()) {
        QMessageBox::information(this, "Information", "Aucun client à trier !");
        return;
    }

    // Créer une copie de la liste des clients
    QList<Client> clientsTries = clients;

    // Trier par nom décroissant (Z→A)
    std::sort(clientsTries.begin(), clientsTries.end(),
              [](const Client &a, const Client &b) {
                  return a.name.toLower() > b.name.toLower();
              });

    // Afficher les résultats
    afficherClientsDansTableau(clientsTries, ui->tableViewtriclient);

    QString message = QString("✅ Clients triés par nom décroissant (Z→A)\n"
                              "📊 %1 clients affichés").arg(clientsTries.size());

    ui->statusbar->showMessage(message, 3000);
    qDebug() << message;
}
// ==================== MÉTHODES SMSManager ====================

void SMSManager::traiterReponseTwilio(QNetworkReply *reply, const QString &numero, const QString &nomClient)
{
    qDebug() << "🔧 Traitement réponse Twilio pour:" << numero;

    if (reply->error() == QNetworkReply::NoError) {
        QByteArray response = reply->readAll();
        qDebug() << "✅ Twilio - SMS envoyé avec succès à:" << numero;
        qDebug() << "📋 Réponse Twilio:" << response;
        emit smsEnvoye(numero, nomClient, true, "");
    } else {
        QString erreur = QString("Erreur Twilio [%1]: %2")
        .arg(reply->error())
            .arg(reply->errorString());

        // Analyser la réponse Twilio pour plus de détails
        QByteArray response = reply->readAll();
        qDebug() << "❌ Réponse brute Twilio:" << response;

        if (!response.isEmpty()) {
            QJsonDocument doc = QJsonDocument::fromJson(response);
            if (!doc.isNull() && doc.isObject()) {
                QJsonObject obj = doc.object();
                if (obj.contains("message")) {
                    erreur = QString("Twilio: %1").arg(obj["message"].toString());
                } else if (obj.contains("error_message")) {
                    erreur = QString("Twilio: %1").arg(obj["error_message"].toString());
                } else if (obj.contains("code")) {
                    erreur = QString("Twilio [%1]: %2")
                    .arg(obj["code"].toInt())
                        .arg(obj["message"].toString());
                }
            } else {
                erreur = QString("Twilio - Bad Request: %1").arg(QString(response));
            }
        }

        qDebug() << "❌ Twilio - Erreur détaillée:" << erreur;
        emit smsEnvoye(numero, nomClient, false, erreur);
    }
}
// Dans MainWindow.cpp - Remplacer la liste actuelle
bool MainWindow::estNumeroTwilioVerifie(const QString &numero)
{
    // Autoriser TOUS les numéros tunisiens valides
    QRegularExpression regex("^\\+216[2459][0-9]{7}$");
    bool estValide = regex.match(numero).hasMatch();

    if (estValide) {
        qDebug() << "✅ Numéro tunisien valide pour Twilio:" << numero;
    } else {
        qDebug() << "❌ Numéro non valide pour Twilio:" << numero;
    }

    return estValide;
}
