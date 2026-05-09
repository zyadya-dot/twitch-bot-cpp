#include "modules/quiz/QuizEngine.h"
#include "utils/Logger.h"
#include "utils/Helpers.h"
#include <algorithm>
#include <random>

QuizEngine::QuizEngine() : currentQuestionIndex(0), score(0), totalQuestions(0) {
}

QuizEngine::~QuizEngine() {
}

void QuizEngine::startQuiz(const std::vector<Models::QuizQuestion>& questions, const std::string& quizType) {
    this->questions = questions;
    this->quizType = quizType;
    currentQuestionIndex = 0;
    score = 0;
    totalQuestions = questions.size();
    
    // Shuffle questions
    auto rng = std::default_random_engine{};
    std::shuffle(this->questions.begin(), this->questions.end(), rng);
    
    Logger::info("Quiz started: " + quizType + " with " + std::to_string(totalQuestions) + " questions");
}

Models::QuizQuestion QuizEngine::getCurrentQuestion() const {
    if (currentQuestionIndex < questions.size()) {
        return questions[currentQuestionIndex];
    }
    return Models::QuizQuestion();
}

bool QuizEngine::checkAnswer(const std::string& answer) {
    if (currentQuestionIndex >= questions.size()) {
        return false;
    }
    
    const auto& currentQ = questions[currentQuestionIndex];
    bool isCorrect = normalizeAnswer(answer) == normalizeAnswer(currentQ.answer);
    
    if (isCorrect) {
        score++;
    }
    
    currentQuestionIndex++;
    return isCorrect;
}

bool QuizEngine::hasNextQuestion() const {
    return currentQuestionIndex < questions.size();
}

void QuizEngine::nextQuestion() {
    if (hasNextQuestion()) {
        currentQuestionIndex++;
    }
}

int QuizEngine::getScore() const {
    return score;
}

int QuizEngine::getTotalQuestions() const {
    return totalQuestions;
}

double QuizEngine::getAccuracy() const {
    if (totalQuestions == 0) return 0.0;
    return (double)score / totalQuestions * 100.0;
}

int QuizEngine::getCurrentQuestionNumber() const {
    return currentQuestionIndex + 1;
}

std::string QuizEngine::getQuizType() const {
    return quizType;
}

void QuizEngine::endQuiz() {
    Logger::info("Quiz ended: " + quizType + " - Score: " + std::to_string(score) + "/" + std::to_string(totalQuestions));
}

std::string QuizEngine::normalizeAnswer(const std::string& answer) const {
    // Convert to lowercase and remove extra spaces
    std::string normalized = answer;
    
    // Convert to lowercase
    std::transform(normalized.begin(), normalized.end(), normalized.begin(), ::tolower);
    
    // Remove leading/trailing spaces
    size_t start = normalized.find_first_not_of(" ");
    size_t end = normalized.find_last_not_of(" ");
    if (start != std::string::npos) {
        normalized = normalized.substr(start, end - start + 1);
    }
    
    return normalized;
}
