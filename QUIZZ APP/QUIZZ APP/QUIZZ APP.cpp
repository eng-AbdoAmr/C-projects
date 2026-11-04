
#include <iostream>
#include <string>
#include <vector>
#include <cctype>
using std::cin;
using std::cout;
using std::endl;
using std::string;
using std::vector;

// Represents one question in the quiz

class Question
{
private:
    string prompt;
    vector<string> choices;
    char correctAnswer;

public:
    // Initialize the question and its choices
    Question(string p, string c1, string c2, string c3, char answer)
    {
        prompt = p;

        // Store the choices inside a vector
        choices = { c1, c2, c3 };

        // Store the correct answer as an uppercase letter
        correctAnswer = toupper(answer);
    }

    // Display the question and its choices
    void displayQuestion(int number)
    {
        cout << "----------------------\n";
        cout << "Q" << number << ": " << prompt << endl;

        // Display A, B, and C automatically
        for (int i = 0; i < choices.size(); i++)
        {
            cout << char('A' + i) << ". " << choices[i] << endl;
        }
    }

    // Check whether the user's answer is correct
    bool checkAnswer(char answer)
    {
        return toupper(answer) == correctAnswer;
    }

    // Return the correct answer
    char getCorrectAnswer()
    {
        return correctAnswer;
    }
};

// Manages the entire quiz

class Quiz
{
private:
    vector<Question> questions;
    int totalQuestions;
    int score;

public:
    // Receive the questions vector
    Quiz(const vector<Question>& q)
    {
        questions = q;
        totalQuestions = questions.size();
        score = 0;
    }

    // Start asking questions and calculate the final score
    void start()
    {
        cout << "=== Quiz App ===\n\n";

        for (int i = 0; i < totalQuestions; i++)
        {
            // Display the current question
            questions[i].displayQuestion(i + 1);

            char answer;

            // Get and validate the user's answer
            cout << "Your answer: ";
            cin >> answer;
            answer = toupper(answer);

            while (answer != 'A' && answer != 'B' && answer != 'C')
            {
                cout << "Invalid answer. Enter A, B, or C: ";
                cin >> answer;
                answer = toupper(answer);
            }

            // Check the answer and update the score
            if (questions[i].checkAnswer(answer))
            {
                cout << "----------------------\n";
                cout << "Correct!" << endl;
                score++;
            }
            else
            {
                cout << "----------------------\n";
                cout << "Wrong! Correct answer: "
                    << questions[i].getCorrectAnswer() << endl;
            }

            cout << endl;
        }

        // Display the final score
        cout << "=== Quiz Complete ===\n";
        cout << "----------------------\n";
        cout << "\nScore: " << score << " / " << totalQuestions << endl;

        if (score > totalQuestions / 2)
        {
            cout << "\nCONGRATS.....YOU HAVE SUCCEEDED\n";
        }
        else
        {
            cout << "YOU HAVE FAILED";
        }
    }
};

int main()
{
    // Create the questions vector
    vector<Question> questions =
    {
        Question
        (
            "What does OOP stand for?",
            "Object Oriented Programming",
            "Only One Program",
            "Open Output Protocol",
            'A'
        ),

        Question
        (
            "Which keyword defines a class in C++?",
            "function",
            "class",
            "struct only",
            'B'
        )
    };

    // Create the quiz object and start the quiz
    Quiz quiz(questions);
    quiz.start();

    return 0;
}
