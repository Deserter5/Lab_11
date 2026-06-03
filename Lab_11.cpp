#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <set>
#include <map>

class Student {
public:
    std::string firstName;
    std::string lastName;
    std::string studentId;
    double averageGrade;
    std::string groupNumber;

    Student(std::string fName, std::string lName, std::string id, double avg, std::string group) {
        firstName = fName;
        lastName = lName;
        studentId = id;
        averageGrade = avg;
        groupNumber = group;
    }

    void print() const {
        std::cout << studentId << " " << firstName << " " << lastName << " " << averageGrade << std::endl;
    }
};

class Subject {
public:
    std::string name;
    int hours;

    Subject(std::string n, int h) {
        name = n;
        hours = h;
    }

    void print() const {
        std::cout << name << " " << hours << std::endl;
    }
};

class Group {
public:
    std::string number;
    std::string faculty;

    Group(std::string n, std::string f) {
        number = n;
        faculty = f;
    }

    bool operator<(const Group& other) const {
        return number < other.number;
    }

    void print() const {
        std::cout << number << " " << faculty << std::endl;
    }
};

class GradeBook {
public:
    std::map<std::string, std::map<std::string, int>> grades;

    void addGrade(std::string studentId, std::string subject, int grade) {
        grades[studentId][subject] = grade;
    }

    void removeGrade(std::string studentId, std::string subject) {
        grades[studentId].erase(subject);
    }

    void printGrades(std::string studentId) {
        for (auto it = grades[studentId].begin(); it != grades[studentId].end(); ++it) {
            std::cout << it->first << " " << it->second << std::endl;
        }
    }
};

class University {
public:
    std::vector<Student> students;
    std::list<Subject> subjects;
    std::set<Group> groups;
    GradeBook gradeBook;

    void addStudent(const Student& student) {
        students.push_back(student);
    }

    void removeStudent(std::string studentId) {
        for (auto it = students.begin(); it != students.end(); ++it) {
            if (it->studentId == studentId) {
                students.erase(it);
                break;
            }
        }
    }

    void addSubject(const Subject& subject) {
        subjects.push_back(subject);
    }

    void removeSubject(std::string subjectName) {
        for (auto it = subjects.begin(); it != subjects.end(); ++it) {
            if (it->name == subjectName) {
                subjects.erase(it);
                break;
            }
        }
    }

    void addGroup(const Group& group) {
        groups.insert(group);
    }

    void addGrade(std::string studentId, std::string subject, int grade) {
        gradeBook.addGrade(studentId, subject, grade);
    }

    void printStudents() {
        std::cout << "\nStudents:\n";
        for (auto it = students.begin(); it != students.end(); ++it) {
            it->print();
        }
    }

    void printSubjects() {
        std::cout << "\nSubjects:\n";
        for (auto it = subjects.begin(); it != subjects.end(); ++it) {
            it->print();
        }
    }

    void printGroups() {
        std::cout << "\nGroups:\n";
        for (auto it = groups.begin(); it != groups.end(); ++it) {
            it->print();
        }
    }

    void printStudentGrades(std::string studentId) {
        gradeBook.printGrades(studentId);
    }

    void printStudentInfo(std::string studentId) {
        std::cout << "\nInfo for " << studentId << ":\n";
        for (auto it = students.begin(); it != students.end(); ++it) {
            if (it->studentId == studentId) {
                it->print();
                std::cout << it->groupNumber << std::endl;
                printStudentGrades(studentId);
                break;
            }
        }
    }
};

int main() {
    University uni;

    Group g1("IP-11", "FIOT");
    Group g2("IK-11", "FIOT");
    Group g3("IT-11", "FIOT");
    uni.addGroup(g1);
    uni.addGroup(g2);
    uni.addGroup(g3);

    Subject s1("Math", 120);
    Subject s2("Programming", 150);
    Subject s3("Physics", 100);
    Subject s4("Databases", 90);
    uni.addSubject(s1);
    uni.addSubject(s2);
    uni.addSubject(s3);
    uni.addSubject(s4);

    Student st1("Ivan", "Ivanov", "KV101", 90.5, "IP-11");
    Student st2("Petro", "Petrov", "KV102", 85.0, "IK-11");
    Student st3("Anna", "Ivanova", "KV103", 92.0, "IT-11");
    Student st4("Maria", "Petrenko", "KV104", 88.5, "IP-11");
    Student st5("Oleksandr", "Koval", "KV105", 75.0, "IK-11");
    Student st6("Dmytro", "Sydorenko", "KV106", 95.0, "IT-11");
    Student st7("Olena", "Klym", "KV107", 82.0, "IP-11");
    Student st8("Taras", "Shevchenko", "KV108", 99.0, "IK-11");
    Student st9("Yuliia", "Tkachenko", "KV109", 91.5, "IT-11");
    Student st10("Maksym", "Boyko", "KV110", 87.5, "IP-11");

    uni.addStudent(st1);
    uni.addStudent(st2);
    uni.addStudent(st3);
    uni.addStudent(st4);
    uni.addStudent(st5);
    uni.addStudent(st6);
    uni.addStudent(st7);
    uni.addStudent(st8);
    uni.addStudent(st9);
    uni.addStudent(st10);

    uni.addGrade("KV101", "Math", 95);
    uni.addGrade("KV101", "Programming", 100);
    uni.addGrade("KV102", "Math", 80);
    uni.addGrade("KV103", "Physics", 90);
    uni.addGrade("KV104", "Databases", 85);
    uni.addGrade("KV105", "Programming", 70);
    uni.addGrade("KV106", "Math", 98);
    uni.addGrade("KV107", "Physics", 82);
    uni.addGrade("KV108", "Databases", 100);
    uni.addGrade("KV109", "Programming", 92);
    uni.addGrade("KV110", "Math", 88);

    uni.printStudents();
    uni.printSubjects();
    uni.printGroups();

    uni.printStudentInfo("KV101");
    uni.printStudentInfo("KV108");

    return 0;
}