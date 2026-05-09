# Qt 6 GUI Integration Guide

## Overview

This document describes how to integrate the Qt 6 GUI components with the C++ backend modules (MusicManager, ChatManager, TTSManager, QuizEngine).

## Architecture

```
┌─────────────────────────────────────────────────────────┐
│                    MainWindow (Qt)                      │
├─────────────────────────────────────────────────────────┤
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐  │
│  │  MusicTab    │  │  ChatTab     │  │  TTSTab      │  │
│  │              │  │              │  │              │  │
│  │ ┌──────────┐ │  │ ┌──────────┐ │  │ ┌──────────┐ │  │
│  │ │Music     │ │  │ │Chat      │ │  │ │TTS       │ │  │
│  │ │Manager   │ │  │ │Manager   │ │  │ │Manager   │ │  │
│  │ └──────────┘ │  │ └──────────┘ │  │ └──────────┘ │  │
│  └──────────────┘  └──────────────┘  └──────────────┘  │
│  ┌──────────────┐                                       │
│  │  QuizTab     │                                       │
│  │              │                                       │
│  │ ┌──────────┐ │                                       │
│  │ │Quiz      │ │                                       │
│  │ │Engine    │ │                                       │
│  │ └──────────┘ │                                       │
│  └──────────────┘                                       │
└─────────────────────────────────────────────────────────┘
         │
         ▼
┌─────────────────────────────────────────────────────────┐
│              Backend Managers & APIs                    │
├─────────────────────────────────────────────────────────┤
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐  │
│  │ YouTube API  │  │ 7TV API      │  │ Twitch API   │  │
│  └──────────────┘  └──────────────┘  └──────────────┘  │
├─────────────────────────────────────────────────────────┤
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐  │
│  │ Database     │  │ Logger       │  │ Config       │  │
│  └──────────────┘  └──────────────┘  └──────────────┘  │
└─────────────────────────────────────────────────────────┘
```

## Signal/Slot Connection Pattern

Each tab should follow this pattern for backend integration:

### 1. Manager Initialization

```cpp
// In tab constructor
MusicTab::MusicTab(QWidget* parent) : QWidget(parent) {
    // Create manager instance
    musicManager = std::make_unique<MusicManager>();
    
    // Connect signals
    setupConnections();
}
```

### 2. Signal Connections

```cpp
void MusicTab::setupConnections() {
    // Connect button clicks to manager operations
    connect(playButton, &QPushButton::clicked, this, [this]() {
        musicManager->play();
        updateNowPlayingDisplay();
    });
    
    // Connect manager signals to UI updates
    // (Manager should emit signals on state changes)
}
```

### 3. UI Update Methods

```cpp
void MusicTab::updateNowPlayingDisplay() {
    auto current = musicManager->getCurrentTrack();
    if (current) {
        nowPlayingLabel->setText(QString::fromStdString(current->title));
        artistLabel->setText(QString::fromStdString(current->artist));
        durationLabel->setText(formatDuration(current->duration));
    }
}
```

## Integration Checklist

### MusicTab ↔ MusicManager

- [ ] Connect play button → `musicManager->play()`
- [ ] Connect pause button → `musicManager->pause()`
- [ ] Connect skip button → `musicManager->skipTrack()`
- [ ] Connect add to queue → `musicManager->addToQueue(url)`
- [ ] Connect remove from queue → `musicManager->removeFromQueue(index)`
- [ ] Connect clear queue → `musicManager->clearQueue()`
- [ ] Update progress bar on timer (50ms interval)
- [ ] Update now playing display on track change
- [ ] Update queue list widget on queue change

### ChatTab ↔ ChatManager

- [ ] Connect send button → `chatManager->sendMessage(text)`
- [ ] Connect ban button → `chatManager->banUser(username)` (via Twitch API)
- [ ] Connect timeout button → `chatManager->timeoutUser(username)`
- [ ] Connect mod button → `chatManager->promoteToMod(username)`
- [ ] Connect unmod button → `chatManager->demoteFromMod(username)`
- [ ] Load chat messages on tab open → `chatManager->getMessages(100)`
- [ ] Update chat display on new message
- [ ] Load 7TV emotes → `chatManager->getGlobalEmotes()`
- [ ] Render emotes in chat messages

### TTSTab ↔ TTSManager

- [ ] Connect start button → `ttsManager->startServer()`
- [ ] Connect stop button → `ttsManager->stopServer()`
- [ ] Update server status label on state change
- [ ] Connect test voice button → `ttsManager->generateSpeech(text, voice)`
- [ ] Connect assign voice → `ttsManager->assignVoiceToUser(username, voice)`
- [ ] Load user voice assignments → `ttsManager->getUserVoices()`
- [ ] Update assignment list widget
- [ ] Connect add to blacklist → `ttsManager->addToBlacklist(voice)`
- [ ] Load blacklist → `ttsManager->getBlacklist()`
- [ ] Update blacklist widget

### QuizTab ↔ QuizEngine

- [ ] Connect start quiz button → `quizEngine->startQuiz(questions, type)`
- [ ] Connect stop quiz button → `quizEngine->endQuiz()`
- [ ] Display current question → `quizEngine->getCurrentQuestion()`
- [ ] Connect submit answer → `quizEngine->checkAnswer(answer)`
- [ ] Connect skip button → `quizEngine->nextQuestion()`
- [ ] Update score display → `quizEngine->getScore()`
- [ ] Update accuracy bar → `quizEngine->getAccuracy()`
- [ ] Load quiz from database
- [ ] Save quiz results to database

## Data Flow Examples

### Example 1: Playing Music

```
User clicks Play Button
    ↓
MusicTab::setupConnections() slot triggered
    ↓
musicManager->play()
    ↓
MusicManager emits signal: trackStarted()
    ↓
MusicTab receives signal
    ↓
updateNowPlayingDisplay() called
    ↓
UI updates with current track info
```

### Example 2: Chat Message Received

```
Twitch Chat API receives message
    ↓
ChatManager::onMessageReceived() called
    ↓
ChatManager emits signal: messageReceived(username, text)
    ↓
ChatTab receives signal
    ↓
addChatMessage() called
    ↓
Message added to UI list widget
```

### Example 3: Quiz Answer Submitted

```
User enters answer and clicks Submit
    ↓
QuizTab::setupConnections() slot triggered
    ↓
quizEngine->checkAnswer(answer)
    ↓
QuizEngine validates and returns result
    ↓
updateScoreDisplay() called
    ↓
Score and accuracy bar updated
    ↓
If more questions: getCurrentQuestion() → display next
    ↓
If quiz complete: endQuiz() → show results
```

## Manager Signal Definitions

Each manager should emit signals for state changes. Add these to manager headers:

### MusicManager Signals
```cpp
signals:
    void trackStarted(const QString& title, const QString& artist);
    void trackEnded();
    void progressUpdated(int current, int total);
    void queueChanged();
    void errorOccurred(const QString& error);
```

### ChatManager Signals
```cpp
signals:
    void messageReceived(const QString& username, const QString& message);
    void userBanned(const QString& username);
    void connectionStatusChanged(bool connected);
    void emoteListUpdated();
```

### TTSManager Signals
```cpp
signals:
    void serverStatusChanged(bool running);
    void voiceAssignmentChanged();
    void blacklistUpdated();
    void speechGenerated(const QString& audioPath);
```

### QuizEngine Signals
```cpp
signals:
    void quizStarted(int totalQuestions);
    void questionChanged(const QString& question);
    void answerEvaluated(bool correct);
    void quizEnded(int score, int total);
```

## Thread Safety Considerations

For long-running operations (API calls, database queries):

1. Use `QThread` to run operations off the main thread
2. Emit signals from worker thread to update UI
3. Use `Qt::QueuedConnection` for cross-thread signals

Example:
```cpp
connect(musicManager.get(), &MusicManager::trackStarted,
        this, &MusicTab::updateNowPlayingDisplay,
        Qt::QueuedConnection);
```

## Building and Testing

1. Ensure all GUI files are in `src/gui/tabs/` and `include/gui/tabs/`
2. Update `CMakeLists.txt` with new source files
3. Build with: `cmake .. && make`
4. Run with: `./twitch-bot-cpp`

## Next Steps

1. Add Q_OBJECT macro and signals to manager classes
2. Implement signal emissions in manager methods
3. Complete signal/slot connections in tab classes
4. Add threading for long-running operations
5. Implement error handling and logging
6. Add unit tests for GUI components
7. Test end-to-end workflows
