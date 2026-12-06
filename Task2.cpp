#include <iostream>
#include <string>
using namespace std;

// MODEL
class Task {
private:
    string title;
    bool done;

public:
    Task() {
        title = "";
        done = false;
    }

    Task(string taskTitle) {
        title = taskTitle;
        done = false;
    }

    void markDone() { done = true; }
    string getTitle() const { return title; }
    bool isDone() const { return done; }
};

// MODEL
class TodoList {
private:
    Task tasks[10];
    int count;

public:
    TodoList() { count = 0; }

    bool add(string title) {
        if (count == 10) return false;
        tasks[count] = Task(title);
        count++;
        return true;
    }

    bool markDone(int number) {
        if (number < 1 || number > count) return false;
        tasks[number - 1].markDone();
        return true;
    }

    int getCount() const { return count; }

    int countDone() const {
        int total = 0;
        for (int i = 0; i < count; i++) {
            if (tasks[i].isDone()) total++;
        }
        return total;
    }

    const Task& getTask(int i) const { return tasks[i]; }
};

// VIEW
class TodoView {
public:
    int showMenu() {
        int choice;
        cout << "1.Add 2.Done 3.Show 0.Exit\nChoice: ";
        cin >> choice;
        return choice;
    }

    string askTitle() {
        string title;
        cout << "Task: ";
        getline(cin >> ws, title);
        return title;
    }

    int askNumber() {
        int number;
        cout << "Task number: ";
        cin >> number;
        return number;
    }

    void showTasks(const TodoList& list) {
        for (int i = 0; i < list.getCount(); i++) {
            cout << i + 1 << ". [";
            if (list.getTask(i).isDone()) cout << "x";
            else cout << " ";
            cout << "] " << list.getTask(i).getTitle() << endl;
        }
        cout << "Done: " << list.countDone() << "/" << list.getCount() << endl;
    }

    void showMessage(string message) { cout << message << endl; }
};

// CONTROLLER
class TodoController {
private:
    TodoList& model;
    TodoView& view;

public:
    TodoController(TodoList& list, TodoView& todoView)
        : model(list), view(todoView) {}

    void run() {
        int choice = -1;
        while (choice != 0) {
            choice = view.showMenu();

            if (choice == 1) {
                if (model.add(view.askTitle())) view.showMessage("Added");
                else view.showMessage("List is full");
            } else if (choice == 2) {
                if (model.markDone(view.askNumber())) view.showMessage("Marked as done");
                else view.showMessage("No such task");
            } else if (choice == 3) {
                view.showTasks(model);
            }
        }
    }
};

int main() {
    TodoList model;
    TodoView view;
    TodoController controller(model, view);
    controller.run();
    return 0;
}

/*
Check your understanding
1. TodoList owns its Task array, so that is composition. TodoController only uses the TodoList made in main, so that is association.
2. const means showTasks cannot change the list through that reference. A View should only read and display it.
3. With TodoList model instead of TodoList& model, the controller changes a copy. The original list in main stays empty, even if the controller's own View appears to work.
*/
