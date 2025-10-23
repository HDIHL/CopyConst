#include <iostream>
#include <cstring>
using namespace std;

class Date {
public:
    int day;
    int month;
    int year;

    Date(int d = 1, int m = 1, int y = 2000) : day(d), month(m), year(y) { }
};

class Person {
private:
    int id;
    char* surname;
    char* name;
    char* patronymic;
    Date birthDate;

    static int count; 

    char* copyString(const char* str) {
        if (!str) return nullptr;
        char* newStr = new char[strlen(str) + 1];
        strcpy_s(newStr, strlen(str) + 1, str); 
        return newStr;
    }

public:
    //конструктор с параметрами (через список инициализаторов)
    Person(int _id, const char* _surname, const char* _name, const char* _patronymic, const Date& _birthDate)
        : id(_id), birthDate(_birthDate)
    {
        surname = copyString(_surname);
        name = copyString(_name);
        patronymic = copyString(_patronymic);
        count++;
    }

    //конструктор по умолчанию
    Person() : Person(0, "Unknown", "Unknown", "Unknown", Date()) { }

    //конструктор копирования
    Person(const Person& other)
        : id(other.id), birthDate(other.birthDate)
    {
        surname = copyString(other.surname);
        name = copyString(other.name);
        patronymic = copyString(other.patronymic);
        count++;
    }

    //деструктор
    ~Person() {
        delete[] surname;
        delete[] name;
        delete[] patronymic;
        count--;
    }

    //сеттеры
    void setId(int _id) { id = _id; }
    void setSurname(const char* s) { delete[] surname; surname = copyString(s); }
    void setName(const char* n) { delete[] name; name = copyString(n); }
    void setPatronymic(const char* p) { delete[] patronymic; patronymic = copyString(p); }
    void setBirthDate(const Date& d) { birthDate = d; }

    //геттеры
    int getId() const { return id; }
    const char* getSurname() const { return surname; }
    const char* getName() const { return name; }
    const char* getPatronymic() const { return patronymic; }
    Date getBirthDate() const { return birthDate; }

    void print() const {
        cout << "ID: " << id << "\n";
        cout << "Surname: " << surname << "\n";
        cout << "Name: " << name << "\n";
        cout << "Patronymic: " << patronymic << "\n";
        cout << "Birth date: " << birthDate.day << "." << birthDate.month << "." << birthDate.year << "\n";
    }

    static int getCount() { return count; }
};

int Person::count = 0;


int main() {
    Person p1(1, "Ivanov", "Ivan", "Ivanovich", Date(15, 3, 1995));
    Person p2;
    Person p3 = p1; //конструктор копирования

    cout << "Person 1:\n"; p1.print();
    cout << "\nPerson 2:\n"; p2.print();
    cout << "\nPerson 3:\n"; p3.print();

    cout << "\nTotal persons: " << Person::getCount() << endl;

    //изменение данные p2
    p2.setSurname("Petrov");
    p2.setName("Petr");
    p2.setPatronymic("Petrovich");
    p2.setBirthDate(Date(1, 1, 2000));

    cout << "\nPerson 2 after update:\n";
    p2.print();

    return 0;
}


