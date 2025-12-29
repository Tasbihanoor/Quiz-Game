/*
Project Title: Console-Based Quiz Game (QuizMaster)

Description:
This project is a console-based quiz game developed using C++.
The game allows the user to interact through a simple text-based menu.
The user can start a quiz, attempt multiple-choice questions, and view high scores.

Features of the Project:
1. User can enter their name and select a quiz category.
2. Each question has four options, and the user answers by entering an option number (1–4).
3. A time limit of 10 seconds is given for each question.
4. If the user answers within the time limit, instant feedback (Correct / Wrong) is shown.
5. If the user fails to answer within 10 seconds, the question is marked as Time Out.
6. The program keeps track of score, correct answers, and wrong answers.
7. High scores are saved in a file and can be viewed later.

Concepts Used in This Project:
1. Structures (to store questions and options)
2. Functions (for modular and organized code)
3. File handling (reading questions and saving high scores)
4. Loops and conditional statements
5. Basic time handling using <ctime>
*/



#include <iostream>
#include <fstream>
#include <string>
#include <ctime>

using namespace std;

const int TOTAL_QUESTIONS = 6;
const int TIME_LIMIT = 10;

// Question structure
struct Question {
    string statement;
    string options[4];
    int correctOption;
};

// Function declarations
void showMenu();
void startQuiz();
void displayQuestion(const Question& q, int number);
void saveHighScore(const string& name, int score);
void viewHighScores();
int loadQuestions(const string& filename, Question questions[]);

int main() {
    int choice;

    do {
        showMenu();
        cin >> choice;

        switch (choice) {
            case 1:
                startQuiz();
                break;
            case 2:
                viewHighScores();
                break;
            case 3:
                cout << "\n========================================\n";
                cout << "Thank you for playing QuizMaster! Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please select 1-3.\n";
        }
    } while (choice != 3);

    return 0;
}

// Display main menu
void showMenu() {
    cout << "\n========================================\n";
    cout << "          Welcome to QuizMaster!\n";
    cout << "========================================\n";
    cout << "1. Start Quiz\n";
    cout << "2. View High Scores\n";
    cout << "3. Exit Game\n";
    cout << "Please select an option (1-3): ";
}

// load questions from file
int loadQuestions(const string& filename, Question questions[]) {
    ifstream file(filename);
    int count = 0;

    if (!file) return 0;

    while (count < TOTAL_QUESTIONS && getline(file, questions[count].statement)) {
        for (int i = 0; i < 4; i++) {
            getline(file, questions[count].options[i]);
        }
        file >> questions[count].correctOption;
        file.ignore();
        count++;
    }

    file.close();
    return count;
}

// Start the quiz
void startQuiz() {
    Question questions[TOTAL_QUESTIONS];
    string name;
    int category;
    int score = 0, correct = 0, wrong = 0;

    cin.ignore();
    cout << "\nEnter your name: ";
    getline(cin, name);

    cout << "\nSelect Category:\n";
    cout << "1. Science\n2. Computer\n3. Sports\n4. History\n5. IQ\n";
    cout << "Choice: ";
    cin >> category;

    // Determine filename based on category
    string filename =
        (category == 1) ? "science.txt" :
        (category == 2) ? "computer.txt" :
        (category == 3) ? "sports.txt" :
        (category == 4) ? "history.txt" : "iq.txt";

    if (loadQuestions(filename, questions) < TOTAL_QUESTIONS) {
        cout << "Not enough questions.\n";
        return;
    }

    cout << "\n========================================\n";
    cout << "               Quiz Time!\n";
    cout << "========================================\n";

    // Quiz loop
    for (int i = 0; i < TOTAL_QUESTIONS; i++) {
        displayQuestion(questions[i], i + 1);

        cout << "Time Remaining: " << TIME_LIMIT << " seconds...\n";
        cout << "Enter your answer (1-4): ";

        time_t startTime = time(0);
        int answer;
        cin >> answer;
        time_t endTime = time(0);

        if (difftime(endTime, startTime) > TIME_LIMIT) {
            cout << "\nTime Out!\n";
            cout << "Press any key to continue...\n";
            cin.ignore();
            cin.get();
            wrong++;
            continue;
        }
        // Check answer
        if (answer == questions[i].correctOption) {
            cout << "\n========================================\n";
            cout << "                  Correct!\n";
            cout << "========================================\n";
            score += 10;
            correct++;
        } else {
            cout << "\n========================================\n";
            cout << "                   Wrong!\n";
            cout << "========================================\n";
            cout << "The correct answer is: "
                 << questions[i].options[questions[i].correctOption - 1] << "\n";
            wrong++;
        }
    }
    // Quiz summary
    cout << "\n========================================\n";
    cout << "               Quiz Completed!\n";
    cout << "========================================\n\n";
    cout << "Your Final Score: " << score << " Points\n\n";
    cout << "Correct Answers: " << correct << "\n";
    cout << "Wrong Answers: " << wrong << "\n\n";
    cout << "Thank you for playing QuizMaster!\n";
    cout << "Press any key to return to the main menu.\n";

    saveHighScore(name, score);
    cin.ignore();
    cin.get();
}

// question display 
void displayQuestion(const Question& q, int number) {
    cout << "\nQuestion " << number << ": " << q.statement << "\n";
    for (int i = 0; i < 4; i++) {
        cout << i + 1 << ". " << q.options[i] << "\n";
    }
}

// Save high score to file
void saveHighScore(const string& name, int score) {
    ofstream file("high_scores.txt", ios::app);
    if (file)
        file << name << " - " << score << " points\n";
}

// View high scores
void viewHighScores() {
    ifstream file("high_scores.txt");
    if (!file) {
        cout << "No high scores found.\n";
        return;
    }

    cout << "\n========================================\n";
    cout << "               High Scores\n";
    cout << "========================================\n\n";

    string line;
    int rank = 1;
    while (getline(file, line) && rank <= 5) {
        cout << rank++ << ". " << line << "\n";
    }

    cout << "\nPress any key to return to the main menu.\n";
    cin.ignore();
    cin.get();
}