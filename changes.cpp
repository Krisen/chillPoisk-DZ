int strLength(const std::string& s);

int strLength(const std::string& s) {
    int count = 0;
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] < 0) {
            i++;
        }
        count++;
    }
    return count;
}

bool C::transform() {
    if (strLength(Ct) % 5 != 0) {
        return false;
    }
    std::string small = "abcdefghijklmnopqrstuvwxyzабвгдеёжзийклмнопрстуфхцчшщъыьэюя";
    std::string result = "";
    for (int i = 0; i < (int)Ct.length(); i++) {
        std::string letter = "";
        letter += Ct[i];
        if (Ct[i] < 0) {
            i++;
            letter += Ct[i];
        }
        if (small.find(letter) != std::string::npos) {
            result += letter;
        }
    }
    Ct = result;
    return true;
}

void C::printstr(std::ostream& out) const {
    A::printstr(out);
    out << "Исходная строка S: " << getS() << "\n";
    out << "Длина S: " << strLength(getS()) << "\n";
    out << "Копия Ct: " << Ct << "\n";
    out << "Длина Ct: " << strLength(Ct) << "\n";
}
