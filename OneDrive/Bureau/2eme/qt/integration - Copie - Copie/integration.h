#ifndef INTEGRATION_H
#define INTEGRATION_H

#include <QMainWindow>

// Forward declarations pour éviter les inclusions circulaires
namespace Ui {
class client;
}

// Forward declarations de vos classes existantes
class MainWindow;  // Votre classe MainWindow existante

class Integration : public QMainWindow
{
    Q_OBJECT

public:
    Integration(QWidget *parent = nullptr);
    ~Integration();

private:
    Ui::client *ui;
    MainWindow *mainWindowModule;  // Référence à votre classe existante

private slots:
    // Navigation
    void onClientClicked();
    void onEmployeClicked();
    void onObjetClicked();
    void onPieceClicked();
    void onPanneClicked();
    void onFournisseurClicked();

    // Méthodes pour connecter votre code existant
    void connecterSignauxClients();
    void connecterSignauxEmployes();
};

#endif // INTEGRATION_H
