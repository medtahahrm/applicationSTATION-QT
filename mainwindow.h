#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QTimer>

namespace Ui {
class MainWindow;
}

class QTabWidget;
class QComboBox;
class QSpinBox;
class QTextEdit;
class QLabel;
class QPushButton;
class QLineEdit;
class QTableWidget;
class QStackedWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Authentification client
    void on_btnLogin_clicked();
    void on_btnRegister_clicked();
    void on_btnLogout_clicked();

    // Fonctions client
    void on_btnCalculerConsommation_clicked();
    void on_btnVoirHistorique_clicked();
    void on_btnSimulerTrajet_clicked();
    void on_btnAjouterConsommation_clicked();

private:
    Ui::MainWindow *ui;
    QSqlDatabase m_db;

    // Widgets principaux
    QStackedWidget *m_stackedWidget;
    QTabWidget *m_tabWidget;

    // Page Authentification
    QLineEdit *m_loginEmail;
    QLineEdit *m_loginPassword;
    QLineEdit *m_registerNom;
    QLineEdit *m_registerPrenom;
    QLineEdit *m_registerEmail;
    QLineEdit *m_registerPassword;
    QLineEdit *m_registerVoiture;

    // Page Tableau de Bord Client
    QLabel *m_labelDate;
    QLabel *m_labelUserInfo;
    QLabel *m_labelConsommationMoyenne;
    QLabel *m_labelCoutMensuel;
    QLabel *m_labelEconomies;

    // Page Calcul Consommation
    QComboBox *m_cbTypeCarburant;
    QSpinBox *m_spinDistance;
    QSpinBox *m_spinConsommation;
    QTextEdit *m_textResultatCalcul;

    // Page Historique
    QTableWidget *m_tableHistorique;

    // Page Simulation
    QSpinBox *m_spinDistanceTrajet;
    QComboBox *m_cbTypeVoiture;
    QTextEdit *m_textResultatSimulation;

    void initialiserBaseDeDonnees();
    void creerInterface();
    void afficherPageAuthentification();
    void afficherPageAccueilClient();
    void chargerStatistiquesClient(int clientId);
    double getPrixCarburant(const QString& type);
    bool authentifierClient(const QString& email, const QString& password);
    bool creerClient(const QString& nom, const QString& prenom, const QString& email,
                     const QString& password, const QString& voiture);
    int getClientId(const QString& email);
};

#endif // MAINWINDOW_H
