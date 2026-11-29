
#include <iostream>
#include <string>
using namespace std;

class Student {
private:
    string name;
    int age;
    string phone;

public:
    Student() : name(""), age(0), phone("") {}

    Student(string n, int a, string p)
        : name(n), age(a), phone(p) {
    }

    string getName() const {
        return name;
    }

    int getAge() const {
        return age;
    }

    string getPhone() const {
        return phone;
    }

    void input() {
        cout << "Введіть ПІБ студента: ";
        getline(cin, name);

        cout << "Введіть вік: ";
        cin >> age;
        cin.ignore();

        cout << "Введіть телефон: ";
        getline(cin, phone);
    }

    void display() const {
        cout << "ПІБ: " << name << endl;
        cout << "Вік: " << age << endl;
        cout << "Телефон: " << phone << endl;
    }
};

class Group {
private:
    string groupName;
    Student* students;
    int count;

public:
    Group() : groupName("Без назви"), students(nullptr), count(0) {}

    Group(string name) : groupName(name), students(nullptr), count(0) {}

    Group(const Group& other)
        : groupName(other.groupName),
        students(nullptr), count(other.count) {

        if (count > 0) {
            students = new Student[count];

            for (int i = 0; i < count; i++) {
                students[i] = other.students[i];
            }
        }
    }

    ~Group() {
        delete[] students;
    }

    string getGroupName() const {
        return groupName;
    }

    int getCount() const {
        return count;
    }

    void addStudent() {
        Student newStudent;
        newStudent.input();

        Student* temp = new Student[count + 1];

        for (int i = 0; i < count; i++) {
            temp[i] = students[i];
        }

        temp[count] = newStudent;

        delete[] students;
        students = temp;
        count++;

        cout << "Студента додано до групи!\n";
    }

    void deleteStudent() {
        if (count == 0) {
            cout << "Група порожня!\n";
            return;
        }

        string name;

        cout << "Введіть ПІБ студента для видалення: ";
        getline(cin, name);

        int index = -1;

        for (int i = 0; i < count; i++) {
            if (students[i].getName() == name) {
                index = i;
                break;
            }
        }

        if (index == -1) {
            cout << "Студента не знайдено!\n";
            return;
        }

        Student* temp = nullptr;

        if (count > 1) {
            temp = new Student[count - 1];

            int j = 0;

            for (int i = 0; i < count; i++) {
                if (i != index) {
                    temp[j++] = students[i];
                }
            }
        }

        delete[] students;
        students = temp;
        count--;

        cout << "Студента видалено!\n";
    }

    void showStudents() const {
        cout << "\nГрупа: " << groupName << endl;

        if (count == 0) {
            cout << "У групі немає студентів!\n";
            return;
        }

        for (int i = 0; i < count; i++) {
            cout << "\nСтудент #" << i + 1 << endl;
            students[i].display();
        }
    }
};

int main() {
    setlocale(LC_ALL, "");

    string name;

    cout << "Введіть назву групи: ";
    getline(cin, name);

    Group group(name);

    int choice;

    do {
        cout << "\n===== МЕНЮ ГРУПИ =====\n";
        cout << "1. Додати студента\n";
        cout << "2. Видалити студента\n";
        cout << "3. Показати всіх студентів\n";
        cout << "4. Інформація про групу\n";
        cout << "0. Вихід\n";

        cout << "Ваш вибір: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
            group.addStudent();
            break;

        case 2:
            group.deleteStudent();
            break;

        case 3:
            group.showStudents();
            break;

        case 4:
            cout << "Назва групи: "
                << group.getGroupName() << endl;
            cout << "Кількість студентів: "
                << group.getCount() << endl;
            break;

        case 0:
            cout << "Вихід з програми!\n";
            break;

        default:
            cout << "Невірний вибір!\n";
        }

    } while (choice != 0);

    return 0;
}
