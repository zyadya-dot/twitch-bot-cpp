#pragma once

#include <QMainWindow>
#include <QTabWidget>
#include <memory>
#include "data/Database.h"
#include "modules/music/MusicManager.h"
#include "modules/chat/ChatManager.h"
#include "modules/tts/TTSManager.h"
#include "modules/quiz/QuizManager.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
    
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    
protected:
    void closeEvent(QCloseEvent *event) override;
    
private slots:
    void onTabChanged(int index);
    void onSettingsClicked();
    void onLogout();
    void onThemeToggled();
    
private:
    void setupUI();
    void createMenuBar();
    void createStatusBar();
    void createTabs();
    void connectSignals();
    void loadSettings();
    void saveSettings();
    
    // Core components
    std::unique_ptr<Database> database;
    std::unique_ptr<MusicManager> musicManager;
    std::unique_ptr<ChatManager> chatManager;
    std::unique_ptr<TTSManager> ttsManager;
    std::unique_ptr<QuizManager> quizManager;
    
    // UI components
    QTabWidget *tabWidget;
    class MusicTab *musicTab;
    class ChatTab *chatTab;
    class TTSTab *ttsTab;
    class QuizTab *quizTab;
    
    // Settings
    bool darkMode;
    std::string language;
};
