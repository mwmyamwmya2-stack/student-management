#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Student { // كلاس الطالب: بيشيل رقم الطالب واسمه ودرجته والكورسات بتاعته
private:
    int id;                    // رقم الطالب
    string name;               // اسم الطالب
    int grade;                 // درجة الطالب
    vector<string> courses;    // الكورسات اللي الطالب مسجل فيها

public:
    //constructor
    // الكونستركتور: بياخد الـ ID والاسم والدرجة ويخزنهم في متغيرات الكلاس
    Student(int id, string name, int grade) {
        this->id = id;
        this->name = name;
        this->grade = grade;
    }

    // فانكشن بترجع رقم الطالب
    int getId() { return id; }
    // فانكشن بترجع اسم الطالب
    string getName() { return name; }
    // فانكشن بترجع درجة الطالب
    int getGrade() { return grade; }

    // بضيف كورس جديد للطالب في آخر الليستة
    void addCourse(string course) {
        courses.push_back(course);
    }

    // بتمسح كورس من عند الطالب: بتدور عليه في الليستة وتشيله
    void deleteCourse(string course) {
        // لوب بيلف على كل الكورسات
        for (int i = 0; i < courses.size(); i++) {
            // لو لقينا الكورس، بنمسحه من الليستة ونخرج من الفانكشن
            if (courses[i] == course) {
                courses.erase(courses.begin() + i);
                cout << "Course deleted successfully\n";
                return;
            }
        }
        // لو اللفة خلصت والكورس مش موجود
        cout << "Course not found\n";
    }

    // بتطبع بيانات الطالب كلها: الـ ID والاسم والدرجة والكورسات
    void display() {
        cout << "ID: " << id << ", Name: " << name << ", Grade: " << grade << "\nCourses: ";
        // لو مفيش كورسات بنكتب None
        if (courses.empty()) {
            cout << "None";
        }
        else {
            // غير كدا بنطبع كل الكورسات ورا بعض
            for (int i = 0; i < courses.size(); i++) {
                cout << courses[i] << " ";
            }
        }
        cout << "\n";
    }
};

class StudentManager { // كلاس المدير: بيدير كل الطلبة وبيشيلهم في فيكتور
private:
    vector<Student> students;   // ليستة كل الطلبة

public:
    // اختيار 1: إضافة طالب جديد
    void addStudent() {
        int id, grade;
        string name;
        cout << "Enter ID: ";
        cin >> id;
        cout << "Enter Name: ";
        cin.ignore();   // بنشيل الـ Enter اللي فضل من cin >> id عشان getline تشتغل صح
        getline(cin, name);
        cout << "Enter Grade: ";
        cin >> grade;

        // بنكريت طالب جديد ونحطه في الليستة
        students.push_back(Student(id, name, grade));
        cout << "Student added successfully\n";
    }

    // اختيار 2: مسح طالب بالـ ID
    void deleteStudent() {
        int id;
        cout << "Enter ID of student to delete: ";
        cin >> id;

        // بندور على الطالب في الليستة
        for (int i = 0; i < students.size(); i++) {
            // لو لقيناه بنمسحه من الفيكتور
            if (students[i].getId() == id) {
                students.erase(students.begin() + i);
                cout << "Student deleted successfully\n";
                return;
            }
        }
        cout << "Student not found!\n";
    }

    // اختيار 3: إضافة كورس لطالب معين
    void addCourseToStudent() {
        int id;
        cout << "Enter student ID: ";
        cin >> id;
        cin.ignore();   // بنشيل الـ Enter اللي فضل من cin >> id عشان getline تقرا اسم الكورس

        // بندور على الطالب بالـ ID
        for (int i = 0; i < students.size(); i++) {
            if (students[i].getId() == id) {
                string course;
                cout << "Enter course name: ";
                getline(cin, course);
                // بنضيف الكورس للطالب
                students[i].addCourse(course);
                cout << "Course added successfully\n";
                return;
            }
        }
        cout << "Student not found\n";
    }

    // اختيار 4: مسح كورس من طالب معين
    void deleteCourseFromStudent() {
        int id;
        cout << "Enter student ID: ";
        cin >> id;
        cin.ignore();   // نفس الحكاية: بنشيل الـ Enter قبل getline

        // بندور على الطالب بالـ ID
        for (int i = 0; i < students.size(); i++) {
            if (students[i].getId() == id) {
                string course;
                cout << "Enter course name: ";
                getline(cin, course);
                // بنمسح الكورس من عند الطالب
                students[i].deleteCourse(course);
                return;
            }
        }
        cout << "Student not found\n";
    }

    // اختيار 5: عرض كل الطلبة
    void displayAllStudents() {
        // لو مفيش طلبة خالص
        if (students.empty()) {
            cout << "No students available.\n";
            return;
        }

        cout << "\n--- List of Students ---\n";
        // لوب بتطبع بيانات كل طالب
        for (int i = 0; i < students.size(); i++) {
            students[i].display();
        }
    }
};

// فانكشن المنيو: بتعرض الاختيارات وتنفذ اللي المستخدم يختاره
void menu() {
    StudentManager manager;   // الكائن اللي بيدير كل الطلبة
    int choice;
    // do while عشان المنيو تفضل تلف لحد ما المستخدم يختار 6
    do {
        cout << "\n===== Student Management System =====\n";
        cout << "1. Add Student\n";
        cout << "2. Delete Student\n";
        cout << "3. Add Course to Student\n";
        cout << "4. Delete Course from Student\n";
        cout << "5. Display All Students\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        // switch بتنفذ الاختيار اللي المستخدم كتبه
        switch (choice) {
        case 1: manager.addStudent(); break;
        case 2: manager.deleteStudent(); break;
        case 3: manager.addCourseToStudent(); break;
        case 4: manager.deleteCourseFromStudent(); break;
        case 5: manager.displayAllStudents(); break;
        case 6: cout << "Goodbye\n"; break;
        default: cout << "Invalid choice\n";   // أي رقم غير 1-6
        }
    } while (choice != 6);
}

// main() never appeared on screen in the video (screen share stopped before it).
// Reconstructed in the instructor's standard pattern used in her other projects.
int main() {
    menu();   // بنشغل المنيو
    return 0;
}
