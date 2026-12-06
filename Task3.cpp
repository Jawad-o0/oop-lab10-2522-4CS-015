#include <iostream>
#include <string>
using namespace std;

// MODEL
class Gradebook {
private:
    string courseName;
    string names[10];
    int marks[10];
    int count;

public:
    Gradebook(string course) {
        courseName = course;
        count = 0;
    }

    bool addStudent(string name, int mark) {
        if (count == 10 || mark < 0 || mark > 100) return false;
        names[count] = name;
        marks[count] = mark;
        count++;
        return true;
    }

    string getCourseName() const { return courseName; }
    int getCount() const { return count; }
    string getName(int i) const { return names[i]; }
    int getMarks(int i) const { return marks[i]; }
    int getStarCount(int i) const { return marks[i] / 10; }

    double average() const {
        if (count == 0) return 0;
        int total = 0;
        for (int i = 0; i < count; i++) total += marks[i];
        return static_cast<double>(total) / count;
    }

    int topIndex() const {
        if (count == 0) return -1;
        int top = 0;
        for (int i = 1; i < count; i++) {
            if (marks[i] > marks[top]) top = i;
        }
        return top;
    }

    char getGrade(int i) const {
        if (marks[i] >= 85) return 'A';
        if (marks[i] >= 70) return 'B';
        if (marks[i] >= 50) return 'C';
        return 'F';
    }
};

// VIEW
class ReportView {
public:
    virtual void showReport(const Gradebook& book) = 0;
    virtual ~ReportView() {}
    static void showNoView() { cout << "No view selected" << endl; }
};

// VIEW
class TableView : public ReportView {
public:
    void showReport(const Gradebook& book) override {
        cout << "--- " << book.getCourseName() << " (table) ---" << endl;
        for (int i = 0; i < book.getCount(); i++) {
            cout << book.getName(i) << " : " << book.getMarks(i) << endl;
        }
    }
};

// VIEW
class ChartView : public ReportView {
public:
    void showReport(const Gradebook& book) override {
        cout << "--- " << book.getCourseName() << " (chart, * = 10 marks) ---" << endl;
        for (int i = 0; i < book.getCount(); i++) {
            cout << book.getName(i) << " : ";
            for (int j = 0; j < book.getStarCount(i); j++) cout << "*";
            cout << endl;
        }
    }
};

// VIEW
class SummaryView : public ReportView {
public:
    void showReport(const Gradebook& book) override {
        cout << "--- " << book.getCourseName() << " (summary) ---" << endl;
        cout << "Students: " << book.getCount() << endl;
        cout << "Average : " << book.average() << endl;
        int top = book.topIndex();
        if (top != -1) cout << "Top : " << book.getName(top) << endl;
    }
};

// VIEW
class GradeView : public ReportView {
public:
    void showReport(const Gradebook& book) override {
        cout << "--- " << book.getCourseName() << " (grades) ---" << endl;
        for (int i = 0; i < book.getCount(); i++) {
            cout << book.getName(i) << " : " << book.getGrade(i) << endl;
        }
    }
};

// CONTROLLER
class ReportController {
private:
    Gradebook& model;
    ReportView* view;

public:
    ReportController(Gradebook& book) : model(book), view(nullptr) {}

    void setView(ReportView* newView) { view = newView; }

    void show() {
        if (view == nullptr) ReportView::showNoView();
        else view->showReport(model);
    }
};

int main() {
    Gradebook model("OOP");
    model.addStudent("Ali", 78);
    model.addStudent("Sara", 91);
    model.addStudent("Omar", 55);
    model.addStudent("Hina", 66);

    TableView table;
    ChartView chart;
    SummaryView summary;
    GradeView grades;
    ReportView* views[3] = {&table, &chart, &summary};

    ReportController controller(model);
    controller.show();
    for (int i = 0; i < 3; i++) {
        controller.setView(views[i]);
        controller.show();
    }
    controller.setView(&grades);
    controller.show();
    return 0;
}

/*
Check your understanding
1. I changed 0 lines in Gradebook and 0 lines in ReportController. The grade rule is already in Gradebook, so I only added GradeView and connected it in main.
2. The line view->showReport(model) uses late binding. showReport must be virtual so the correct View's version runs.
3. The letter-grade rule belongs in Gradebook because it is a rule about marks. GradeView only prints the result.
*/
