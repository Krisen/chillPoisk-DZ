#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>

class A {
private:
    std::string Ct;
public:
    A();
    virtual ~A();
    void writeFile(std::string name = "2.txt");
    virtual void printstr(std::ostream& out) const;
};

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
    void transform();
    void printstr(std::ostream& out) const override;
    void printstr() const override;
};

int dlina(std::string s) {
    int k = 0;
    for (int i = 0; i < s.length(); i++) {
        if (s[i] < 0) {
            i++;
        }
        k++;
    }
    return k;
}

std::ostream& operator<<(std::ostream& out, const A& a) {
    a.printstr(out);
    return out;
}

A::A() {
    Ct = "2.txt";
}

A::~A() {}

void A::writeFile(std::string name) {
    Ct = name;
    std::ofstream file(Ct);
    if (!file.is_open()) {
        throw std::runtime_error("Файл не открылся");
    }
    file << *this;
    file.close();
    std::cout << "Записано в " << Ct << std::endl;
}

void A::printstr(std::ostream& out) const {
    out << "Файл: " << Ct << std::endl;
}

B::B(std::string s) {
    if (s == "") {
        throw std::invalid_argument("Пустая строка");
    }
    Ct = s;
}

B::~B() {}

std::string B::getS() const {
    return Ct;
}

void B::printstr() const {
    std::cout << "Строка S: " << Ct << std::endl;
}

C::C(std::string s) : B(s) {}

C::C(const C& other) : A(other), B(other) {
    Ct = getS();
}

C::~C() {}

void C::transform() {
    if (dlina(Ct) % 5 != 0) {
        std::cout << "Длина не делится на 5" << std::endl;
        return;
    }

    std::string small = "abcdefghijklmnopqrstuvwxyzабвгдеёжзийклмнопрстуфхцчшщъыьэюя";
    std::string res = "";

    for (int i = 0; i < Ct.length(); i++) {
        std::string bukva = "";
        bukva += Ct[i];
        if (Ct[i] < 0) {
            i++;
            bukva += Ct[i];
        }
        if (small.find(bukva) != std::string::npos) {
            res += bukva;
        }
    }
    Ct = res;
}

void C::printstr(std::ostream& out) const {
    A::printstr(out);
    out << "Строка S: " << getS() << std::endl;
    out << "Длина S: " << dlina(getS()) << std::endl;
    out << "Копия Ct: " << Ct << std::endl;
    out << "Длина Ct: " << dlina(Ct) << std::endl;
}

void C::printstr() const {
    B::printstr();
    std::cout << "Копия Ct: " << Ct << std::endl;
}

int main() {
    C* ob = NULL;
    int choice = -1;

    while (choice != 0) {
        std::cout << std::endl;
        std::cout << "1. Ввести строку" << std::endl;
        std::cout << "2. Показать" << std::endl;
        std::cout << "3. Преобразовать" << std::endl;
        std::cout << "4. Записать в файл" << std::endl;
        std::cout << "0. Выход" << std::endl;
        std::cout << "Выбор: ";
        std::cin >> choice;
        std::cin.ignore(1000, '\n');

        if (choice > 1 && ob == NULL) {
            std::cout << "Сначала введите строку" << std::endl;
            continue;
        }

        switch (choice) {
            case 1: {
                std::string s;
                std::cout << "Введите строку: ";
                std::getline(std::cin, s);
                try {
                    C first(s);
                    delete ob;
                    ob = new C(first);
                }
                catch (const std::invalid_argument& e) {
                    std::cout << "Ошибка: " << e.what() << std::endl;
                }
                break;
            }
            case 2:
                ob->printstr();
                break;
            case 3:
                ob->transform();
                ob->printstr();
                break;
            case 4: {
                std::string name;
                std::cout << "Имя файла: ";
                std::getline(std::cin, name);
                try {
                    if (name == "") {
                        ob->writeFile();
                    } else {
                        ob->writeFile(name);
                    }
                }
                catch (const std::runtime_error& e) {
                    std::cout << "Ошибка: " << e.what() << std::endl;
                }
                break;
            }
        }
    }

    delete ob;
    return 0;
}
