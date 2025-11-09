#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDateTime>
#include <QInputDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QComboBox>
#include <QSpinBox>
#include <QPushButton>
#include <QTextEdit>
#include <QTabWidget>
#include <QGroupBox>
#include <QLineEdit>
#include <QTableWidget>
#include <QHeaderView>
#include <QStackedWidget>
#include <QFormLayout>
#include <QFrame>
#include <QScrollArea>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_stackedWidget(nullptr)
    , m_tabWidget(nullptr)
    , m_loginEmail(nullptr)
    , m_loginPassword(nullptr)
    , m_registerNom(nullptr)
    , m_registerPrenom(nullptr)
    , m_registerEmail(nullptr)
    , m_registerPassword(nullptr)
    , m_registerVoiture(nullptr)
    , m_labelDate(nullptr)
    , m_labelUserInfo(nullptr)
    , m_labelConsommationMoyenne(nullptr)
    , m_labelCoutMensuel(nullptr)
    , m_labelEconomies(nullptr)
    , m_cbTypeCarburant(nullptr)
    , m_spinDistance(nullptr)
    , m_spinConsommation(nullptr)
    , m_textResultatCalcul(nullptr)
    , m_tableHistorique(nullptr)
    , m_spinDistanceTrajet(nullptr)
    , m_cbTypeVoiture(nullptr)
    , m_textResultatSimulation(nullptr)
{
    ui->setupUi(this);

    // Créer l'interface manuellement
    creerInterface();

    // Initialiser la base de données
    initialiserBaseDeDonnees();

    // Afficher la page d'authentification au démarrage
    afficherPageAuthentification();
}

MainWindow::~MainWindow()
{
    if (m_db.isOpen()) {
        m_db.close();
    }
    delete ui;
}

void MainWindow::creerInterface()
{
    setWindowTitle("🚗 Mon Suivi Carburant - Maroc");
    setMinimumSize(400, 300); // Taille minimale réduite
    resize(900, 600); // Taille par défaut

    // Widget central avec layout principal
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // Layout principal
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->setSpacing(10);

    // Stacked Widget pour gérer les pages
    m_stackedWidget = new QStackedWidget();
    m_stackedWidget->setMinimumSize(400, 300);
    mainLayout->addWidget(m_stackedWidget);

    // === PAGE AUTHENTIFICATION ===
    QWidget *authPage = new QWidget();
    QVBoxLayout *authLayout = new QVBoxLayout(authPage);
    authLayout->setContentsMargins(20, 20, 20, 20);
    authLayout->setSpacing(15);

    // Titre
    QLabel *titleAuth = new QLabel("🚗 Mon Suivi Carburant");
    titleAuth->setAlignment(Qt::AlignCenter);
    titleAuth->setStyleSheet("font-size: 24px; font-weight: bold; margin: 10px; color: #2E7D32;");
    titleAuth->setWordWrap(true);
    authLayout->addWidget(titleAuth);

    QLabel *subtitleAuth = new QLabel("Suivez votre consommation et économisez !");
    subtitleAuth->setAlignment(Qt::AlignCenter);
    subtitleAuth->setStyleSheet("font-size: 14px; margin-bottom: 20px; color: #666;");
    subtitleAuth->setWordWrap(true);
    authLayout->addWidget(subtitleAuth);

    // Frame de connexion
    QFrame *loginFrame = new QFrame();
    loginFrame->setFrameStyle(QFrame::Box);
    loginFrame->setStyleSheet("padding: 15px; margin: 10px; border-radius: 8px; background-color: #f8f9fa; border: 1px solid #ddd;");
    QFormLayout *loginLayout = new QFormLayout(loginFrame);
    loginLayout->setContentsMargins(10, 10, 10, 10);
    loginLayout->setSpacing(10);

    m_loginEmail = new QLineEdit();
    m_loginEmail->setPlaceholderText("votre@email.com");
    m_loginEmail->setStyleSheet("padding: 8px; font-size: 14px; min-width: 200px;");
    m_loginPassword = new QLineEdit();
    m_loginPassword->setPlaceholderText("Votre mot de passe");
    m_loginPassword->setEchoMode(QLineEdit::Password);
    m_loginPassword->setStyleSheet("padding: 8px; font-size: 14px; min-width: 200px;");

    loginLayout->addRow("📧 Email:", m_loginEmail);
    loginLayout->addRow("🔒 Mot de passe:", m_loginPassword);

    QPushButton *btnLogin = new QPushButton("Se Connecter");
    btnLogin->setStyleSheet("QPushButton {"
                            "background-color: #4CAF50;"
                            "color: white;"
                            "padding: 10px;"
                            "font-size: 14px;"
                            "border-radius: 5px;"
                            "min-width: 120px;"
                            "}"
                            "QPushButton:hover {"
                            "background-color: #45a049;"
                            "}");
    loginLayout->addRow(btnLogin);
    connect(btnLogin, &QPushButton::clicked, this, &MainWindow::on_btnLogin_clicked);

    authLayout->addWidget(loginFrame);

    // Séparateur
    QLabel *separator = new QLabel("── ou ──");
    separator->setAlignment(Qt::AlignCenter);
    separator->setStyleSheet("margin: 15px; color: #999; font-size: 12px;");
    authLayout->addWidget(separator);

    // Frame d'inscription
    QFrame *registerFrame = new QFrame();
    registerFrame->setFrameStyle(QFrame::Box);
    registerFrame->setStyleSheet("padding: 15px; margin: 10px; border-radius: 8px; background-color: #f8f9fa; border: 1px solid #ddd;");
    QFormLayout *registerLayout = new QFormLayout(registerFrame);
    registerLayout->setContentsMargins(10, 10, 10, 10);
    registerLayout->setSpacing(8);

    m_registerNom = new QLineEdit();
    m_registerNom->setPlaceholderText("Votre nom");
    m_registerNom->setStyleSheet("padding: 6px; font-size: 13px; min-width: 180px;");
    m_registerPrenom = new QLineEdit();
    m_registerPrenom->setPlaceholderText("Votre prénom");
    m_registerPrenom->setStyleSheet("padding: 6px; font-size: 13px; min-width: 180px;");
    m_registerEmail = new QLineEdit();
    m_registerEmail->setPlaceholderText("votre@email.com");
    m_registerEmail->setStyleSheet("padding: 6px; font-size: 13px; min-width: 180px;");
    m_registerPassword = new QLineEdit();
    m_registerPassword->setPlaceholderText("Choisir un mot de passe");
    m_registerPassword->setEchoMode(QLineEdit::Password);
    m_registerPassword->setStyleSheet("padding: 6px; font-size: 13px; min-width: 180px;");
    m_registerVoiture = new QLineEdit();
    m_registerVoiture->setPlaceholderText("Ex: Renault Clio, Peugeot 208...");
    m_registerVoiture->setStyleSheet("padding: 6px; font-size: 13px; min-width: 180px;");

    registerLayout->addRow("👤 Nom:", m_registerNom);
    registerLayout->addRow("👤 Prénom:", m_registerPrenom);
    registerLayout->addRow("📧 Email:", m_registerEmail);
    registerLayout->addRow("🔒 Mot de passe:", m_registerPassword);
    registerLayout->addRow("🚗 Modèle voiture:", m_registerVoiture);

    QPushButton *btnRegister = new QPushButton("Créer mon compte");
    btnRegister->setStyleSheet("QPushButton {"
                               "background-color: #2196F3;"
                               "color: white;"
                               "padding: 10px;"
                               "font-size: 14px;"
                               "border-radius: 5px;"
                               "min-width: 120px;"
                               "}"
                               "QPushButton:hover {"
                               "background-color: #1976D2;"
                               "}");
    registerLayout->addRow(btnRegister);
    connect(btnRegister, &QPushButton::clicked, this, &MainWindow::on_btnRegister_clicked);

    authLayout->addWidget(registerFrame);
    authLayout->addStretch();

    m_stackedWidget->addWidget(authPage);

    // === PAGE ACCUEIL CLIENT ===
    QWidget *accueilPage = new QWidget();
    QVBoxLayout *accueilLayout = new QVBoxLayout(accueilPage);
    accueilLayout->setContentsMargins(5, 5, 5, 5);
    accueilLayout->setSpacing(5);

    // En-tête
    QFrame *headerFrame = new QFrame();
    headerFrame->setStyleSheet("background-color: #2E7D32; padding: 8px; color: white;");
    QHBoxLayout *headerLayout = new QHBoxLayout(headerFrame);
    headerLayout->setContentsMargins(10, 5, 10, 5);

    m_labelDate = new QLabel();
    m_labelDate->setStyleSheet("color: white; font-size: 12px;");
    m_labelUserInfo = new QLabel();
    m_labelUserInfo->setStyleSheet("color: white; font-weight: bold; font-size: 14px;");
    m_labelUserInfo->setWordWrap(true);

    QPushButton *btnLogout = new QPushButton("Déconnexion");
    btnLogout->setStyleSheet("QPushButton {"
                             "background-color: #f44336;"
                             "color: white;"
                             "padding: 6px 12px;"
                             "border-radius: 4px;"
                             "font-size: 12px;"
                             "min-width: 80px;"
                             "}"
                             "QPushButton:hover {"
                             "background-color: #d32f2f;"
                             "}");
    connect(btnLogout, &QPushButton::clicked, this, &MainWindow::on_btnLogout_clicked);

    headerLayout->addWidget(m_labelDate);
    headerLayout->addStretch();
    headerLayout->addWidget(m_labelUserInfo);
    headerLayout->addWidget(btnLogout);

    accueilLayout->addWidget(headerFrame);

    // Onglets principaux
    m_tabWidget = new QTabWidget();
    m_tabWidget->setStyleSheet("QTabWidget::pane { border: 1px solid #C2C7CB; }");
    accueilLayout->addWidget(m_tabWidget);

    // === ONGLET TABLEAU DE BORD ===
    QWidget *dashboardTab = new QWidget();
    QVBoxLayout *dashboardLayout = new QVBoxLayout(dashboardTab);
    dashboardLayout->setContentsMargins(10, 10, 10, 10);
    dashboardLayout->setSpacing(10);

    // Cartes de statistiques - Layout responsive
    QHBoxLayout *statsCardsLayout = new QHBoxLayout();
    statsCardsLayout->setSpacing(8);

    // Carte Consommation
    QFrame *consommationCard = new QFrame();
    consommationCard->setFrameStyle(QFrame::Box);
    consommationCard->setStyleSheet("background-color: #E3F2FD; padding: 12px; border-radius: 8px; border: 1px solid #BBDEFB;");
    consommationCard->setMinimumWidth(150);
    QVBoxLayout *consommationLayout = new QVBoxLayout(consommationCard);
    QLabel *labelConsoTitle = new QLabel("⛽ Consommation");
    labelConsoTitle->setStyleSheet("font-weight: bold; font-size: 12px;");
    labelConsoTitle->setWordWrap(true);
    consommationLayout->addWidget(labelConsoTitle);
    m_labelConsommationMoyenne = new QLabel("-- L/100km");
    m_labelConsommationMoyenne->setStyleSheet("font-size: 14px; font-weight: bold; color: #1976D2;");
    m_labelConsommationMoyenne->setWordWrap(true);
    consommationLayout->addWidget(m_labelConsommationMoyenne);
    statsCardsLayout->addWidget(consommationCard);

    // Carte Coût
    QFrame *coutCard = new QFrame();
    coutCard->setFrameStyle(QFrame::Box);
    coutCard->setStyleSheet("background-color: #E8F5E8; padding: 12px; border-radius: 8px; border: 1px solid #C8E6C9;");
    coutCard->setMinimumWidth(150);
    QVBoxLayout *coutLayout = new QVBoxLayout(coutCard);
    QLabel *labelCoutTitle = new QLabel("💰 Coût Mensuel");
    labelCoutTitle->setStyleSheet("font-weight: bold; font-size: 12px;");
    labelCoutTitle->setWordWrap(true);
    coutLayout->addWidget(labelCoutTitle);
    m_labelCoutMensuel = new QLabel("-- MAD");
    m_labelCoutMensuel->setStyleSheet("font-size: 14px; font-weight: bold; color: #2E7D32;");
    m_labelCoutMensuel->setWordWrap(true);
    coutLayout->addWidget(m_labelCoutMensuel);
    statsCardsLayout->addWidget(coutCard);

    // Carte Économies
    QFrame *economiesCard = new QFrame();
    economiesCard->setFrameStyle(QFrame::Box);
    economiesCard->setStyleSheet("background-color: #FFF3E0; padding: 12px; border-radius: 8px; border: 1px solid #FFE0B2;");
    economiesCard->setMinimumWidth(150);
    QVBoxLayout *economiesLayout = new QVBoxLayout(economiesCard);
    QLabel *labelEcoTitle = new QLabel("💸 Économies");
    labelEcoTitle->setStyleSheet("font-weight: bold; font-size: 12px;");
    labelEcoTitle->setWordWrap(true);
    economiesLayout->addWidget(labelEcoTitle);
    m_labelEconomies = new QLabel("-- MAD/mois");
    m_labelEconomies->setStyleSheet("font-size: 14px; font-weight: bold; color: #EF6C00;");
    m_labelEconomies->setWordWrap(true);
    economiesLayout->addWidget(m_labelEconomies);
    statsCardsLayout->addWidget(economiesCard);

    dashboardLayout->addLayout(statsCardsLayout);

    // Actions rapides
    QHBoxLayout *actionsLayout = new QHBoxLayout();
    actionsLayout->setSpacing(10);

    QPushButton *btnAjouterConsommation = new QPushButton("➕ Ajouter Consommation");
    btnAjouterConsommation->setStyleSheet("QPushButton {"
                                          "padding: 8px 12px;"
                                          "background-color: #4CAF50;"
                                          "color: white;"
                                          "border-radius: 5px;"
                                          "font-size: 12px;"
                                          "min-width: 140px;"
                                          "}"
                                          "QPushButton:hover {"
                                          "background-color: #45a049;"
                                          "}");
    connect(btnAjouterConsommation, &QPushButton::clicked, this, &MainWindow::on_btnAjouterConsommation_clicked);

    QPushButton *btnVoirHistorique = new QPushButton("📋 Voir Historique");
    btnVoirHistorique->setStyleSheet("QPushButton {"
                                     "padding: 8px 12px;"
                                     "background-color: #2196F3;"
                                     "color: white;"
                                     "border-radius: 5px;"
                                     "font-size: 12px;"
                                     "min-width: 120px;"
                                     "}"
                                     "QPushButton:hover {"
                                     "background-color: #1976D2;"
                                     "}");
    connect(btnVoirHistorique, &QPushButton::clicked, this, &MainWindow::on_btnVoirHistorique_clicked);

    actionsLayout->addWidget(btnAjouterConsommation);
    actionsLayout->addWidget(btnVoirHistorique);
    actionsLayout->addStretch();

    dashboardLayout->addLayout(actionsLayout);
    dashboardLayout->addStretch();

    m_tabWidget->addTab(dashboardTab, "🏠 Tableau de Bord");

    // === ONGLET CALCUL CONSOMMATION ===
    QWidget *calculTab = new QWidget();
    QVBoxLayout *calculLayout = new QVBoxLayout(calculTab);
    calculLayout->setContentsMargins(10, 10, 10, 10);
    calculLayout->setSpacing(10);

    // Formulaire de calcul
    QGroupBox *calculGroup = new QGroupBox("🧮 Calculer ma Consommation");
    calculGroup->setStyleSheet("QGroupBox { font-weight: bold; }");
    QGridLayout *calculFormLayout = new QGridLayout(calculGroup);
    calculFormLayout->setVerticalSpacing(8);

    // Type carburant
    calculFormLayout->addWidget(new QLabel("Type de carburant:"), 0, 0);
    m_cbTypeCarburant = new QComboBox();
    m_cbTypeCarburant->addItems(QStringList() << "Essence" << "Diesel");
    m_cbTypeCarburant->setStyleSheet("padding: 5px;");
    calculFormLayout->addWidget(m_cbTypeCarburant, 0, 1);

    // Distance
    calculFormLayout->addWidget(new QLabel("Distance (km):"), 1, 0);
    m_spinDistance = new QSpinBox();
    m_spinDistance->setRange(1, 5000);
    m_spinDistance->setValue(100);
    m_spinDistance->setStyleSheet("padding: 5px;");
    calculFormLayout->addWidget(m_spinDistance, 1, 1);

    // Consommation
    calculFormLayout->addWidget(new QLabel("Consommation (L/100km):"), 2, 0);
    m_spinConsommation = new QSpinBox();
    m_spinConsommation->setRange(3, 20);
    m_spinConsommation->setValue(7);
    m_spinConsommation->setStyleSheet("padding: 5px;");
    calculFormLayout->addWidget(m_spinConsommation, 2, 1);

    calculLayout->addWidget(calculGroup);

    // Bouton calcul
    QPushButton *btnCalculer = new QPushButton("🧮 Calculer le Coût");
    btnCalculer->setStyleSheet("QPushButton {"
                               "background-color: #9C27B0;"
                               "color: white;"
                               "padding: 10px;"
                               "font-size: 14px;"
                               "border-radius: 5px;"
                               "min-width: 140px;"
                               "}"
                               "QPushButton:hover {"
                               "background-color: #7B1FA2;"
                               "}");
    calculLayout->addWidget(btnCalculer);
    connect(btnCalculer, &QPushButton::clicked, this, &MainWindow::on_btnCalculerConsommation_clicked);

    // Résultat
    calculLayout->addWidget(new QLabel("📊 Résultat:"));
    m_textResultatCalcul = new QTextEdit();
    m_textResultatCalcul->setReadOnly(true);
    m_textResultatCalcul->setMaximumHeight(120);
    m_textResultatCalcul->setStyleSheet("font-size: 12px; padding: 8px;");
    calculLayout->addWidget(m_textResultatCalcul);

    m_tabWidget->addTab(calculTab, "🧮 Calcul");

    // === ONGLET SIMULATION TRAJET ===
    QWidget *simulationTab = new QWidget();
    QVBoxLayout *simulationLayout = new QVBoxLayout(simulationTab);
    simulationLayout->setContentsMargins(10, 10, 10, 10);
    simulationLayout->setSpacing(10);

    // Formulaire simulation
    QGroupBox *simulationGroup = new QGroupBox("🗺️ Simuler un Trajet");
    simulationGroup->setStyleSheet("QGroupBox { font-weight: bold; }");
    QGridLayout *simulationFormLayout = new QGridLayout(simulationGroup);
    simulationFormLayout->setVerticalSpacing(8);

    // Distance trajet
    simulationFormLayout->addWidget(new QLabel("Distance (km):"), 0, 0);
    m_spinDistanceTrajet = new QSpinBox();
    m_spinDistanceTrajet->setRange(1, 2000);
    m_spinDistanceTrajet->setValue(50);
    m_spinDistanceTrajet->setStyleSheet("padding: 5px;");
    simulationFormLayout->addWidget(m_spinDistanceTrajet, 0, 1);

    // Type voiture
    simulationFormLayout->addWidget(new QLabel("Type de voiture:"), 1, 0);
    m_cbTypeVoiture = new QComboBox();
    m_cbTypeVoiture->addItems(QStringList() << "Citadine (5-6L/100km)" << "Compacte (6-7L/100km)" << "Berline (7-9L/100km)" << "SUV (8-12L/100km)" << "Sportive (10-15L/100km)");
    m_cbTypeVoiture->setStyleSheet("padding: 5px;");
    simulationFormLayout->addWidget(m_cbTypeVoiture, 1, 1);

    simulationLayout->addWidget(simulationGroup);

    // Bouton simulation
    QPushButton *btnSimuler = new QPushButton("🚀 Simuler le Trajet");
    btnSimuler->setStyleSheet("QPushButton {"
                              "background-color: #FF9800;"
                              "color: white;"
                              "padding: 10px;"
                              "font-size: 14px;"
                              "border-radius: 5px;"
                              "min-width: 140px;"
                              "}"
                              "QPushButton:hover {"
                              "background-color: #F57C00;"
                              "}");
    simulationLayout->addWidget(btnSimuler);
    connect(btnSimuler, &QPushButton::clicked, this, &MainWindow::on_btnSimulerTrajet_clicked);

    // Résultat simulation
    simulationLayout->addWidget(new QLabel("📈 Résultat:"));
    m_textResultatSimulation = new QTextEdit();
    m_textResultatSimulation->setReadOnly(true);
    m_textResultatSimulation->setMaximumHeight(120);
    m_textResultatSimulation->setStyleSheet("font-size: 12px; padding: 8px;");
    simulationLayout->addWidget(m_textResultatSimulation);

    m_tabWidget->addTab(simulationTab, "🗺️ Simulation");

    // === ONGLET HISTORIQUE ===
    QWidget *historiqueTab = new QWidget();
    QVBoxLayout *historiqueLayout = new QVBoxLayout(historiqueTab);
    historiqueLayout->setContentsMargins(10, 10, 10, 10);
    historiqueLayout->setSpacing(10);

    QPushButton *btnVoirHistorique2 = new QPushButton("🔄 Actualiser l'Historique");
    btnVoirHistorique2->setStyleSheet("QPushButton {"
                                      "padding: 8px 12px;"
                                      "background-color: #607D8B;"
                                      "color: white;"
                                      "border-radius: 5px;"
                                      "font-size: 12px;"
                                      "min-width: 140px;"
                                      "}"
                                      "QPushButton:hover {"
                                      "background-color: #546E7A;"
                                      "}");
    historiqueLayout->addWidget(btnVoirHistorique2);
    connect(btnVoirHistorique2, &QPushButton::clicked, this, &MainWindow::on_btnVoirHistorique_clicked);

    m_tableHistorique = new QTableWidget();
    m_tableHistorique->setColumnCount(5);
    m_tableHistorique->setHorizontalHeaderLabels(QStringList() << "Date" << "Distance" << "Consommation" << "Coût" << "Type");
    m_tableHistorique->setStyleSheet("font-size: 11px;");
    historiqueLayout->addWidget(m_tableHistorique);

    m_tabWidget->addTab(historiqueTab, "📋 Historique");

    m_stackedWidget->addWidget(accueilPage);
}

void MainWindow::initialiserBaseDeDonnees()
{
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName("suivi_carburant.db");

    if (!m_db.open()) {
        QMessageBox::critical(this, "Erreur", "Impossible d'ouvrir la base de données");
        return;
    }

    QSqlQuery query;

    // Table des clients
    query.exec("CREATE TABLE IF NOT EXISTS clients ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT,"
               "nom TEXT,"
               "prenom TEXT,"
               "email TEXT UNIQUE,"
               "password TEXT,"
               "voiture TEXT,"
               "date_inscription TEXT)");

    // Table des consommations
    query.exec("CREATE TABLE IF NOT EXISTS consommations ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT,"
               "client_id INTEGER,"
               "date TEXT,"
               "distance REAL,"
               "consommation REAL,"
               "cout REAL,"
               "type_carburant TEXT)");

    // Table des prix des carburants
    query.exec("CREATE TABLE IF NOT EXISTS carburants ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT,"
               "type TEXT UNIQUE,"
               "prix_litre REAL)");

    // Insertion des prix par défaut
    query.exec("INSERT OR IGNORE INTO carburants (type, prix_litre) VALUES "
               "('Essence', 14.50),"
               "('Diesel', 12.30)");
}

// ... (les autres méthodes à implémenter)

void MainWindow::afficherPageAuthentification()
{
    m_stackedWidget->setCurrentIndex(0);
}

void MainWindow::afficherPageAccueilClient()
{
    m_stackedWidget->setCurrentIndex(1);
    m_labelDate->setText(QDateTime::currentDateTime().toString("dd/MM/yyyy hh:mm"));
}

// === SLOTS IMPLEMENTATION ===

void MainWindow::on_btnLogin_clicked()
{
    QString email = m_loginEmail->text();
    QString password = m_loginPassword->text();

    if (email.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez remplir tous les champs");
        return;
    }

    if (authentifierClient(email, password)) {
        afficherPageAccueilClient();
        m_labelUserInfo->setText(QString("Bienvenue, %1").arg(email));
        chargerStatistiquesClient(getClientId(email));
    } else {
        QMessageBox::warning(this, "Erreur", "Email ou mot de passe incorrect");
    }
}

void MainWindow::on_btnRegister_clicked()
{
    QString nom = m_registerNom->text();
    QString prenom = m_registerPrenom->text();
    QString email = m_registerEmail->text();
    QString password = m_registerPassword->text();
    QString voiture = m_registerVoiture->text();

    if (nom.isEmpty() || prenom.isEmpty() || email.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez remplir tous les champs obligatoires");
        return;
    }

    if (creerClient(nom, prenom, email, password, voiture)) {
        QMessageBox::information(this, "Succès", "Compte créé avec succès!");
        // Vider les champs
        m_registerNom->clear();
        m_registerPrenom->clear();
        m_registerEmail->clear();
        m_registerPassword->clear();
        m_registerVoiture->clear();
    } else {
        QMessageBox::warning(this, "Erreur", "Erreur lors de la création du compte (email peut-être déjà utilisé)");
    }
}

void MainWindow::on_btnLogout_clicked()
{
    afficherPageAuthentification();
    m_loginEmail->clear();
    m_loginPassword->clear();
}

void MainWindow::on_btnCalculerConsommation_clicked()
{
    QString typeCarburant = m_cbTypeCarburant->currentText();
    double distance = m_spinDistance->value();
    double consommation = m_spinConsommation->value();

    double prixLitre = getPrixCarburant(typeCarburant);
    double litresConsommes = (distance * consommation) / 100.0;
    double coutTotal = litresConsommes * prixLitre;

    QString resultat = QString("=== RÉSULTAT DU CALCUL ===\n\n"
                               "📏 Distance parcourue: %1 km\n"
                               "⛽ Consommation: %2 L/100km\n"
                               "💰 Prix du %3: %4 MAD/L\n"
                               "🧪 Litres consommés: %5 L\n"
                               "💵 COÛT TOTAL: %6 MAD\n\n"
                               "💡 Conseil: Une conduite soupe peut réduire votre consommation de 10-15%!")
                           .arg(distance)
                           .arg(consommation)
                           .arg(typeCarburant)
                           .arg(prixLitre, 0, 'f', 2)
                           .arg(litresConsommes, 0, 'f', 1)
                           .arg(coutTotal, 0, 'f', 2);

    m_textResultatCalcul->setPlainText(resultat);
}

void MainWindow::on_btnSimulerTrajet_clicked()
{
    double distance = m_spinDistanceTrajet->value();
    int indexTypeVoiture = m_cbTypeVoiture->currentIndex();

    // Consommations moyennes par type de voiture
    QVector<double> consommations = {5.5, 6.5, 8.0, 10.0, 12.5};
    double consommation = consommations[indexTypeVoiture];

    double prixEssence = getPrixCarburant("Essence");
    double prixDiesel = getPrixCarburant("Diesel");

    double coutEssence = (distance * consommation * prixEssence) / 100.0;
    double coutDiesel = (distance * consommation * prixDiesel) / 100.0;

    QString resultat = QString("=== SIMULATION DE TRAJET ===\n\n"
                               "🗺️ Distance: %1 km\n"
                               "🚗 Type de voiture: %2\n"
                               "⛽ Consommation estimée: %3 L/100km\n\n"
                               "💵 COÛT ESTIMÉ:\n"
                               "• Essence: %4 MAD\n"
                               "• Diesel: %5 MAD\n\n"
                               "💰 Économie avec Diesel: %6 MAD")
                           .arg(distance)
                           .arg(m_cbTypeVoiture->currentText())
                           .arg(consommation, 0, 'f', 1)
                           .arg(coutEssence, 0, 'f', 2)
                           .arg(coutDiesel, 0, 'f', 2)
                           .arg(coutEssence - coutDiesel, 0, 'f', 2);

    m_textResultatSimulation->setPlainText(resultat);
}

void MainWindow::on_btnAjouterConsommation_clicked()
{
    bool ok;
    double distance = QInputDialog::getDouble(this, "Ajouter Consommation",
                                              "Distance parcourue (km):", 100, 1, 5000, 1, &ok);
    if (!ok) return;

    double consommation = QInputDialog::getDouble(this, "Ajouter Consommation",
                                                  "Consommation (L/100km):", 7, 3, 20, 1, &ok);
    if (!ok) return;

    QString typeCarburant = QInputDialog::getItem(this, "Ajouter Consommation",
                                                  "Type de carburant:",
                                                  QStringList() << "Essence" << "Diesel", 0, false, &ok);
    if (!ok) return;

    double prixLitre = getPrixCarburant(typeCarburant);
    double cout = (distance * consommation * prixLitre) / 100.0;

    // Ici vous devriez obtenir l'ID du client connecté
    int clientId = 1; // Temporaire

    QSqlQuery query;
    query.prepare("INSERT INTO consommations (client_id, date, distance, consommation, cout, type_carburant) "
                  "VALUES (?, ?, ?, ?, ?, ?)");
    query.addBindValue(clientId);
    query.addBindValue(QDateTime::currentDateTime().toString("yyyy-MM-dd"));
    query.addBindValue(distance);
    query.addBindValue(consommation);
    query.addBindValue(cout);
    query.addBindValue(typeCarburant);

    if (query.exec()) {
        QMessageBox::information(this, "Succès", "Consommation ajoutée avec succès!");
        chargerStatistiquesClient(clientId);
    } else {
        QMessageBox::warning(this, "Erreur", "Erreur lors de l'ajout de la consommation");
    }
}

void MainWindow::on_btnVoirHistorique_clicked()
{
    // Ici vous devriez obtenir l'ID du client connecté
    int clientId = 1; // Temporaire

    QSqlQuery query;
    query.prepare("SELECT date, distance, consommation, cout, type_carburant "
                  "FROM consommations WHERE client_id = ? ORDER BY date DESC");
    query.addBindValue(clientId);
    query.exec();

    m_tableHistorique->setRowCount(0);

    int row = 0;
    while (query.next()) {
        m_tableHistorique->insertRow(row);

        m_tableHistorique->setItem(row, 0, new QTableWidgetItem(query.value(0).toString()));
        m_tableHistorique->setItem(row, 1, new QTableWidgetItem(QString::number(query.value(1).toDouble()) + " km"));
        m_tableHistorique->setItem(row, 2, new QTableWidgetItem(QString::number(query.value(2).toDouble(), 'f', 1) + " L/100km"));
        m_tableHistorique->setItem(row, 3, new QTableWidgetItem(QString::number(query.value(3).toDouble(), 'f', 2) + " MAD"));
        m_tableHistorique->setItem(row, 4, new QTableWidgetItem(query.value(4).toString()));

        row++;
    }

    m_tableHistorique->resizeColumnsToContents();
}

// === METHODES PRIVEES ===

double MainWindow::getPrixCarburant(const QString& type)
{
    QSqlQuery query;
    query.prepare("SELECT prix_litre FROM carburants WHERE type = ?");
    query.addBindValue(type);
    query.exec();

    if (query.next()) {
        return query.value(0).toDouble();
    }
    return 0.0;
}

bool MainWindow::authentifierClient(const QString& email, const QString& password)
{
    QSqlQuery query;
    query.prepare("SELECT id FROM clients WHERE email = ? AND password = ?");
    query.addBindValue(email);
    query.addBindValue(password);
    query.exec();

    return query.next();
}

bool MainWindow::creerClient(const QString& nom, const QString& prenom, const QString& email,
                             const QString& password, const QString& voiture)
{
    QSqlQuery query;
    query.prepare("INSERT INTO clients (nom, prenom, email, password, voiture, date_inscription) VALUES (?, ?, ?, ?, ?, ?)");
    query.addBindValue(nom);
    query.addBindValue(prenom);
    query.addBindValue(email);
    query.addBindValue(password);
    query.addBindValue(voiture);
    query.addBindValue(QDateTime::currentDateTime().toString("yyyy-MM-dd"));

    return query.exec();
}

int MainWindow::getClientId(const QString& email)
{
    QSqlQuery query;
    query.prepare("SELECT id FROM clients WHERE email = ?");
    query.addBindValue(email);
    query.exec();

    if (query.next()) {
        return query.value(0).toInt();
    }
    return -1;
}

void MainWindow::chargerStatistiquesClient(int clientId)
{
    if (clientId == -1) return;

    QSqlQuery query;
    query.prepare("SELECT AVG(consommation), SUM(cout) FROM consommations WHERE client_id = ? AND date >= date('now', '-30 days')");
    query.addBindValue(clientId);
    query.exec();

    if (query.next()) {
        double consoMoyenne = query.value(0).toDouble();
        double coutMensuel = query.value(1).toDouble();

        if (consoMoyenne > 0) {
            m_labelConsommationMoyenne->setText(QString::number(consoMoyenne, 'f', 1) + " L/100km");
        } else {
            m_labelConsommationMoyenne->setText("-- L/100km");
        }

        if (coutMensuel > 0) {
            m_labelCoutMensuel->setText(QString::number(coutMensuel, 'f', 0) + " MAD");
        } else {
            m_labelCoutMensuel->setText("-- MAD");
        }

        // Calcul des économies potentielles
        double economie = coutMensuel * 0.15; // 15% d'économie possible
        m_labelEconomies->setText(QString::number(economie, 'f', 0) + " MAD/mois");
    }
}
