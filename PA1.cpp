
/*
Name: Sandra Lovino
Course: (CS340)
Project: PA1 - University Grade Manager
Date: January 28, 2026

 Project Summary
This program manages students, courses, and grades for a university system.
It loads input data from:
  student-2.dat (student information)
  course-2.dat  (course information)
  grade.dat     (student grades)

The program then provides a menu-driven interface that allows the user to:
add or modify grades, remove grades, generate student grade reports,
generate course grade reports, list all students, and display all courses.

 Data Structure Discussion 
This program uses hash-based containers (unordered_map) to efficiently store
and access student, course, and grade information. These structures were chosen
because the program frequently performs searches by student ID and course number.

1) Students:
   unordered_map<string, Student> students;
   Key: Student ID (string)
   Value: Student struct containing first name, last name, phone number, and ID.
   Reason: Allows fast lookup to validate whether a student ID exists.

2) Courses:
   unordered_map<string, Course> courses;
   Key: Course number (string)
   Value: Course struct containing course number and course name.
   Reason: Allows fast lookup to validate whether a course number exists.

3) Grades:
   unordered_map<string, unordered_map<string, char>> grades;
   Outer Key: Student ID
   Inner Key: Course number
   Value: Letter grade (A, B, C, D, F, I)
   Reason: Each student may have multiple grades, one per course. The nested map
   structure makes it easy to add, update, remove, and retrieve grades for a
   specific student-course combination.

Time Complexity (average case for unordered_map):
Check student existence: O(1)
Check course existence: O(1)
 Add or modify a grade: O(1)
Remove a grade: O(1)

Generating reports requires iterating over grade records, which is O(G),
where G is the number of grade entries. Sorting report output uses vectors
and has a time complexity of O(R log R), where R is the number of rows displayed.

 AI Usage / What I Learned
I used an AI tool (ChatGPT) as a learning aid to help understand program design,
data structure selection, and debugging strategies. Through this process, I
learned why unordered_map is effective for fast key-based lookups, how nested
maps can represent relationships between students and courses, and how file
input issues are often related to incorrect filenames or working directories.
All final coding, testing, and debugging decisions were completed by me.

 Function Summary 
loadStudents("student-2.dat"):
  Reads student records from the student data file and stores them in the
  students map.

loadCourses("course-2.dat":
  Reads course records from the course data file and stores them in the
  courses map.

loadGrades("grade.dat"):
  Reads grade records from the grade data file and stores them in the
  nested grades map.

addOrChangeGrade():
  Prompts the user for a student ID, course number, and grade. Validates
  input and adds or updates the grade accordingly.

removeGrade():
  Prompts the user for a student ID and course number and removes the
  corresponding grade if it exists.

studentReport():
  Displays a grade report for a specific student, or for all students
  if '*' is entered.

courseReport():
  Displays a grade report for a specific course, or for all courses
  if '*' is entered.

listStudents():
  Displays a table listing all students.

listCourses():
  Displays a table listing all courses.
*/





#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <cctype>
using namespace std;

struct Student {
    string id, first, last, phone;
};

struct Course {
    string number, name;
};

unordered_map<string, Student> students;
unordered_map<string, Course> courses;
unordered_map<string, unordered_map<string, char>> grades;

static string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

static vector<string> splitLoose(string line) {
    
    for (char &ch : line) {
        if (ch == ',' || ch == '\t') ch = ' ';
    }
    istringstream iss(line);
    vector<string> tokens;
    string t;
    while (iss >> t) tokens.push_back(t);
    return tokens;
}

static bool isAllDigits(const string& s) {
    if (s.empty()) return false;
    for (char c : s)
        if (!isdigit((unsigned char)c)) return false;
    return true;
}

static bool validGrade(char g) {
    g = (char)toupper((unsigned char)g);
    return (g=='A'||g=='B'||g=='C'||g=='D'||g=='F'||g=='I');
}


void loadStudents(const string& filename) {
    ifstream fin(filename);
    if (!fin) {
        cout << "Could not open " << filename << "\n";
        return;
    }

    string line;
    while (getline(fin, line)) {
        line = trim(line);
        if (line.empty()) continue;

        auto tok = splitLoose(line);
        if (tok.size() < 4) continue;

        Student s;

        
        int idIndex = -1;
        for (int i = 0; i < (int)tok.size(); i++) {
            if (isAllDigits(tok[i])) { idIndex = i; break; }
        }

        if (idIndex == 0) {
            
            s.id = tok[0];
            s.first = tok[1];
            s.last = tok[2];
            s.phone = tok[3];
        } else if (idIndex == 2) {
            
            s.first = tok[0];
            s.last  = tok[1];
            s.id    = tok[2];
            s.phone = tok[3];
        } else if (idIndex == -1) {
            
            s.id = tok[0];
            s.first = tok[1];
            s.last = tok[2];
            s.phone = tok[3];
        } else {
            
            s.id = tok[idIndex];
            vector<string> others;
            for (int i = 0; i < (int)tok.size(); i++)
                if (i != idIndex) others.push_back(tok[i]);
            if (others.size() < 3) continue;
            s.first = others[0];
            s.last  = others[1];
            s.phone = others[2];
        }

        students[s.id] = s;
    }

    fin.close();
}

void loadCourses(const string& filename) {
    ifstream fin(filename);
    if (!fin) {
        cout << "Could not open " << filename << "\n";
        return;
    }

    string line;
    while (getline(fin, line)) {
        line = trim(line);
        if (line.empty()) continue;

        auto tok = splitLoose(line);
        if (tok.size() < 2) continue;

        Course c;
        c.number = tok[0];

        
        c.name = "";
        for (size_t i = 1; i < tok.size(); i++) {
            if (i > 1) c.name += " ";
            c.name += tok[i];
        }

        courses[c.number] = c;
    }

    fin.close();
}

void loadGrades(const string& filename) {
    ifstream fin(filename);
    if (!fin) {
        cout << "Could not open " << filename << "\n";
        return;
    }

    string line;
    while (getline(fin, line)) {
        line = trim(line);
        if (line.empty()) continue;

        auto tok = splitLoose(line);
        if (tok.size() < 3) continue;

        string sid = tok[0];
        string cnum = tok[1];
        char g = (char)toupper((unsigned char)tok[2][0]);

        if (validGrade(g)) {
            grades[sid][cnum] = g;
        }
    }

    fin.close();
}


void printGradeHeader() {
    cout << left
         << setw(12) << "First"
         << setw(12) << "Last"
         << setw(10) << "ID"
         << setw(22) << "CourseName"
         << setw(14) << "CourseNum"
         << setw(6)  << "Grade"
         << "\n";
    cout << string(76, '-') << "\n";
}


void addOrChangeGrade() {
    string sid, cnum;
    char g;

    cout << "Enter student ID: ";
    cin >> sid;

    if (students.find(sid) == students.end()) {
        cout << "Student ID does not exist.\n";
        return;
    }

    cout << "Enter course number: ";
    cin >> cnum;

    if (courses.find(cnum) == courses.end()) {
        cout << "Course number does not exist.\n";
        return;
    }

    while (true) {
        cout << "Enter grade (A,B,C,D,F,I) or Q to quit: ";
        cin >> g;
        g = (char)toupper((unsigned char)g);

        if (g == 'Q') {
            cout << "Cancelled.\n";
            return;
        }
        if (!validGrade(g)) {
            cout << "Invalid grade. Try again.\n";
            continue;
        }

        bool existed = (grades[sid].find(cnum) != grades[sid].end());
        grades[sid][cnum] = g;

        cout << (existed ? "Grade updated.\n" : "Grade added.\n");
        return;
    }
}


void removeGrade() {
    string sid, cnum;

    cout << "Enter student ID: ";
    cin >> sid;
    cout << "Enter course number: ";
    cin >> cnum;

    if (grades.find(sid) == grades.end() || grades[sid].find(cnum) == grades[sid].end()) {
        cout << "That grade record does not exist.\n";
        return;
    }

    grades[sid].erase(cnum);
    if (grades[sid].empty()) grades.erase(sid);

    cout << "Grade removed.\n";
}


void studentReport() {
    string sid;
    cout << "Enter student ID (* for all): ";
    cin >> sid;

    printGradeHeader();

    struct Row { string first,last,id,cname,cnum; char g; };
    vector<Row> rows;

    if (sid == "*") {
        for (auto &sp : grades) {
            const string& studentId = sp.first;
            if (students.find(studentId) == students.end()) continue;

            for (auto &cp : sp.second) {
                const string& courseNum = cp.first;
                if (courses.find(courseNum) == courses.end()) continue;

                Row r;
                r.id = studentId;
                r.first = students[studentId].first;
                r.last  = students[studentId].last;
                r.cnum  = courseNum;
                r.cname = courses[courseNum].name;
                r.g = cp.second;
                rows.push_back(r);
            }
        }

        sort(rows.begin(), rows.end(), [](const Row& a, const Row& b) {
            if (a.last != b.last) return a.last < b.last;
            if (a.first != b.first) return a.first < b.first;
            return a.cnum < b.cnum;
        });
    } else {
        if (students.find(sid) == students.end()) {
            cout << "Student ID does not exist.\n";
            return;
        }
        if (grades.find(sid) == grades.end() || grades[sid].empty()) {
            cout << "(No grades found for this student.)\n";
            return;
        }

        for (auto &cp : grades[sid]) {
            const string& courseNum = cp.first;
            if (courses.find(courseNum) == courses.end()) continue;

            Row r;
            r.id = sid;
            r.first = students[sid].first;
            r.last  = students[sid].last;
            r.cnum  = courseNum;
            r.cname = courses[courseNum].name;
            r.g = cp.second;
            rows.push_back(r);
        }

        sort(rows.begin(), rows.end(), [](const Row& a, const Row& b) {
            return a.cnum < b.cnum;
        });
    }

    for (auto &r : rows) {
        cout << left
             << setw(12) << r.first
             << setw(12) << r.last
             << setw(10) << r.id
             << setw(22) << r.cname
             << setw(14) << r.cnum
             << setw(6)  << r.g
             << "\n";
    }
}


void courseReport() {
    string cnum;
    cout << "Enter course number (* for all): ";
    cin >> cnum;

    printGradeHeader();

    struct Row { string first,last,id,cname,cnum; char g; };
    vector<Row> rows;

    if (cnum == "*") {
        for (auto &sp : grades) {
            const string& sid = sp.first;
            if (students.find(sid) == students.end()) continue;

            for (auto &cp : sp.second) {
                const string& courseNum = cp.first;
                if (courses.find(courseNum) == courses.end()) continue;

                Row r;
                r.id = sid;
                r.first = students[sid].first;
                r.last  = students[sid].last;
                r.cnum  = courseNum;
                r.cname = courses[courseNum].name;
                r.g = cp.second;
                rows.push_back(r);
            }
        }

        sort(rows.begin(), rows.end(), [](const Row& a, const Row& b) {
            if (a.cnum != b.cnum) return a.cnum < b.cnum;
            if (a.last != b.last) return a.last < b.last;
            return a.first < b.first;
        });
    } else {
        if (courses.find(cnum) == courses.end()) {
            cout << "Course number does not exist.\n";
            return;
        }

        for (auto &sp : grades) {
            const string& sid = sp.first;
            if (students.find(sid) == students.end()) continue;

            auto it = sp.second.find(cnum);
            if (it != sp.second.end()) {
                Row r;
                r.id = sid;
                r.first = students[sid].first;
                r.last  = students[sid].last;
                r.cnum  = cnum;
                r.cname = courses[cnum].name;
                r.g = it->second;
                rows.push_back(r);
            }
        }

        sort(rows.begin(), rows.end(), [](const Row& a, const Row& b) {
            if (a.last != b.last) return a.last < b.last;
            return a.first < b.first;
        });

        if (rows.empty()) {
            cout << "(No grades found for this course.)\n";
            return;
        }
    }

    for (auto &r : rows) {
        cout << left
             << setw(12) << r.first
             << setw(12) << r.last
             << setw(10) << r.id
             << setw(22) << r.cname
             << setw(14) << r.cnum
             << setw(6)  << r.g
             << "\n";
    }
}


void listStudents() {
    vector<Student> list;
    for (auto &p : students) list.push_back(p.second);

    sort(list.begin(), list.end(), [](const Student& a, const Student& b) {
        if (a.last != b.last) return a.last < b.last;
        return a.first < b.first;
    });

    cout << left
         << setw(12) << "First"
         << setw(12) << "Last"
         << setw(10) << "ID"
         << setw(16) << "Phone"
         << "\n";
    cout << string(52, '-') << "\n";

    for (auto &s : list) {
        cout << left
             << setw(12) << s.first
             << setw(12) << s.last
             << setw(10) << s.id
             << setw(16) << s.phone
             << "\n";
    }
}


void listCourses() {
    vector<Course> list;
    for (auto &p : courses) list.push_back(p.second);

    sort(list.begin(), list.end(), [](const Course& a, const Course& b) {
        return a.number < b.number;
    });

    cout << left << setw(14) << "CourseNum" << "CourseName\n";
    cout << string(50, '-') << "\n";
    for (auto &c : list) {
        cout << left << setw(14) << c.number << c.name << "\n";
    }
}

int main() {
    
    loadStudents("student-2.dat");
    loadCourses("course-2.dat");
    loadGrades("grade.dat");  

    
    cout << "Loaded students: " << students.size() << "\n";
    cout << "Loaded courses : " << courses.size() << "\n";
    cout << "Loaded grades  : " << grades.size() << "\n\n";

    int choice;
    do {
        cout << "===== MENU =====\n";
        cout << "1. Add/modify a grade\n";
        cout << "2. Remove a grade\n";
        cout << "3. Student grade report\n";
        cout << "4. Course grade report\n";
        cout << "5. List students\n";
        cout << "6. Display course listing\n";
        cout << "7. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
        case 1: addOrChangeGrade(); break;
        case 2: removeGrade(); break;
        case 3: studentReport(); break;
        case 4: courseReport(); break;
        case 5: listStudents(); break;
        case 6: listCourses(); break;
        case 7: cout << "Goodbye!\n"; break;
        default: cout << "Invalid choice.\n";
        }
        cout << "\n";
    } while (choice != 7);

    return 0;
}
