#pragma once

#include <QMainWindow>
#include <QTabWidget>
#include <QLabel>
#include <QPushButton>
#include <memory>

// Forward declarations
class MusicTab;
class ChatTab;
class TTSTab;
class QuizTab;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent* event) override;

private:
    void setupUI();
    void setupStyle();
    void setupConnections();
    void createMenuBar();
    void createStatusBar();
    void loadSettings();
    void saveSettings();

    // UI Components
    QTabWidget* tabWidget;
    std::unique_ptr<MusicTab> musicTab;
    std::unique_ptr<ChatTab> chatTab;
    std::unique_ptr<TTSTab> ttsTab;
    std::unique_ptr<QuizTab> quizTab;

    // Status bar widgets
    QLabel* statusLabel;
    QLabel* connectionStatusLabel;
    QPushButton* settingsButton;

    // Apple-style design constants
    static constexpr int WINDOW_WIDTH = 1200;
    static constexpr int WINDOW_HEIGHT = 800;
    static constexpr int CORNER_RADIUS = 12;
    static constexpr int SHADOW_BLUR = 20;
};
