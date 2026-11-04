#include <iostream>
#include <string>
#include <unordered_map>
#include <limits>

using namespace std;


// =====================================================
//                    ACCOUNT CLASS
// =====================================================
// Stores account information and handles bank operations.
// Each user has their own Account object.

class Account
{
private:
    string owner;
    double balance;

public:

    // Constructor: Initializes the account
    Account(string name, double initialBalance)
    {
        owner = name;
        balance = initialBalance;
    }

    // Adds money to the account
    void deposit(double amount)
    {
        if (amount <= 0)
        {
            cout << "Amount must be positive!\n";
            return;
        }

        balance += amount;

        cout << "Deposit successful!\n";
        cout << "New balance: " << balance << " EGP\n";
    }

    // Removes money from the account
    void withdraw(double amount)
    {
        if (amount <= 0)
        {
            cout << "Amount must be positive!\n";
            return;
        }

        if (amount > balance)
        {
            cout << "Insufficient balance!\n";
            return;
        }

        balance -= amount;

        cout << "Withdrawal successful!\n";
        cout << "New balance: " << balance << " EGP\n";
    }

    // Displays the current account balance
    void checkBalance() const
    {
        cout << "Current balance: " << balance << " EGP\n";
    }
};


// =====================================================
//                     USER CLASS
// =====================================================
// Stores login information and the user's account.

class User
{
private:
    string username;
    string password;
    Account account;

public:

    // Constructor: Creates a user and initializes their account
    User(string name, string pass)
        : username(name), password(pass), account(name, 0)
    {
    }

    // Returns the username
    string getUsername() const
    {
        return username;
    }

    // Checks whether the entered login information is correct
    bool checkCredentials(string name, string pass) const
    {
        return username == name && password == pass;
    }

    // Calls the account's deposit function
    void deposit(double amount)
    {
        account.deposit(amount);
    }

    // Calls the account's withdraw function
    void withdraw(double amount)
    {
        account.withdraw(amount);
    }

    // Calls the account's balance inquiry function
    void checkBalance() const
    {
        account.checkBalance();
    }
};


// =====================================================
//                     BANK CLASS
// =====================================================
// Manages all registered users.
// Handles registration, login, and bank services.

class Bank
{
private:

    // Username is the key, and User object is the value.
    // This allows fast username lookups using hashing.
    unordered_map<string, User> users;


    // -------------------------------------------------
    //                 GET MENU CHOICE
    // -------------------------------------------------
    // Makes sure the user enters a valid integer.

    int getChoice()
    {
        int choice;

        while (!(cin >> choice))
        {
            cout << "Please enter a valid number: ";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        return choice;
    }


    // -------------------------------------------------
    //                    GET AMOUNT
    // -------------------------------------------------
    // Reads an amount and checks whether it is numeric.

    bool getAmount(double& amount)
    {
        if (!(cin >> amount))
        {
            cout << "Invalid amount!\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            return false;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        return true;
    }


    // -------------------------------------------------
    //                 REGISTER USER
    // -------------------------------------------------
    // Creates a new user after validating their details.

    void registerUser()
    {
        string name, pass;

        cout << "\n=== Registration ===\n";

        // Get username
        cout << "Enter username : ";
        getline(cin, name);

        // Validate username length
        if (name.empty())
        {
            cout << "Enter a valid username !\n";
            return;
        }

        // Check whether the username already exists
        if (users.find(name) != users.end())
        {
            cout << "Username already exists!\n";
            return;
        }

        // Get password
        cout << "Enter password (1-8 characters): ";
        getline(cin, pass);

        // Validate password length
        if (pass.empty() || pass.length() > 8)
        {
            cout << "Password must be between 1 and 8 characters!\n";
            return;
        }

        // Add the new user to the unordered_map
        users.emplace(name, User(name, pass));

        cout << "Registration successful!\n";
    }


    // -------------------------------------------------
    //                 BANK SERVICES
    // -------------------------------------------------
    // Gives the logged-in user access to their account.

    void bankServices(User& user)
    {
        int choice = 0;
        double amount;

        while (choice != 4)
        {
            cout << "\n=== Bank Services ===\n";
            cout << "Welcome, " << user.getUsername() << "!\n";

            cout << "1. Deposit\n";
            cout << "2. Withdraw\n";
            cout << "3. Check Balance\n";
            cout << "4. Logout\n";

            cout << "Choose an option: ";
            choice = getChoice();

            switch (choice)
            {
            case 1:
                cout << "Enter amount to deposit: ";

                if (getAmount(amount))
                    user.deposit(amount);

                break;

            case 2:
                cout << "Enter amount to withdraw: ";

                if (getAmount(amount))
                    user.withdraw(amount);

                break;

            case 3:
                user.checkBalance();
                break;

            case 4:
                cout << "Logged out successfully!\n";
                break;

            default:
                cout << "Invalid choice!\n";
            }
        }
    }


    // -------------------------------------------------
    //                    LOGIN USER
    // -------------------------------------------------
    // Checks the username and password before allowing
    // access to the bank services.

    void loginUser()
    {
        string name, pass;

        cout << "\n=== Login ===\n";

        cout << "Enter username: ";
        getline(cin, name);

        cout << "Enter password: ";
        getline(cin, pass);

        // Search for the username in the unordered_map
        auto it = users.find(name);

        // Check whether the user exists and the password matches
        if (it == users.end() || !it->second.checkCredentials(name, pass))
        {
            cout << "Incorrect username or password!\n";
            return;
        }

        cout << "Login successful!\n";

        // Access the User object stored in the map
        bankServices(it->second);
    }


public:

    // -------------------------------------------------
    //                  MAIN BANK MENU
    // -------------------------------------------------
    // Controls the entire program.

    void run()
    {
        int choice = 0;

        while (choice != 3)
        {
            cout << "\n====== Bank System ======\n";
            cout << "1. Register\n";
            cout << "2. Login\n";
            cout << "3. Exit\n";

            cout << "Choose an option: ";
            choice = getChoice();

            switch (choice)
            {
            case 1:
                registerUser();
                break;

            case 2:
                loginUser();
                break;

            case 3:
                cout << "Thank you for using our Bank System!\n";
                break;

            default:
                cout << "Invalid choice!\n";
            }
        }
    }
};


// =====================================================
//                       MAIN
// =====================================================
// Creates the Bank object and starts the program.

int main()
{
    Bank bank;

    bank.run();

    return 0;
}
