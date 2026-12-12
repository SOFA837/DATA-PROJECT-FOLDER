#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <unordered_map>
#include <string>
#include <iomanip>
#include <cctype>

struct Question {
    int id;
    std::string topic;
    std::string prompt;
    std::vector<std::string> options; // 0->A, 1->B, 2->C, 3->D
    char correctOption;
    int points;
};

struct AnswerRecord {
    int questionId;
    std::string topic;
    std::string prompt;
    char chosenOption;
    char correctOption;
    bool isCorrect;
    int earnedPoints;
    int maxPoints;
};

struct GPAScale {
    double gpa;
    std::string letterGrade;
};

class SmartExamSystem {
private:
    std::unordered_map<std::string, std::vector<Question>> subjectBank;
    std::vector<AnswerRecord> currentResults;
    std::string studentName;
    std::string studentId;

    bool isValidEightDigitId(const std::string& id) const {
        if (id.length() != 8) {
            return false;
        }
        for (char c : id) {
            if (!std::isdigit(static_cast<unsigned char>(c))) {
                return false;
            }
        }
        return true;
    }

    GPAScale calculateGPA(double percentage) const {
        if (percentage >= 90.0) return {4.0, "A"};
        if (percentage >= 85.0) return {3.7, "A-"};
        if (percentage >= 80.0) return {3.3, "B+"};
        if (percentage >= 75.0) return {3.0, "B"};
        if (percentage >= 70.0) return {2.7, "B-"};
        if (percentage >= 65.0) return {2.3, "C+"};
        if (percentage >= 60.0) return {2.0, "C"};
        if (percentage >= 56.0) return {1.7, "C-"};
        if (percentage >= 53.0) return {1.3, "D+"};
        if (percentage >= 50.0) return {1.0, "D"};
        return {0.0, "F"};
    }

public:
    SmartExamSystem() {
        seedQuestions();
    }

    void collectStudentInfo() {
        std::cout << "========================================\n";
        std::cout << "          STUDENT REGISTRATION          \n";
        std::cout << "========================================\n";

        while (true) {
            std::cout << "Enter your full name: ";
            std::getline(std::cin >> std::ws, studentName);
            if (!studentName.empty()) {
                break;
            }
            std::cout << "Name cannot be empty. Please try again.\n";
        }

        while (true) {
            std::cout << "Enter your ID (must be 8 digits): ";
            std::cin >> studentId;
            if (isValidEightDigitId(studentId)) {
                break;
            }
            std::cout << "Invalid ID! Make sure it contains exactly 8 digits (0-9).\n";
        }

        std::cout << "\nRegistration complete: " << studentName << " (ID: " << studentId << ")\n\n";
    }

    void displaySubjectMenu() {
        collectStudentInfo();

        std::cout << "========================================\n";
        std::cout << "     EXAMINATION SUBJECT SELECTION      \n";
        std::cout << "========================================\n";
        std::cout << "Choose the following Subject:\n";
        std::cout << "  A. Math 1 (Algebra & Trigonometry)\n";
        std::cout << "  B. Math 2 (Calculus & Integration)\n";
        std::cout << "  C. Math 3 (Linear Algebra & DiffEq)\n";
        std::cout << "  D. Data Structures\n";
        std::cout << "----------------------------------------\n";

        char choice;
        std::string selectedSubject = "";

        while (true) {
            std::cout << "Enter your choice (A/B/C/D): ";
            std::string line;
            std::cin >> line;
            if (line.size() == 1) {
                choice = static_cast<char>(std::toupper(line[0]));
                if (choice == 'A') { selectedSubject = "Math 1"; break; }
                if (choice == 'B') { selectedSubject = "Math 2"; break; }
                if (choice == 'C') { selectedSubject = "Math 3"; break; }
                if (choice == 'D') { selectedSubject = "Data Structures"; break; }
            }
            std::cout << "Invalid choice. Please select A, B, C, or D.\n";
        }

        runExam(selectedSubject);
    }

    void runExam(const std::string& subjectName) {
        const auto& questions = subjectBank[subjectName];
        if (questions.empty()) {
            std::cout << "No questions loaded for " << subjectName << ".\n";
            return;
        }

        std::queue<Question> examQueue;
        for (const auto& q : questions) {
            examQueue.push(q);
        }

        std::stack<AnswerRecord> historyStack;
        currentResults.clear();

        std::cout << "\n========================================\n";
        std::cout << " STARTING EXAM: " << subjectName << "\n";
        std::cout << " Student: " << studentName << " | ID: " << studentId << "\n";
        std::cout << " Total Questions: " << examQueue.size() << "\n";
        std::cout << " Instructions: Enter A, B, C, or D. (U = Undo last choice)\n";
        std::cout << "========================================\n\n";

        int questionNumber = 1;
        while (!examQueue.empty()) {
            Question current = examQueue.front();

            std::cout << "[Q" << questionNumber << "/" << questions.size() << "] (" << current.topic << " | " << current.points << " pts)\n";
            std::cout << current.prompt << "\n";
            char label = 'A';
            for (const auto& opt : current.options) {
                std::cout << "  " << label++ << ") " << opt << "\n";
            }

            char choice = getValidInput();

            if (choice == 'U') {
                if (!historyStack.empty() && !currentResults.empty()) {
                    AnswerRecord last = historyStack.top();
                    historyStack.pop();
                    currentResults.pop_back();

                    for (const auto& q : questions) {
                        if (q.id == last.questionId) {
                            std::queue<Question> rebuilt;
                            rebuilt.push(q);
                            while (!examQueue.empty()) {
                                rebuilt.push(examQueue.front());
                                examQueue.pop();
                            }
                            examQueue = std::move(rebuilt);
                            questionNumber = std::max(1, questionNumber - 1);
                            std::cout << ">> Undid Q" << last.questionId << ". Reloading...\n\n";
                            break;
                        }
                    }
                } else {
                    std::cout << ">> Nothing to undo yet.\n\n";
                }
                continue;
            }

            examQueue.pop();

            bool correct = (choice == current.correctOption);
            int earned = correct ? current.points : 0;

            AnswerRecord rec{
                current.id,
                current.topic,
                current.prompt,
                choice,
                current.correctOption,
                correct,
                earned,
                current.points
            };

            currentResults.push_back(rec);
            historyStack.push(rec);
            questionNumber++;
            std::cout << ">> Answer recorded.\n\n";
        }

        generateReport(subjectName);
    }

private:
    char getValidInput() const {
        while (true) {
            std::cout << "Your answer: ";
            std::string line;
            std::cin >> line;
            if (line.size() == 1) {
                char c = static_cast<char>(std::toupper(line[0]));
                if (c == 'A' || c == 'B' || c == 'C' || c == 'D' || c == 'U') {
                    return c;
                }
            }
            std::cout << "Invalid input. Enter A, B, C, D, or U.\n";
        }
    }

    void generateReport(const std::string& subjectName) {
        int totalEarned = 0;
        int totalPossible = 0;
        int correctCount = 0;

        std::cout << "\n===================================================\n";
        std::cout << "          EXAM PERFORMANCE REPORT                  \n";
        std::cout << " Student : " << studentName << "\n";
        std::cout << " ID      : " << studentId << "\n";
        std::cout << " Subject : " << subjectName << "\n";
        std::cout << "===================================================\n\n";

        for (size_t i = 0; i < currentResults.size(); ++i) {
            const auto& r = currentResults[i];
            totalEarned += r.earnedPoints;
            totalPossible += r.maxPoints;
            if (r.isCorrect) correctCount++;

            std::cout << "Q" << (i + 1) << " ID #" << r.questionId << " [" << r.topic << "]\n";
            std::cout << "  Prompt: " << r.prompt << "\n";
            std::cout << "  Your Answer   : " << r.chosenOption << "\n";
            std::cout << "  Correct Answer: " << r.correctOption << "\n";
            std::cout << "  Status        : " << (r.isCorrect ? "[CORRECT]" : "[INCORRECT]")
                      << " (" << r.earnedPoints << "/" << r.maxPoints << " pts)\n";
            std::cout << "---------------------------------------------------\n";
        }

        double percentage = (totalPossible > 0)
            ? (static_cast<double>(totalEarned) / totalPossible) * 100.0
            : 0.0;

        GPAScale gradeInfo = calculateGPA(percentage);

        std::cout << "\n===================================================\n";
        std::cout << "                 FINAL EVALUATION                  \n";
        std::cout << "===================================================\n";
        std::cout << " Student Name        : " << studentName << "\n";
        std::cout << " Student ID          : " << studentId << "\n";
        std::cout << " Questions Attempted : " << currentResults.size() << "\n";
        std::cout << " Correct Answers     : " << correctCount << " / " << currentResults.size() << "\n";
        std::cout << " Total Marks         : " << totalEarned << " / " << totalPossible << "\n";
        std::cout << " Percentage Score    : " << std::fixed << std::setprecision(2) << percentage << "%\n";
        std::cout << " Letter Grade        : " << gradeInfo.letterGrade << "\n";
        std::cout << " Total GPA (4.0 Scale): " << std::setprecision(2) << gradeInfo.gpa << " / 4.00\n";
        std::cout << "===================================================\n";
    }

    void seedQuestions() {
        // --- MATH 1 (20 Questions) ---
        for (int i = 1; i <= 20; ++i) {
            subjectBank["Math 1"].push_back({
                i, "Algebra & Trig",
                "Math 1 Question " + std::to_string(i) + ": What is sin^2(x) + cos^2(x)?",
                {"0", "1", "-1", "tan(x)"}, 'B', 5
            });
        }

        // --- MATH 2 (20 Questions) ---
        for (int i = 1; i <= 20; ++i) {
            subjectBank["Math 2"].push_back({
                i, "Calculus",
                "Math 2 Question " + std::to_string(i) + ": What is d/dx(x^2)?",
                {"x", "2x", "x^3 / 3", "2"}, 'B', 5
            });
        }

        // --- MATH 3 (20 Questions) ---
        for (int i = 1; i <= 20; ++i) {
            subjectBank["Math 3"].push_back({
                i, "Linear Algebra",
                "Math 3 Question " + std::to_string(i) + ": What is the determinant of identity matrix I_2?",
                {"0", "1", "2", "-1"}, 'B', 5
            });
        }

        // --- DATA STRUCTURES (20 Questions) ---
        std::vector<std::string> dsTopics = {"Array", "Queue", "Stack", "Trees", "Hashing", "Graphs"};
        for (int i = 1; i <= 20; ++i) {
            std::string t = dsTopics[(i - 1) % dsTopics.size()];
            subjectBank["Data Structures"].push_back({
                i, t,
                "DS Question " + std::to_string(i) + ": Primary operational logic for " + t + "?",
                {"Sequential / Key indexing", "FIFO access pattern", "LIFO access pattern", "Hierarchical links"},
                'A', 5
            });
        }
    }
};

int main() {
    SmartExamSystem app;
    app.displaySubjectMenu();
    return 0;
}