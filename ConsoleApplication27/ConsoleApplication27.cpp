#include <iostream>
#include <string>
using namespace std;

class Student {
public:
    string name;
    int age;
    string faculty;

    Student() {
        name = "Невідомий";
        age = 0;
        faculty = "Невідомо";
    }

    Student(string n, int a, string f) {
        name = n;
        age = a;
        faculty = f;
    }

    void showInfo() const {
        cout << "Ім'я: " << name << ", Вік: " << age << ", Факультет: " << faculty << endl;
    }
};

class Group {
public:
    string groupName;
    Student* students;
    int count;

    Group() {
        groupName = "Без назви";
        students = nullptr;
        count = 0;
    }

    Group(string name) {
        groupName = name;
        students = nullptr;
        count = 0;
    }

    ~Group() {
        delete[] students;
    }

    void addStudent(const Student& s) {
        Student* newArr = new Student[count + 1];
        for (int i = 0; i < count; i++)
            newArr[i] = students[i];
        newArr[count] = s;
        delete[] students;
        students = newArr;
        count++;
    }

    void removeStudent(int index) {
        if (index < 0 || index >= count) {
            cout << "Неправильний індекс!" << endl;
            return;
        }
        Student* newArr = new Student[count - 1];
        for (int i = 0, j = 0; i < count; i++) {
            if (i != index)
                newArr[j++] = students[i];
        }
        delete[] students;
        students = newArr;
        count--;
    }

    void showStudents() const {
        cout << "Група: " << groupName << endl;
        if (count == 0) {
            cout << "Немає студентів." << endl;
            return;
        }
        for (int i = 0; i < count; i++) {
            cout << i + 1 << ". ";
            students[i].showInfo();
        }
    }
};

int main() {
    Group* group = nullptr;
    int choice;

    do {
        cout << "\n=== МЕНЮ ===\n";
        cout << "1. Створити нову групу\n";
        cout << "2. Додати студента\n";
        cout << "3. Видалити студента\n";
        cout << "4. Показати студентів\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            string name;
            cout << "Введіть назву групи: ";
            cin.ignore();
            getline(cin, name);
            delete group;
            group = new Group(name);
            cout << "Групу створено.\n";
            break;
        }
        case 2: {
            if (!group) {
                cout << "Спочатку створіть групу!\n";
                break;
            }
            string name, faculty;
            int age;
            cout << "Ім'я: ";
            cin.ignore();
            getline(cin, name);
            cout << "Вік: ";
            cin >> age;
            cout << "Факультет: ";
            cin.ignore();
            getline(cin, faculty);
            group->addStudent(Student(name, age, faculty));
            cout << "Студента додано.\n";
            break;
        }
        case 3: {
            if (!group) {
                cout << "Спочатку створіть групу!\n";
                break;
            }
            int index;
            cout << "Введіть номер студента для видалення: ";
            cin >> index;
            group->removeStudent(index - 1);
            break;
        }
        case 4: {
            if (!group) {
                cout << "Спочатку створіть групу!\n";
                break;
            }
            group->showStudents();
            break;
        }
        case 0:
            cout << "Вихід із програми.\n";
            break;
        default:
            cout << "Невірний вибір!\n";
        }
    } while (choice != 0);

    delete group;
    return 0;
}
