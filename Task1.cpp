#include <iostream>
#include <string>
using namespace std;

// MODEL
class BankAccount {
private:
    string owner;
    double balance;

public:
    BankAccount(string name) {
        owner = name;
        balance = 0;
    }

    bool deposit(double amount) {
        if (amount <= 0) return false;
        balance += amount;
        return true;
    }

    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        return true;
    }

    string getOwner() const { return owner; }
    double getBalance() const { return balance; }
};

// VIEW
class AccountView {
public:
    int showMenu() {
        int choice;
        cout << "1.Deposit 2.Withdraw 3.Balance 0.Exit\nChoice: ";
        cin >> choice;
        return choice;
    }

    double askAmount() {
        double amount;
        cout << "Amount: ";
        cin >> amount;
        return amount;
    }

    void showBalance(string owner, double balance) {
        cout << owner << " has Rs. " << balance << endl;
    }

    void showMessage(string message) {
        cout << message << endl;
    }

    void showMessage(string message, double amount) {
        cout << message << amount << endl;
    }
};

// CONTROLLER
class AccountController {
private:
    BankAccount& model;
    AccountView& view;

public:
    AccountController(BankAccount& account, AccountView& accountView)
        : model(account), view(accountView) {}

    void run() {
        int choice = -1;
        while (choice != 0) {
            choice = view.showMenu();

            if (choice == 1) {
                double amount = view.askAmount();
                if (model.deposit(amount))
                    view.showMessage("Deposited Rs. ", amount);
                else
                    view.showMessage("Invalid amount");
            } else if (choice == 2) {
                double amount = view.askAmount();
                if (model.withdraw(amount))
                    view.showMessage("Withdrew Rs. ", amount);
                else
                    view.showMessage("Invalid amount or not enough balance");
            } else if (choice == 3) {
                view.showBalance(model.getOwner(), model.getBalance());
            }
        }
        view.showMessage("Goodbye");
    }
};

int main() {
    BankAccount model("Abdul Latif");
    AccountView view;
    AccountController controller(model, view);
    controller.run();
    return 0;
}

/*
Check your understanding
1. The rules are in BankAccount. This keeps the balance correct no matter which View uses it.
2. I would change AccountView for the dollar display. The account's balance and deposit or withdrawal rules stay the same.
3. BankAccount should not print because a mobile app could use the same account rules with a different screen.
*/
