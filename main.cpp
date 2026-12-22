#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

// Базовый класс A: работа с файлом
class A {
private:
    std::string Ct;   // имя файла
public:
    A();
    virtual ~A();
    std::string getFileName() const;
    void writeFile(std::string name = "2.txt");       // параметр по умолчанию
    virtual void printstr(std::ostream& out) const;   // печать в файл
};

// Длина строки в символах (русская буква = 2 байта)
int strLength(const std::string& s);

// Запись информации в файл
std::ostream& operator<<(std::ostream& out, const A& a);

// Базовый класс B: исходная строка S
class B {
private:
    std::string Ct;   // исходная строка S
public:
    B(std::string s);
    virtual ~B();
    std::string getS() const;
    virtual void printstr() const;   // печать на экран
};

// Производный класс C: копия строки S
class C : public A, public B {
private:
    std::string Ct;   // копия строки S
public:
    C(std::string s);
    C(const C& other);   // конструктор копирования
    ~C();
    bool transform();    // оставить только строчные буквы
    void printstr(std::ostream& out) const override;   // переопределяет A
    void printstr() const override;                    // переопределяет B
};

int strLength(const std::string& s) {
    int count = 0;
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] < 0) {   // русская буква: пропускаем второй байт
            i++;
        }
        count++;
    }
    return count;
}

// ---------- класс A ----------

A::A() : Ct("2.txt") {}

A::~A() {}

std::string A::getFileName() const {
    return Ct;
}

void A::writeFile(std::string name) {
    Ct = name;
    std::ofstream file(Ct);
    if (!file.is_open()) {
        throw std::runtime_error("не удалось открыть файл " + Ct);
    }
    file << *this;   // перегруженный оператор <<
    file.close();
}

void A::printstr(std::ostream& out) const {
    out << "Файл: " << Ct << "\n";
}

std::ostream& operator<<(std::ostream& out, const A& a) {
    a.printstr(out);   // виртуальный вызов: для объекта C сработает C::printstr
    return out;
}

// ---------- класс B ----------

B::B(std::string s) : Ct(s) {
    if (Ct.empty()) {
        throw std::invalid_argument("введена пустая строка");
    }
}

B::~B() {}

std::string B::getS() const {
    return Ct;
}

void B::printstr() const {
    std::cout << "Исходная строка S: " << Ct << "\n";
}

// ---------- класс C ----------

C::C(std::string s) : A(), B(s) {}

// Ct в классе B закрыто, поэтому берём строку через getS()
C::C(const C& other) : A(other), B(other) {
    Ct = getS();
}

C::~C() {}

bool C::transform() {
    if (strLength(Ct) % 5 != 0) {
        return false;
    }
    std::string small = "abcdefghijklmnopqrstuvwxyzабвгдеёжзийклмнопрстуфхцчшщъыьэюя";
    std::string result = "";
    for (int i = 0; i < (int)Ct.length(); i++) {
        std::string letter = "";
        letter += Ct[i];
        if (Ct[i] < 0) {       // русская буква: берём второй байт
            i++;
            letter += Ct[i];
        }
        if (small.find(letter) != std::string::npos) {   // есть в списке строчных
            result += letter;
        }
    }
    Ct = result;
    return true;
}

// в файл
void C::printstr(std::ostream& out) const {
    A::printstr(out);
    out << "Исходная строка S: " << getS() << "\n";
    out << "Длина S: " << strLength(getS()) << "\n";
    out << "Копия Ct: " << Ct << "\n";
    out << "Длина Ct: " << strLength(Ct) << "\n";
}

// на экран
void C::printstr() const {
    B::printstr();
    std::cout << "Копия Ct: " << Ct << "\n";
}

void printMenu() {
    std::cout << "\n========== МЕНЮ ==========\n";
    std::cout << "1. Ввести строку S\n";
    std::cout << "2. Показать строки\n";
    std::cout << "3. Преобразовать копию\n";
    std::cout << "4. Записать в файл\n";
    std::cout << "5. Показать файл\n";
    std::cout << "0. Выход\n";
    std::cout << "Ваш выбор: ";
}

void showFile(std::string name) {
    std::ifstream file(name);
    if (!file.is_open()) {
        std::cout << "Файл " << name << " ещё не создан\n";
        return;
    }
    std::string line;
    while (std::getline(file, line)) {
        std::cout << line << "\n";
    }
}

int main() {
    C* ob = nullptr;   // объект производного класса
    int choice;

    do {
        printMenu();
        std::cin >> choice;
        std::cin.ignore(1000, '\n');   // убрать Enter после цифры

        if (choice >= 2 && choice <= 5 && ob == nullptr) {
            std::cout << "Сначала введите строку (пункт 1)\n";
            continue;
        }

        switch (choice) {
            case 1: {
                std::string s;
                std::cout << "Введите строку: ";
                std::getline(std::cin, s);
                try {
                    C source(s);              // пустая строка -> исключение
                    C* copy = new C(source);  // конструктор копирования
                    delete ob;
                    ob = copy;
                    std::cout << "Строка сохранена\n";
                }
                catch (const std::invalid_argument& e) {
                    std::cout << "Ошибка: " << e.what() << "\n";
                }
                break;
            }
            case 2: {
                B* p = ob;       // указатель на базовый класс
                p->printstr();   // виртуальный вызов: сработает C::printstr
                break;
            }
            case 3:
                if (ob->transform()) {
                    std::cout << "Готово, остались только строчные буквы\n";
                } else {
                    std::cout << "Длина не делится на 5, строка не изменена\n";
                }
                ob->printstr();
                break;
            case 4: {
                std::string name;
                std::cout << "Введите имя файла (Enter - 2.txt): ";
                std::getline(std::cin, name);
                try {
                    if (name.empty()) {
                        ob->writeFile();       // имя по умолчанию
                    } else {
                        ob->writeFile(name);
                    }
                    std::cout << "Записано в файл " << ob->getFileName() << "\n";
                }
                catch (const std::runtime_error& e) {
                    std::cout << "Ошибка: " << e.what() << "\n";
                }
                break;
            }
            case 5:
                showFile(ob->getFileName());
                break;
            case 0:
                std::cout << "Выход\n";
                break;
            default:
                std::cout << "Нет такого пункта\n";
        }
    } while (choice != 0);

    delete ob;
    return 0;
}
