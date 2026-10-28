#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Represents one question in the quiz

class Question
{
private:
    string prompt;
    string choices[3];
    char correctAnswer;

public:
    // Initialize the question and its choices
    Question(string p, string c1, string c2, string c3, char answer)
    {
        prompt = p;
        choices[0] = c1;
        choices[1] = c2;
        choices[2] = c3;

        // Store the correct answer as an uppercase letter
        correctAnswer = toupper(answer);
    }

    // Display the question and its choices
    void displayQuestion(int number)
    {
        cout << "Q" << number << ": " << prompt << endl;

        // Display A, B, and C automatically
        for (int i = 0; i < 3; i++)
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
    Question* questions;
    int totalQuestions;
    int score;

public:
    // Receive the question array and its size
    Quiz(Question q[], int total)
    {
        questions = q;
        totalQuestions = total;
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
                cout << "Correct!" << endl;
                score++;
            }
            else
            {
                cout << "Wrong! Correct answer: "
                    << questions[i].getCorrectAnswer() << endl;
            }

            cout << endl;
        }

        // Display the final score
        cout << "=== Quiz Complete ===\n";
        cout << "Score: " << score << " / " << totalQuestions << endl;
    }
};

int main()
{
    // Create the questions
    Question questions[] =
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

    // Calculate the number of questions automatically
    int total = sizeof(questions) / sizeof(questions[0]);

    // Create the quiz object and start the quiz
    Quiz quiz(questions, total);
    quiz.start();

    return 0;
}