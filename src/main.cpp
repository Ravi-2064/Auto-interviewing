#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QStringList>
#include <QTextEdit>
#include <QFuture>
#include <QtConcurrent>
#include <QFutureWatcher>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <vector>
#include <iostream>
#include <memory>
#include <numeric>
#include "llama.h"

struct InterviewQuestion {
    QString question;
    QString feedback;
    int score = -1;
};

llama_model *g_model = nullptr;
llama_context *g_ctx = nullptr;
bool g_model_loaded = false;

QString run_llama_feedback(const QString &question, const QString &answer) {
    if (!g_model_loaded) {
        return "Error: Model not loaded. Please ensure a model file is available.";
    }
    
    // Create a prompt for feedback
    QString prompt = QString("You are an expert interviewer. Please provide constructive feedback for this answer to the interview question.\n\nQuestion: %1\nAnswer: %2\n\nFeedback:").arg(question, answer);
    
    // Convert to std::string for llama.cpp
    std::string prompt_str = prompt.toStdString();
    
    // Tokenize the prompt
    std::vector<llama_token> tokens = llama_tokenize(g_ctx, prompt_str, true);
    
    // Evaluate the prompt
    if (llama_eval(g_ctx, tokens.data(), tokens.size(), 0, 1) != 0) {
        return "Error: Failed to evaluate prompt.";
    }
    
    // Generate response
    QString feedback;
    int max_tokens = 200;
    for (int i = 0; i < max_tokens; ++i) {
        llama_token new_token_id = llama_sample_token(g_ctx);
        
        if (new_token_id == llama_token_eos(g_ctx)) {
            break;
        }
        
        std::string piece = llama_token_to_piece(g_ctx, new_token_id);
        feedback += QString::fromStdString(piece);
        
        if (llama_eval(g_ctx, &new_token_id, 1, llama_get_kv_cache_token_count(g_ctx), 1) != 0) {
            break;
        }
    }
    
    return feedback.isEmpty() ? "No feedback generated." : feedback;
}

int run_llama_score(const QString &question, const QString &answer) {
    if (!g_model_loaded) {
        return -1;
    }
    
    // Create a prompt for scoring
    QString prompt = QString("You are an expert interviewer. Rate this answer to the interview question on a scale of 1-10, where 1 is poor and 10 is excellent. Respond with only the number.\n\nQuestion: %1\nAnswer: %2\n\nScore (1-10):").arg(question, answer);
    
    // Convert to std::string for llama.cpp
    std::string prompt_str = prompt.toStdString();
    
    // Tokenize the prompt
    std::vector<llama_token> tokens = llama_tokenize(g_ctx, prompt_str, true);
    
    // Evaluate the prompt
    if (llama_eval(g_ctx, tokens.data(), tokens.size(), 0, 1) != 0) {
        return -1;
    }
    
    // Generate response
    QString score_str;
    int max_tokens = 10;
    for (int i = 0; i < max_tokens; ++i) {
        llama_token new_token_id = llama_sample_token(g_ctx);
        
        if (new_token_id == llama_token_eos(g_ctx)) {
            break;
        }
        
        std::string piece = llama_token_to_piece(g_ctx, new_token_id);
        score_str += QString::fromStdString(piece);
        
        if (llama_eval(g_ctx, &new_token_id, 1, llama_get_kv_cache_token_count(g_ctx), 1) != 0) {
            break;
        }
    }
    
    // Parse the score
    bool ok;
    int score = score_str.trimmed().toInt(&ok);
    if (ok && score >= 1 && score <= 10) {
        return score;
    }
    
    return -1;
}

QString run_llama_generate_question() {
    if (!g_model_loaded) {
        return "Error: Model not loaded. Please ensure a model file is available.";
    }
    
    // Create a prompt for question generation
    QString prompt = "You are an expert interviewer. Generate a relevant technical interview question for a software developer. The question should be clear, specific, and appropriate for a mid-level developer. Question:";
    
    // Convert to std::string for llama.cpp
    std::string prompt_str = prompt.toStdString();
    
    // Tokenize the prompt
    std::vector<llama_token> tokens = llama_tokenize(g_ctx, prompt_str, true);
    
    // Evaluate the prompt
    if (llama_eval(g_ctx, tokens.data(), tokens.size(), 0, 1) != 0) {
        return "Error: Failed to evaluate prompt.";
    }
    
    // Generate response
    QString question;
    int max_tokens = 100;
    for (int i = 0; i < max_tokens; ++i) {
        llama_token new_token_id = llama_sample_token(g_ctx);
        
        if (new_token_id == llama_token_eos(g_ctx)) {
            break;
        }
        
        std::string piece = llama_token_to_piece(g_ctx, new_token_id);
        question += QString::fromStdString(piece);
        
        if (llama_eval(g_ctx, &new_token_id, 1, llama_get_kv_cache_token_count(g_ctx), 1) != 0) {
            break;
        }
    }
    
    return question.isEmpty() ? "Error: No question generated." : question;
}

class InterviewWidget : public QWidget {
    Q_OBJECT
public:
    InterviewWidget(QWidget *parent = nullptr)
        : QWidget(parent), currentIndex(0)
    {
        questions.push_back({"", ""});
        QVBoxLayout *mainLayout = new QVBoxLayout(this);
        questionLabel = new QLabel(this);
        questionLabel->setWordWrap(true);
        mainLayout->addWidget(questionLabel);
        generateQuestionButton = new QPushButton("Generate Next Question", this);
        mainLayout->addWidget(generateQuestionButton);
        answerEdit = new QTextEdit(this);
        answerEdit->setPlaceholderText("Type your answer here...");
        mainLayout->addWidget(answerEdit);
        feedbackLabel = new QLabel(this);
        feedbackLabel->setStyleSheet("color: #007700;");
        feedbackLabel->setWordWrap(true);
        mainLayout->addWidget(feedbackLabel);
        scoreLabel = new QLabel(this);
        scoreLabel->setStyleSheet("color: #000099; font-weight: bold;");
        mainLayout->addWidget(scoreLabel);
        getFeedbackButton = new QPushButton("Get Feedback & Score", this);
        mainLayout->addWidget(getFeedbackButton);
        exportButton = new QPushButton("Export Results", this);
        mainLayout->addWidget(exportButton);
        QHBoxLayout *navLayout = new QHBoxLayout();
        prevButton = new QPushButton("Previous", this);
        nextButton = new QPushButton("Next", this);
        navLayout->addWidget(prevButton);
        navLayout->addWidget(nextButton);
        mainLayout->addLayout(navLayout);
        connect(prevButton, &QPushButton::clicked, this, &InterviewWidget::goToPrevious);
        connect(nextButton, &QPushButton::clicked, this, &InterviewWidget::goToNext);
        connect(getFeedbackButton, &QPushButton::clicked, this, &InterviewWidget::generateFeedbackAndScore);
        connect(generateQuestionButton, &QPushButton::clicked, this, &InterviewWidget::generateQuestion);
        connect(exportButton, &QPushButton::clicked, this, &InterviewWidget::exportResults);
        feedbackWatcher = new QFutureWatcher<QString>(this);
        connect(feedbackWatcher, &QFutureWatcher<QString>::finished, this, &InterviewWidget::onFeedbackReady);
        scoreWatcher = new QFutureWatcher<int>(this);
        connect(scoreWatcher, &QFutureWatcher<int>::finished, this, &InterviewWidget::onScoreReady);
        questionWatcher = new QFutureWatcher<QString>(this);
        connect(questionWatcher, &QFutureWatcher<QString>::finished, this, &InterviewWidget::onQuestionReady);
        generateQuestion();
    }
    ~InterviewWidget() {
        feedbackWatcher->cancel();
        feedbackWatcher->waitForFinished();
        scoreWatcher->cancel();
        scoreWatcher->waitForFinished();
        questionWatcher->cancel();
        questionWatcher->waitForFinished();
    }
private slots:
    void goToPrevious() {
        if (currentIndex > 0) {
            saveAnswer();
            currentIndex--;
            updateUI();
        }
    }
    void goToNext() {
        if (currentIndex < questions.size() - 1) {
            saveAnswer();
            currentIndex++;
            updateUI();
        } else if (currentIndex == questions.size() - 1) {
            saveAnswer();
            showSummary();
        }
    }
    void generateFeedbackAndScore() {
        saveAnswer();
        QString question = questions[currentIndex].question;
        QString answer = answerEdit->toPlainText();
        feedbackLabel->setText("Generating feedback, please wait...");
        scoreLabel->setText("");
        getFeedbackButton->setEnabled(false);
        QFuture<QString> feedbackFuture = QtConcurrent::run(run_llama_feedback, question, answer);
        feedbackWatcher->setFuture(feedbackFuture);
    }
    void onFeedbackReady() {
        QString feedback = feedbackWatcher->result();
        questions[currentIndex].feedback = feedback;
        feedbackLabel->setText(feedback);
        // Now run scoring
        QString question = questions[currentIndex].question;
        QString answer = answerEdit->toPlainText();
        QFuture<int> scoreFuture = QtConcurrent::run(run_llama_score, question, answer);
        scoreWatcher->setFuture(scoreFuture);
    }
    void onScoreReady() {
        int score = scoreWatcher->result();
        questions[currentIndex].score = score;
        if (score == -1)
            scoreLabel->setText("Score: [Unavailable]");
        else
            scoreLabel->setText("Score: " + QString::number(score) + "/10");
        getFeedbackButton->setEnabled(true);
    }
    void generateQuestion() {
        generateQuestionButton->setEnabled(false);
        questionLabel->setText("Generating question, please wait...");
        QFuture<QString> future = QtConcurrent::run(run_llama_generate_question);
        questionWatcher->setFuture(future);
    }
    void onQuestionReady() {
        QString question = questionWatcher->result();
        if (currentIndex == questions.size() - 1 && questions[currentIndex].question != "") {
            questions.push_back({question, ""});
            currentIndex++;
        } else {
            questions[currentIndex].question = question;
        }
        updateUI();
        generateQuestionButton->setEnabled(true);
    }
    void exportResults() {
        QString fileName = QFileDialog::getSaveFileName(this, "Export Interview Results", "interview_results.txt", "Text Files (*.txt)");
        if (fileName.isEmpty()) return;
        QFile file(fileName);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;
        QTextStream out(&file);
        out << "Interview Results\n\n";
        int total = 0, count = 0;
        for (int i = 0; i < questions.size(); ++i) {
            out << "Q" << (i+1) << ": " << questions[i].question << "\n";
            out << "Your Answer: " << (userAnswers.value(i)) << "\n";
            out << "Feedback: " << questions[i].feedback << "\n";
            if (questions[i].score != -1) {
                out << "Score: " << questions[i].score << "/10\n";
                total += questions[i].score;
                count++;
            } else {
                out << "Score: [Unavailable]\n";
            }
            out << "-----------------------------\n";
        }
        if (count > 0) {
            double avg = double(total) / count;
            out << "\nAverage Score: " << QString::number(avg, 'f', 2) << "/10\n";
        }
        out << "\nThank you for participating!\n";
        file.close();
    }
private:
    void updateUI() {
        if (questions[currentIndex].question.isEmpty())
            questionLabel->setText("[No question generated yet]");
        else
            questionLabel->setText("Q" + QString::number(currentIndex + 1) + ": " + questions[currentIndex].question);
        answerEdit->setText(userAnswers.value(currentIndex));
        feedbackLabel->setText(questions[currentIndex].feedback);
        if (questions[currentIndex].score == -1)
            scoreLabel->setText("");
        else
            scoreLabel->setText("Score: " + QString::number(questions[currentIndex].score) + "/10");
        prevButton->setEnabled(currentIndex > 0);
        nextButton->setText(currentIndex < questions.size() - 1 ? "Next" : "Finish");
        getFeedbackButton->setEnabled(true);
        generateQuestionButton->setEnabled(true);
    }
    void showSummary() {
        int total = 0, count = 0;
        for (const auto &q : questions) {
            if (q.score != -1) {
                total += q.score;
                count++;
            }
        }
        QString summary = "Interview complete!\n\n";
        if (count > 0) {
            double avg = double(total) / count;
            summary += "Average Score: " + QString::number(avg, 'f', 2) + "/10\n";
        } else {
            summary += "No scores available.\n";
        }
        summary += "\nThank you for participating!";
        feedbackLabel->setText(summary);
        scoreLabel->setText("");
    }
    void saveAnswer() {
        if (userAnswers.size() <= currentIndex)
            userAnswers.resize(currentIndex + 1);
        userAnswers[currentIndex] = answerEdit->toPlainText();
    }
    std::vector<InterviewQuestion> questions;
    QVector<QString> userAnswers;
    int currentIndex;
    QLabel *questionLabel;
    QTextEdit *answerEdit;
    QLabel *feedbackLabel;
    QLabel *scoreLabel;
    QPushButton *prevButton;
    QPushButton *nextButton;
    QPushButton *getFeedbackButton;
    QPushButton *generateQuestionButton;
    QPushButton *exportButton;
    QFutureWatcher<QString> *feedbackWatcher;
    QFutureWatcher<int> *scoreWatcher;
    QFutureWatcher<QString> *questionWatcher;
};

#include "main.moc"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    llama_model_params model_params = llama_model_default_params();
    g_model = llama_load_model_from_file("models/ggml-model-q4_0.bin", model_params);
    if (!g_model) {
        g_model_loaded = false;
        std::cerr << "Failed to load Llama.cpp model!" << std::endl;
    } else {
        llama_context_params ctx_params = llama_context_default_params();
        g_ctx = llama_new_context_with_model(g_model, ctx_params);
        g_model_loaded = (g_ctx != nullptr);
        if (!g_model_loaded) std::cerr << "Failed to create Llama.cpp context!" << std::endl;
    }
    InterviewWidget window;
    window.setWindowTitle("Auto-Interviewing App");
    window.resize(600, 450);
    window.show();
    int result = app.exec();
    if (g_ctx) llama_free(g_ctx);
    if (g_model) llama_free_model(g_model);
    return result;
} 