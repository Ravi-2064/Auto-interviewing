#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <numeric>
#include <algorithm>
#include <iomanip>
#include <map>
#include "llama.h"

struct InterviewQuestion {
    std::string question;
    std::string feedback;
    std::string ai_verification;
    int score = -1;
    std::string category;
    std::string difficulty;
};

llama_model *g_model = nullptr;
llama_context *g_ctx = nullptr;
const llama_vocab *g_vocab = nullptr;
bool g_model_loaded = false;

std::string run_llama_feedback(const std::string &question, const std::string &answer) {
    if (!g_model_loaded) {
        // Demo mode feedback
        if (answer.length() < 10) {
            return "Your answer is quite brief. Try to provide more detailed explanations with examples to demonstrate your understanding.";
        } else if (answer.find("class") != std::string::npos || answer.find("object") != std::string::npos) {
            return "Good understanding of basic concepts! You correctly identified key OOP principles. Consider adding examples of inheritance and encapsulation.";
        } else if (answer.find("polymorphism") != std::string::npos) {
            return "Excellent! You understand polymorphism well. You could enhance your answer by mentioning compile-time vs runtime polymorphism.";
        } else if (answer.find("memory") != std::string::npos || answer.find("stack") != std::string::npos || answer.find("heap") != std::string::npos) {
            return "Good grasp of memory management concepts! Consider explaining the differences in allocation, deallocation, and access patterns.";
        } else {
            return "Your answer shows some understanding. Try to be more specific and provide concrete examples to strengthen your response.";
        }
    }
    
    // Create a prompt for feedback
    std::string prompt = "You are an expert interviewer. Please provide constructive feedback for this answer to the interview question.\n\nQuestion: " + question + "\nAnswer: " + answer + "\n\nFeedback:";
    
    // Tokenize the prompt
    const int n_prompt = -llama_tokenize(g_vocab, prompt.c_str(), prompt.size(), NULL, 0, true, true);
    if (n_prompt < 0) {
        return "Error: Failed to tokenize prompt.";
    }
    
    std::vector<llama_token> prompt_tokens(n_prompt);
    if (llama_tokenize(g_vocab, prompt.c_str(), prompt.size(), prompt_tokens.data(), prompt_tokens.size(), true, true) < 0) {
        return "Error: Failed to tokenize prompt.";
    }
    
    // Prepare batch
    llama_batch batch = llama_batch_get_one(prompt_tokens.data(), prompt_tokens.size());
    
    // Evaluate the prompt
    if (llama_decode(g_ctx, batch)) {
        return "Error: Failed to evaluate prompt.";
    }
    
    // Initialize sampler
    auto sparams = llama_sampler_chain_default_params();
    llama_sampler *smpl = llama_sampler_chain_init(sparams);
    llama_sampler_chain_add(smpl, llama_sampler_init_greedy());
    
    // Generate response
    std::string feedback;
    int max_tokens = 200;
    for (int i = 0; i < max_tokens; ++i) {
        llama_token new_token_id = llama_sampler_sample(smpl, g_ctx, -1);
        
        if (llama_vocab_is_eog(g_vocab, new_token_id)) {
            break;
        }
        
        char buf[128];
        int n = llama_token_to_piece(g_vocab, new_token_id, buf, sizeof(buf), 0, true);
        if (n < 0) {
            break;
        }
        std::string piece(buf, n);
        feedback += piece;
        
        // Prepare next batch
        batch = llama_batch_get_one(&new_token_id, 1);
        if (llama_decode(g_ctx, batch)) {
            break;
        }
    }
    
    llama_sampler_free(smpl);
    return feedback.empty() ? "No feedback generated." : feedback;
}

std::string run_llama_verification(const std::string &question, const std::string &answer) {
    if (!g_model_loaded) {
        // Demo mode verification
        if (answer.length() < 5) {
            return "❌ Answer too brief - needs more detail and explanation.";
        } else if (answer.find("class") != std::string::npos && answer.find("object") != std::string::npos) {
            return "✅ Good understanding of class vs object distinction.";
        } else if (answer.find("polymorphism") != std::string::npos) {
            return "✅ Correctly identifies polymorphism concept.";
        } else if (answer.find("stack") != std::string::npos && answer.find("heap") != std::string::npos) {
            return "✅ Correctly mentions both stack and heap memory.";
        } else if (answer.find("garbage") != std::string::npos || answer.find("collection") != std::string::npos) {
            return "✅ Mentions garbage collection - good start.";
        } else if (answer.find("dependency") != std::string::npos || answer.find("injection") != std::string::npos) {
            return "✅ Correctly identifies dependency injection concept.";
        } else if (answer.find("REST") != std::string::npos || answer.find("GraphQL") != std::string::npos) {
            return "✅ Mentions API technologies - good awareness.";
        } else if (answer.find("singleton") != std::string::npos) {
            return "✅ Correctly identifies singleton pattern.";
        } else if (answer.find("microservices") != std::string::npos) {
            return "✅ Correctly identifies microservices architecture.";
        } else if (answer.find("binary") != std::string::npos || answer.find("search") != std::string::npos) {
            return "✅ Correctly identifies binary search algorithm.";
        } else if (answer.find("hash") != std::string::npos || answer.find("table") != std::string::npos) {
            return "✅ Correctly identifies hash table data structure.";
        } else {
            return "⚠️ Partial understanding - could benefit from more specific technical details.";
        }
    }
    
    // Create a prompt for AI verification
    std::string prompt = "You are an expert technical interviewer. Verify if this answer to the interview question is correct and complete. Provide a brief verification:\n\nQuestion: " + question + "\nAnswer: " + answer + "\n\nVerification:";
    
    // Tokenize the prompt
    const int n_prompt = -llama_tokenize(g_vocab, prompt.c_str(), prompt.size(), NULL, 0, true, true);
    if (n_prompt < 0) {
        return "Error: Failed to tokenize prompt.";
    }
    
    std::vector<llama_token> prompt_tokens(n_prompt);
    if (llama_tokenize(g_vocab, prompt.c_str(), prompt.size(), prompt_tokens.data(), prompt_tokens.size(), true, true) < 0) {
        return "Error: Failed to tokenize prompt.";
    }
    
    // Prepare batch
    llama_batch batch = llama_batch_get_one(prompt_tokens.data(), prompt_tokens.size());
    
    // Evaluate the prompt
    if (llama_decode(g_ctx, batch)) {
        return "Error: Failed to evaluate prompt.";
    }
    
    // Initialize sampler
    auto sparams = llama_sampler_chain_default_params();
    llama_sampler *smpl = llama_sampler_chain_init(sparams);
    llama_sampler_chain_add(smpl, llama_sampler_init_greedy());
    
    // Generate response
    std::string verification;
    int max_tokens = 150;
    for (int i = 0; i < max_tokens; ++i) {
        llama_token new_token_id = llama_sampler_sample(smpl, g_ctx, -1);
        
        if (llama_vocab_is_eog(g_vocab, new_token_id)) {
            break;
        }
        
        char buf[128];
        int n = llama_token_to_piece(g_vocab, new_token_id, buf, sizeof(buf), 0, true);
        if (n < 0) {
            break;
        }
        std::string piece(buf, n);
        verification += piece;
        
        // Prepare next batch
        batch = llama_batch_get_one(&new_token_id, 1);
        if (llama_decode(g_ctx, batch)) {
            break;
        }
    }
    
    llama_sampler_free(smpl);
    return verification.empty() ? "No verification generated." : verification;
}

int run_llama_score(const std::string &question, const std::string &answer) {
    if (!g_model_loaded) {
        // Demo mode scoring
        if (answer.length() < 10) {
            return 3; // Poor - too brief
        } else if (answer.length() < 30) {
            return 5; // Fair - basic understanding
        } else if (answer.length() < 60) {
            return 7; // Good - decent explanation
        } else {
            return 8; // Very good - detailed answer
        }
    }
    
    // Create a prompt for scoring
    std::string prompt = "You are an expert interviewer. Rate this answer to the interview question on a scale of 1-10, where 1 is poor and 10 is excellent. Respond with only the number.\n\nQuestion: " + question + "\nAnswer: " + answer + "\n\nScore (1-10):";
    
    // Tokenize the prompt
    const int n_prompt = -llama_tokenize(g_vocab, prompt.c_str(), prompt.size(), NULL, 0, true, true);
    if (n_prompt < 0) {
        return -1;
    }
    
    std::vector<llama_token> prompt_tokens(n_prompt);
    if (llama_tokenize(g_vocab, prompt.c_str(), prompt.size(), prompt_tokens.data(), prompt_tokens.size(), true, true) < 0) {
        return -1;
    }
    
    // Prepare batch
    llama_batch batch = llama_batch_get_one(prompt_tokens.data(), prompt_tokens.size());
    
    // Evaluate the prompt
    if (llama_decode(g_ctx, batch)) {
        return -1;
    }
    
    // Initialize sampler
    auto sparams = llama_sampler_chain_default_params();
    llama_sampler *smpl = llama_sampler_chain_init(sparams);
    llama_sampler_chain_add(smpl, llama_sampler_init_greedy());
    
    // Generate response
    std::string score_str;
    int max_tokens = 10;
    for (int i = 0; i < max_tokens; ++i) {
        llama_token new_token_id = llama_sampler_sample(smpl, g_ctx, -1);
        
        if (llama_vocab_is_eog(g_vocab, new_token_id)) {
            break;
        }
        
        char buf[128];
        int n = llama_token_to_piece(g_vocab, new_token_id, buf, sizeof(buf), 0, true);
        if (n < 0) {
            break;
        }
        std::string piece(buf, n);
        score_str += piece;
        
        // Prepare next batch
        batch = llama_batch_get_one(&new_token_id, 1);
        if (llama_decode(g_ctx, batch)) {
            break;
        }
    }
    
    llama_sampler_free(smpl);
    
    // Parse the score
    try {
        int score = std::stoi(score_str);
        if (score >= 1 && score <= 10) {
            return score;
        }
    } catch (...) {
        // Invalid number
    }
    
    return -1;
}

std::string run_llama_generate_question() {
    if (!g_model_loaded) {
        return "Error: Model not loaded. Please ensure a model file is available.";
    }
    
    // Create a prompt for question generation
    std::string prompt = "You are an expert interviewer. Generate a relevant technical interview question for a software developer. The question should be clear, specific, and appropriate for a mid-level developer. Question:";
    
    // Tokenize the prompt
    const int n_prompt = -llama_tokenize(g_vocab, prompt.c_str(), prompt.size(), NULL, 0, true, true);
    if (n_prompt < 0) {
        return "Error: Failed to tokenize prompt.";
    }
    
    std::vector<llama_token> prompt_tokens(n_prompt);
    if (llama_tokenize(g_vocab, prompt.c_str(), prompt.size(), prompt_tokens.data(), prompt_tokens.size(), true, true) < 0) {
        return "Error: Failed to tokenize prompt.";
    }
    
    // Prepare batch
    llama_batch batch = llama_batch_get_one(prompt_tokens.data(), prompt_tokens.size());
    
    // Evaluate the prompt
    if (llama_decode(g_ctx, batch)) {
        return "Error: Failed to evaluate prompt.";
    }
    
    // Initialize sampler
    auto sparams = llama_sampler_chain_default_params();
    llama_sampler *smpl = llama_sampler_chain_init(sparams);
    llama_sampler_chain_add(smpl, llama_sampler_init_greedy());
    
    // Generate response
    std::string question;
    int max_tokens = 100;
    for (int i = 0; i < max_tokens; ++i) {
        llama_token new_token_id = llama_sampler_sample(smpl, g_ctx, -1);
        
        if (llama_vocab_is_eog(g_vocab, new_token_id)) {
            break;
        }
        
        char buf[128];
        int n = llama_token_to_piece(g_vocab, new_token_id, buf, sizeof(buf), 0, true);
        if (n < 0) {
            break;
        }
        std::string piece(buf, n);
        question += piece;
        
        // Prepare next batch
        batch = llama_batch_get_one(&new_token_id, 1);
        if (llama_decode(g_ctx, batch)) {
            break;
        }
    }
    
    llama_sampler_free(smpl);
    return question.empty() ? "Error: No question generated." : question;
}

void print_detailed_summary(const std::vector<InterviewQuestion> &questions, const std::vector<std::string> &userAnswers) {
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "           DETAILED INTERVIEW SUMMARY" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    
    int total = 0, count = 0;
    std::map<std::string, std::vector<int>> category_scores;
    std::map<std::string, std::vector<int>> difficulty_scores;
    
    for (size_t i = 0; i < questions.size(); ++i) {
        std::cout << "\n" << std::string(50, '-') << std::endl;
        std::cout << "Question " << (i+1) << ":" << std::endl;
        std::cout << "Category: " << questions[i].category << std::endl;
        std::cout << "Difficulty: " << questions[i].difficulty << std::endl;
        std::cout << "Question: " << questions[i].question << std::endl;
        std::cout << "Your Answer: " << userAnswers[i] << std::endl;
        std::cout << "AI Verification: " << questions[i].ai_verification << std::endl;
        std::cout << "Feedback: " << questions[i].feedback << std::endl;
        
        if (questions[i].score != -1) {
            std::cout << "Score: " << questions[i].score << "/10" << std::endl;
            total += questions[i].score;
            count++;
            
            // Track scores by category and difficulty
            if (!questions[i].category.empty()) {
                category_scores[questions[i].category].push_back(questions[i].score);
            }
            if (!questions[i].difficulty.empty()) {
                difficulty_scores[questions[i].difficulty].push_back(questions[i].score);
            }
        } else {
            std::cout << "Score: [Unavailable]" << std::endl;
        }
    }
    
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "OVERALL PERFORMANCE" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    
    if (count > 0) {
        double avg = double(total) / count;
        std::cout << "Average Score: " << std::fixed << std::setprecision(2) << avg << "/10" << std::endl;
        std::cout << "Total Questions: " << questions.size() << std::endl;
        std::cout << "Scored Questions: " << count << std::endl;
        
        // Performance by category
        if (!category_scores.empty()) {
            std::cout << "\nPerformance by Category:" << std::endl;
            for (const auto &cat : category_scores) {
                double cat_avg = std::accumulate(cat.second.begin(), cat.second.end(), 0.0) / cat.second.size();
                std::cout << "  " << cat.first << ": " << std::fixed << std::setprecision(2) << cat_avg << "/10 (" << cat.second.size() << " questions)" << std::endl;
            }
        }
        
        // Performance by difficulty
        if (!difficulty_scores.empty()) {
            std::cout << "\nPerformance by Difficulty:" << std::endl;
            for (const auto &diff : difficulty_scores) {
                double diff_avg = std::accumulate(diff.second.begin(), diff.second.end(), 0.0) / diff.second.size();
                std::cout << "  " << diff.first << ": " << std::fixed << std::setprecision(2) << diff_avg << "/10 (" << diff.second.size() << " questions)" << std::endl;
            }
        }
        
        // Grade assessment
        std::cout << "\nGrade Assessment:" << std::endl;
        if (avg >= 9.0) {
            std::cout << "  Outstanding! Excellent technical knowledge." << std::endl;
        } else if (avg >= 7.5) {
            std::cout << "  Very Good! Strong technical foundation." << std::endl;
        } else if (avg >= 6.0) {
            std::cout << "  Good! Solid understanding with room for improvement." << std::endl;
        } else if (avg >= 4.0) {
            std::cout << "  Fair. Consider reviewing core concepts." << std::endl;
        } else {
            std::cout << "  Needs improvement. Focus on fundamental concepts." << std::endl;
        }
    }
    
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "Thank you for participating in the interview!" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
}

int main() {
    std::cout << "Auto-Interviewing Console Application" << std::endl;
    std::cout << "=====================================" << std::endl;
    
    // Load dynamic backends
    ggml_backend_load_all();
    
    // Try to load model
    std::cout << "Attempting to load model..." << std::endl;
    llama_model_params model_params = llama_model_default_params();
    g_model = llama_model_load_from_file("models/llama-2-7b-chat.Q4_K_M.gguf", model_params);
    if (!g_model) {
        std::cout << "Warning: Failed to load model. Running in demo mode with enhanced features." << std::endl;
        g_model_loaded = false;
    } else {
        g_vocab = llama_model_get_vocab(g_model);
        llama_context_params ctx_params = llama_context_default_params();
        ctx_params.n_ctx = 2048;
        ctx_params.n_batch = 512;
        g_ctx = llama_init_from_model(g_model, ctx_params);
        g_model_loaded = (g_ctx != nullptr);
        if (!g_model_loaded) {
            std::cout << "Warning: Failed to create context. Running in demo mode with enhanced features." << std::endl;
        } else {
            std::cout << "Model loaded successfully!" << std::endl;
        }
    }
    
    std::vector<InterviewQuestion> questions;
    std::vector<std::string> userAnswers;
    int currentIndex = 0;
    
    // Demo mode questions if no model - limited to 5 questions
    if (!g_model_loaded) {
        questions = {
            {"What is the difference between a class and an object?", "", "", -1, "OOP", "Beginner"},
            {"Explain the concept of polymorphism in object-oriented programming.", "", "", -1, "OOP", "Intermediate"},
            {"What is the difference between stack and heap memory?", "", "", -1, "Memory Management", "Intermediate"},
            {"How does garbage collection work in Java?", "", "", -1, "Memory Management", "Advanced"},
            {"Explain the concept of dependency injection.", "", "", -1, "Design Patterns", "Intermediate"}
        };
        userAnswers.resize(questions.size());
    }
    
    while (true) {
        std::cout << "\n=== Question " << (currentIndex + 1) << " ===" << std::endl;
        
        // Generate or display question
        if (g_model_loaded) {
            std::cout << "Generating question..." << std::endl;
            std::string question = run_llama_generate_question();
            if (currentIndex >= questions.size()) {
                questions.push_back({question, "", "", -1, "Technical", "Intermediate"});
                userAnswers.push_back("");
            } else {
                questions[currentIndex].question = question;
            }
        }
        
        std::cout << "Question: " << questions[currentIndex].question << std::endl;
        if (!questions[currentIndex].category.empty()) {
            std::cout << "Category: " << questions[currentIndex].category << " | Difficulty: " << questions[currentIndex].difficulty << std::endl;
        }
        
        // Get user answer
        std::cout << "\nYour answer: ";
        std::string answer;
        std::getline(std::cin, answer);
        userAnswers[currentIndex] = answer;
        
        // Generate AI verification
        std::cout << "\nVerifying answer with AI..." << std::endl;
        std::string verification = run_llama_verification(questions[currentIndex].question, answer);
        questions[currentIndex].ai_verification = verification;
        std::cout << "AI Verification: " << verification << std::endl;
        
        // Generate feedback and score
        std::cout << "\nGenerating feedback..." << std::endl;
        std::string feedback = run_llama_feedback(questions[currentIndex].question, answer);
        questions[currentIndex].feedback = feedback;
        std::cout << "Feedback: " << feedback << std::endl;
        
        std::cout << "\nGenerating score..." << std::endl;
        int score = run_llama_score(questions[currentIndex].question, answer);
        questions[currentIndex].score = score;
        if (score != -1) {
            std::cout << "Score: " << score << "/10" << std::endl;
        } else {
            std::cout << "Score: [Unavailable]" << std::endl;
        }
        
        // Navigation
        std::cout << "\nOptions:" << std::endl;
        std::cout << "1. Next question" << std::endl;
        std::cout << "2. Previous question" << std::endl;
        std::cout << "3. Show detailed summary" << std::endl;
        std::cout << "4. Show quick summary" << std::endl;
        std::cout << "5. Exit" << std::endl;
        std::cout << "Choice: ";
        
        int choice;
        std::cin >> choice;
        std::cin.ignore(); // Clear newline
        
                 switch (choice) {
             case 1: // Next
                 if (currentIndex < questions.size() - 1) {
                     currentIndex++;
                 } else {
                     std::cout << "\n=== INTERVIEW COMPLETED ===" << std::endl;
                     std::cout << "You have answered all " << questions.size() << " questions!" << std::endl;
                     std::cout << "Showing final summary..." << std::endl;
                     print_detailed_summary(questions, userAnswers);
                     goto cleanup;
                 }
                 break;
            case 2: // Previous
                if (currentIndex > 0) {
                    currentIndex--;
                }
                break;
            case 3: // Detailed Summary
                print_detailed_summary(questions, userAnswers);
                break;
            case 4: { // Quick Summary
                std::cout << "\n=== QUICK SUMMARY ===" << std::endl;
                int total = 0, count = 0;
                for (size_t i = 0; i < questions.size(); ++i) {
                    if (questions[i].score != -1) {
                        total += questions[i].score;
                        count++;
                    }
                }
                if (count > 0) {
                    double avg = double(total) / count;
                    std::cout << "Average Score: " << std::fixed << std::setprecision(2) << avg << "/10" << std::endl;
                    std::cout << "Questions Answered: " << questions.size() << std::endl;
                    std::cout << "Scored Questions: " << count << std::endl;
                }
                break;
            }
            case 5: // Exit
                goto cleanup;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
        }
    }
    
cleanup:
    if (g_ctx) llama_free(g_ctx);
    if (g_model) llama_model_free(g_model);
    
    return 0;
}
