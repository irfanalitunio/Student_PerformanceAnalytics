#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>

using namespace std;

const int MAX_STUDENTS = 100;
const int SUBJECTS = 3;

// Enumeration: a named set of possible grade categories
enum Grade { A_GRADE, B_GRADE, C_GRADE, D_GRADE, F_GRADE };

// Structure: groups student data into one record
struct Student {
    int id;
    string name;
    string department;
    double marks[SUBJECTS];
};

Student students[MAX_STUDENTS]; // Array of structures
int studentCount = 0;
const string subjectNames[SUBJECTS] = {"Programming", "Math", "English"};

// Forward declarations
int readInt(const string &prompt, int minValue, int maxValue);
double readMarks(const string &prompt);
void showMenu();
void addStudent();
void displayStudents();
void searchStudent();
void updateMarks();
void deleteStudent();
void showAnalytics();
void showRankings();
void saveToFile();
void loadFromFile();
int findStudentIndex(int id);
double averageOf(const Student &s);
Grade gradeFromAverage(double average);
string gradeName(Grade grade);
double recursiveTotal(const double marks[], int count); // Recursion demonstration
void printStudent(const Student *student);             // Pointer demonstration

// Input helpers: string-based input prevents leftover input problems.
int readInt(const string &prompt, int minValue, int maxValue) {
    while (true) {
        cout << prompt;
        string line;
        getline(cin, line);
        try {
            size_t used = 0;
            int value = stoi(line, &used);
            if (used != line.size()) throw invalid_argument("extra characters");
            if (value >= minValue && value <= maxValue) return value;
            cout << "Please enter a value from " << minValue << " to " << maxValue << ".\n";
        } catch (const exception &) {
            cout << "Invalid input. Please enter a whole number.\n";
        }
    }
}

double readMarks(const string &prompt) {
    while (true) {
        cout << prompt;
        string line;
        getline(cin, line);
        try {
            size_t used = 0;
            double value = stod(line, &used);
            if (used != line.size()) throw invalid_argument("extra characters");
            if (value >= 0 && value <= 100) return value; // Relational operators
            cout << "Marks must be between 0 and 100.\n";
        } catch (const exception &) {
            cout << "Invalid number. Enter marks from 0 to 100.\n";
        }
    }
}


void showMenu() {
    cout << "\n==================================================\n";
    cout << "       STUDENT PERFORMANCE ANALYTICS SYSTEM\n";
    cout << "==================================================\n";
    cout << " 1. Add student record\n";
    cout << " 2. Display all students\n";
    cout << " 3. Search student by ID\n";
    cout << " 4. Update student marks\n";
    cout << " 5. Delete student record\n";
    cout << " 6. Class analytics (average / highest / lowest)\n";
    cout << " 7. Student ranking\n";
    cout << " 8. Save records to file\n";
    cout << " 9. Load records from file\n";
    cout << " 0. Exit\n";
    cout << "--------------------------------------------------\n";
}


int findStudentIndex(int id) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id) return i; // Equality relational operator
    }
    return -1;
}


double recursiveTotal(const double marks[], int count) {
    // Base case: no subjects left
    if (count <= 0) return 0;
    // Recursive case: current mark + total of remaining marks
    return marks[count - 1] + recursiveTotal(marks, count - 1);
}


double averageOf(const Student &s) {
    return recursiveTotal(s.marks, SUBJECTS) / SUBJECTS;
}


Grade gradeFromAverage(double average) {
    if (average >= 90) return A_GRADE;
    else if (average >= 80) return B_GRADE;
    else if (average >= 70) return C_GRADE;
    else if (average >= 60) return D_GRADE;
    else return F_GRADE;
}


string gradeName(Grade grade) {
    switch (grade) {
        case A_GRADE: return "A";
        case B_GRADE: return "B";
        case C_GRADE: return "C";
        case D_GRADE: return "D";
        case F_GRADE: return "F";
        default: return "?";
    }
}


void printStudent(const Student *student) {
    if (student == nullptr) return;
    double average = averageOf(*student);
    cout << left << setw(8) << student->id << setw(24) << student->name
         << setw(16) << student->department << right << fixed << setprecision(1)
         << setw(10) << student->marks[0] << setw(10) << student->marks[1]
         << setw(10) << student->marks[2] << setw(10) << average
         << setw(8) << gradeName(gradeFromAverage(average)) << "\n";
}


void addStudent() {
    if (studentCount >= MAX_STUDENTS) {
        cout << "Storage is full (maximum " << MAX_STUDENTS << " students).\n";
        return;
    }
    Student newStudent;
    newStudent.id = readInt("Enter student ID (1-999999): ", 1, 999999);
    if (findStudentIndex(newStudent.id) != -1) {
        cout << "That ID already exists. Record not added.\n";
        return;
    }
    cout << "Enter full name: ";
    getline(cin, newStudent.name);
    if (newStudent.name.empty()) {
        cout << "Name cannot be empty. Record not added.\n";
        return;
    }
    cout << "Enter department: ";
    getline(cin, newStudent.department);
    if (newStudent.department.empty()) newStudent.department = "Not specified";

    for (int i = 0; i < SUBJECTS; i++) {
        newStudent.marks[i] = readMarks("Enter " + subjectNames[i] + " marks (0-100): ");
    }
    students[studentCount] = newStudent;
    studentCount++;
    cout << "Student record added successfully.\n";
}


void displayStudents() {
    if (studentCount == 0) {
        cout << "No student records available. Add or load records first.\n";
        return;
    }
    cout << "\n" << left << setw(8) << "ID" << setw(24) << "Name" << setw(16) << "Department"
         << right << setw(10) << "Prog" << setw(10) << "Math" << setw(10) << "English"
         << setw(10) << "Average" << setw(8) << "Grade" << "\n";
    cout << string(106, '-') << "\n";
    for (int i = 0; i < studentCount; i++) printStudent(&students[i]);
}


void searchStudent() {
    int id = readInt("Enter student ID to search: ", 1, 999999);
    int index = findStudentIndex(id);
    if (index == -1) cout << "Student not found.\n";
    else {
        cout << "Student found:\n";
        cout << left << setw(8) << "ID" << setw(24) << "Name" << setw(16) << "Department"
             << right << setw(10) << "Prog" << setw(10) << "Math" << setw(10) << "English"
             << setw(10) << "Average" << setw(8) << "Grade" << "\n";
        printStudent(&students[index]);
    }
}


void updateMarks() {
    int id = readInt("Enter student ID to update: ", 1, 999999);
    int index = findStudentIndex(id);
    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }
    cout << "Updating marks for " << students[index].name << " (enter new marks):\n";
    for (int i = 0; i < SUBJECTS; i++) {
        students[index].marks[i] = readMarks("Enter " + subjectNames[i] + " marks (0-100): ");
    }
    cout << "Marks updated successfully.\n";
}


void deleteStudent() {
    int id = readInt("Enter student ID to delete: ", 1, 999999);
    int index = findStudentIndex(id);
    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }
    for (int i = index; i < studentCount - 1; i++) students[i] = students[i + 1];
    studentCount--;
    cout << "Record deleted.\n";
}


void showAnalytics() {
    if (studentCount == 0) {
        cout << "No records to analyze.\n";
        return;
    }
    double totalAverage = 0;
    double highest = averageOf(students[0]);
    double lowest = averageOf(students[0]);
    int highestIndex = 0, lowestIndex = 0;
    for (int i = 0; i < studentCount; i++) {
        double avg = averageOf(students[i]);
        totalAverage += avg;
        if (avg > highest) { highest = avg; highestIndex = i; }
        if (avg < lowest) { lowest = avg; lowestIndex = i; }
    }
    cout << fixed << setprecision(2);
    cout << "\nCLASS ANALYTICS\n";
    cout << "Students recorded: " << studentCount << "\n";
    cout << "Class average: " << totalAverage / studentCount << "\n";
    cout << "Highest performer: " << students[highestIndex].name << " (" << highest << ")\n";
    cout << "Lowest performer: " << students[lowestIndex].name << " (" << lowest << ")\n";
}


void showRankings() {
    if (studentCount == 0) {
        cout << "No records to rank.\n";
        return;
    }
    // Copy records to temporary array and sort by average descending (simple selection sort)
    Student sorted[MAX_STUDENTS];
    for (int i = 0; i < studentCount; i++) sorted[i] = students[i];
    for (int i = 0; i < studentCount - 1; i++) {
        int best = i;
        for (int j = i + 1; j < studentCount; j++) {
            if (averageOf(sorted[j]) > averageOf(sorted[best])) best = j;
        }
        if (best != i) {
            Student temp = sorted[i];
            sorted[i] = sorted[best];
            sorted[best] = temp;
        }
    }
    cout << "\nRANKING (highest average first)\n";
    cout << left << setw(6) << "Rank" << setw(8) << "ID" << setw(24) << "Name"
         << right << setw(12) << "Average" << setw(8) << "Grade\n";
    for (int i = 0; i < studentCount; i++) {
        double avg = averageOf(sorted[i]);
        cout << left << setw(6) << (i + 1) << setw(8) << sorted[i].id << setw(24) << sorted[i].name
             << right << fixed << setprecision(2) << setw(12) << avg
             << setw(8) << gradeName(gradeFromAverage(avg)) << "\n";
    }
}


void saveToFile() {
    ofstream file("students.txt");
    if (!file) {
        cout << "Could not open students.txt for writing.\n";
        return;
    }
    for (int i = 0; i < studentCount; i++) {
        file << students[i].id << '|' << students[i].name << '|' << students[i].department << '|'
             << students[i].marks[0] << '|' << students[i].marks[1] << '|' << students[i].marks[2] << "\n";
    }
    file.close();
    cout << "Saved " << studentCount << " records to students.txt.\n";
}


void loadFromFile() {
    ifstream file("students.txt");
    if (!file) {
        cout << "students.txt not found. Save records first or create the file.\n";
        return;
    }
    Student loaded[MAX_STUDENTS];
    int loadedCount = 0;
    string line;
    while (getline(file, line) && loadedCount < MAX_STUDENTS) {
        stringstream ss(line);
        string idText, name, department, m1Text, m2Text, m3Text;
        if (!getline(ss, idText, '|') || !getline(ss, name, '|') || !getline(ss, department, '|') ||
            !getline(ss, m1Text, '|') || !getline(ss, m2Text, '|') || !getline(ss, m3Text)) continue;
        try {
            Student s;
            s.id = stoi(idText);
            s.name = name;
            s.department = department;
            s.marks[0] = stod(m1Text);
            s.marks[1] = stod(m2Text);
            s.marks[2] = stod(m3Text);
            if (s.id <= 0 || s.id > 999999 || s.name.empty() || s.marks[0] < 0 || s.marks[0] > 100 ||
                s.marks[1] < 0 || s.marks[1] > 100 || s.marks[2] < 0 || s.marks[2] > 100) continue;
            bool duplicate = false;
            for (int j = 0; j < loadedCount; j++) if (loaded[j].id == s.id) duplicate = true;
            if (!duplicate) loaded[loadedCount++] = s;
        } catch (const exception &) {
            // Ignore malformed rows and continue loading valid rows.
        }
    }
    file.close();
    for (int i = 0; i < loadedCount; i++) students[i] = loaded[i];
    studentCount = loadedCount;
    cout << "Loaded " << studentCount << " valid records from students.txt.\n";
}


int main() {
    cout << "Welcome to Student Performance Analytics!\n";
    cout << "Subjects: Programming, Math, English | Marks range: 0-100\n";
    int choice;
    do {
        showMenu();
        choice = readInt("Choose an option: ", 0, 9);
        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateMarks(); break;
            case 5: deleteStudent(); break;
            case 6: showAnalytics(); break;
            case 7: showRankings(); break;
            case 8: saveToFile(); break;
            case 9: loadFromFile(); break;
            case 0: cout << "Thank you for using the system. Goodbye!\n"; break;
            default: cout << "Unknown menu choice.\n";
        }
    } while (choice != 0);
    return 0;
}
