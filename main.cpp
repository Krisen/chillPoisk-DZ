#include <clocale>
#include <cstdlib>
#include <cwctype>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

class A {
private:
    std::string Ct;
public:
    A();
    virtual ~A();
    std::string getFileName() const;
    void writeFile(std::string name = "2.txt");
    virtual void printstr(std::ostream& out) const;
};

std::wstring toWide(const std::string& s);
std::string toNormal(const std::wstring& w);

std::ostream& operator<<(std::ostream& out, const A& a);

class B {
private:
    std::string Ct;
public:
    B(std::string s);
    virtual ~B();
    std::string getS() const;
    virtual void printstr() const;
};

class C : public A, public B {
private:
    std::string Ct;
public:
    C(std::string s);
    C(const C& other);
    ~C();
    bool transform();
    void printstr(std::ostream& out) const override;
    void printstr() const override;
};

std::wstring toWide(const std::string& s) {
    std::wstring w(s.length(), L' ');
    w.resize(mbstowcs(&w[0], s.c_str(), w.length()));
    return w;
}

std::string toNormal(const std::wstring& w) {
    std::string s(w.length() * 4, ' ');
    s.resize(wcstombs(&s[0], w.c_str(), s.length()));
    return s;
}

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
    file << *this;
    file.close();
}

void A::printstr(std::ostream& out) const {
    out << "Файл: " << Ct << "\n";
}

std::ostream& operator<<(std::ostream& out, const A& a) {
    a.printstr(out);
    return out;
}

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

C::C(std::string s) : A(), B(s) {}

C::C(const C& other) : A(other), B(other) {
    Ct = getS();
}

C::~C() {}

bool C::transform() {
    std::wstring w = toWide(Ct);
    if (w.length() % 5 != 0) {
        return false;
    }
    std::wstring result;
    for (wchar_t letter : w) {
        if (iswlower(letter)) {
            result += letter;
        }
    }
    Ct = toNormal(result);
    return true;
}

void C::printstr(std::ostream& out) const {
    A::printstr(out);
    out << "Исходная строка S: " << getS() << "\n";
    out << "Длина S: " << toWide(getS()).length() << "\n";
    out << "Копия Ct: " << Ct << "\n";
    out << "Длина Ct: " << toWide(Ct).length() << "\n";
}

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
    setlocale(0, "");

    C* ob = nullptr;
    int choice;

    do {
        printMenu();
        std::cin >> choice;
        std::cin.ignore(1000, '\n');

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
                    C source(s);
                    C* copy = new C(source);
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
                B* p = ob;
                p->printstr();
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
                        ob->writeFile();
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
