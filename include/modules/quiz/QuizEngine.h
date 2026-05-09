#pragma once

#include <string>
#include <vector>
#include "data/Models.h"

class QuizEngine {
public:
    QuizEngine();
    ~QuizEngine();
    
    // Quiz control
    void startQuiz(const std::vector<Models::QuizQuestion>& questions, const std::string& quizType);
    void endQuiz();
    
    // Question navigation
    Models::QuizQuestion getCurrentQuestion() const;
    bool hasNextQuestion() const;
    void nextQuestion();
    
    // Answer evaluation
    bool checkAnswer(const std::string& answer);
    
    // Score tracking
    int getScore() const;
    int getTotalQuestions() const;
    double getAccuracy() const;
    int getCurrentQuestionNumber() const;
    
    // Quiz info
    std::string getQuizType() const;

private:
    std::vector<Models::QuizQuestion> questions;
    std::string quizType;
    int currentQuestionIndex;
    int score;
    int totalQuestions;
    
    std::string normalizeAnswer(const std::string& answer) const;
};
