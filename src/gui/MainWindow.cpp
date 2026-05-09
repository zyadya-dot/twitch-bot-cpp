#include "gui/MainWindow.h"
#include "gui/tabs/MusicTab.h"
#include "gui/tabs/ChatTab.h"
#include "gui/tabs/TTSTab.h"
#include "gui/tabs/QuizTab.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QStatusBar>
#include <QSettings>
#include <QApplication>
#include <QScreen>
#include <QStyleFactory>
#include <QFont>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , tabWidget(nullptr)
    , statusLabel(nullptr)
    , connectionStatusLabel(nullptr)
    , settingsButton(nullptr) {
    
    setWindowTitle("Twitch Bot Control Center");
    setWindowIcon(QIcon(":/icons/app.png"));
    
    setupUI();
    setupStyle();
    setupConnections();
    createMenuBar();
    createStatusBar();
    loadSettings();
    
    // Center window on screen
    QScreen* screen = QApplication::primaryScreen();
    QRect screenGeometry = screen->geometry();
    int x = (screenGeometry.width() - WINDOW_WIDTH) / 2;
    int y = (screenGeometry.height() - WINDOW_HEIGHT) / 2;
    setGeometry(x, y, WINDOW_WIDTH, WINDOW_HEIGHT);
}

MainWindow::~MainWindow() {
}

void MainWindow::setupUI() {
    // Create central widget
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    // Create main layout
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    
    // Create tab widget
    tabWidget = new QTabWidget(this);
    tabWidget->setDocumentMode(false);
    tabWidget->setTabPosition(QTabWidget::North);
    
    // Create tabs
    musicTab = std::make_unique<MusicTab>();
    chatTab = std::make_unique<ChatTab>();
    ttsTab = std::make_unique<TTSTab>();
    quizTab = std::make_unique<QuizTab>();
    
    // Add tabs to widget
    tabWidget->addTab(musicTab.get(), "Music");
    tabWidget->addTab(chatTab.get(), "Chat");
    tabWidget->addTab(ttsTab.get(), "TTS");
    tabWidget->addTab(quizTab.get(), "Quiz");
    
    mainLayout->addWidget(tabWidget);
    centralWidget->setLayout(mainLayout);
}

void MainWindow::setupStyle() {
    // Apple-style color palette
    QString styleSheet = R"(
        QMainWindow {
            background-color: #f5f5f7;
        }
        
        QTabWidget::pane {
            border: none;
            background-color: #ffffff;
        }
        
        QTabBar::tab {
            background-color: #f5f5f7;
            color: #333333;
            padding: 8px 16px;
            margin-right: 2px;
            border: none;
            font-size: 13px;
            font-weight: 500;
        }
        
        QTabBar::tab:selected {
            background-color: #ffffff;
            color: #0071e3;
            border-bottom: 2px solid #0071e3;
        }
        
        QTabBar::tab:hover:!selected {
            background-color: #efefef;
        }
        
        QLabel {
            color: #333333;
            font-size: 13px;
        }
        
        QPushButton {
            background-color: #0071e3;
            color: #ffffff;
            border: none;
            border-radius: 6px;
            padding: 8px 16px;
            font-size: 13px;
            font-weight: 500;
        }
        
        QPushButton:hover {
            background-color: #0077ed;
        }
        
        QPushButton:pressed {
            background-color: #0066d6;
        }
        
        QPushButton:disabled {
            background-color: #d5d5d7;
            color: #a1a1a3;
        }
        
        QLineEdit {
            background-color: #ffffff;
            color: #333333;
            border: 1px solid #d5d5d7;
            border-radius: 6px;
            padding: 8px 12px;
            font-size: 13px;
        }
        
        QLineEdit:focus {
            border: 1px solid #0071e3;
            outline: none;
        }
        
        QTextEdit {
            background-color: #ffffff;
            color: #333333;
            border: 1px solid #d5d5d7;
            border-radius: 6px;
            padding: 8px 12px;
            font-size: 13px;
        }
        
        QTextEdit:focus {
            border: 1px solid #0071e3;
        }
        
        QComboBox {
            background-color: #ffffff;
            color: #333333;
            border: 1px solid #d5d5d7;
            border-radius: 6px;
            padding: 6px 10px;
            font-size: 13px;
        }
        
        QComboBox:hover {
            border: 1px solid #0071e3;
        }
        
        QScrollBar:vertical {
            background-color: #f5f5f7;
            width: 12px;
            border: none;
        }
        
        QScrollBar::handle:vertical {
            background-color: #d5d5d7;
            border-radius: 6px;
            min-height: 20px;
        }
        
        QScrollBar::handle:vertical:hover {
            background-color: #a1a1a3;
        }
        
        QStatusBar {
            background-color: #f5f5f7;
            color: #666666;
            border-top: 1px solid #d5d5d7;
        }
    )";
    
    qApp->setStyle(QStyleFactory::create("Fusion"));
    qApp->setStyleSheet(styleSheet);
    
    // Set font
    QFont font("SF Pro Display", 13);
    qApp->setFont(font);
}

void MainWindow::setupConnections() {
    // Connect tab signals if needed
    // This will be expanded as tabs are implemented
}

void MainWindow::createMenuBar() {
    QMenuBar* menuBar = new QMenuBar(this);
    setMenuBar(menuBar);
    
    // File menu
    QMenu* fileMenu = menuBar->addMenu("File");
    QAction* exitAction = fileMenu->addAction("Exit");
    connect(exitAction, &QAction::triggered, this, &QWidget::close);
    
    // Edit menu
    QMenu* editMenu = menuBar->addMenu("Edit");
    QAction* preferencesAction = editMenu->addAction("Preferences");
    connect(preferencesAction, &QAction::triggered, this, [this]() {
        // Open preferences dialog
    });
    
    // Help menu
    QMenu* helpMenu = menuBar->addMenu("Help");
    QAction* aboutAction = helpMenu->addAction("About");
    connect(aboutAction, &QAction::triggered, this, [this]() {
        // Show about dialog
    });
}

void MainWindow::createStatusBar() {
    statusLabel = new QLabel("Ready", this);
    connectionStatusLabel = new QLabel("● Connected", this);
    connectionStatusLabel->setStyleSheet("color: #34c759;");
    
    statusBar()->addWidget(statusLabel, 1);
    statusBar()->addPermanentWidget(connectionStatusLabel);
}

void MainWindow::loadSettings() {
    QSettings settings("Twitch Bot", "Control Center");
    
    // Restore window geometry
    restoreGeometry(settings.value("geometry", saveGeometry()).toByteArray());
    restoreState(settings.value("windowState", saveState()).toByteArray());
    
    // Restore tab index
    int tabIndex = settings.value("currentTab", 0).toInt();
    if (tabIndex >= 0 && tabIndex < tabWidget->count()) {
        tabWidget->setCurrentIndex(tabIndex);
    }
}

void MainWindow::saveSettings() {
    QSettings settings("Twitch Bot", "Control Center");
    
    // Save window geometry
    settings.setValue("geometry", saveGeometry());
    settings.setValue("windowState", saveState());
    
    // Save current tab
    settings.setValue("currentTab", tabWidget->currentIndex());
}

void MainWindow::closeEvent(QCloseEvent* event) {
    saveSettings();
    QMainWindow::closeEvent(event);
}
