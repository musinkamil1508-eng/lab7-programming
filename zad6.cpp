#include <iostream>
#include <sstream>
#include <string>

bool isIPv4(const std::string& ip) {
    // Пустая строка и точка в конце недопустимы.
    if (ip.empty() || ip.back() == '.') return false;
    std::istringstream input(ip); // Читаем данные из строки ip.
    std::string part;              // Текущая часть адреса.
    int count = 0;                 // Количество прочитанных частей.
    // Читаем по одной части, используя точку как разделитель.
    while (std::getline(input, part, '.')) {
        ++count;
        // Проверяем количество частей и длину текущей части.
        if (count > 4  part.empty()  part.size() > 3) return false;
        // Число 0 допустимо, а запись 01 — нет.
        if (part.size() > 1 && part[0] == '0') return false;
        // Буквы, знаки и пробелы не проходят проверку.
        for (char symbol : part) {
            if (symbol < '0' || symbol > '9') return false;
        }
        // Превращаем проверенную строку в число и проверяем предел.
        if (std::stoi(part) > 255) return false;
    }
    return count == 4; // У IPv4 должно быть ровно четыре части.
}
int main() {
    std::string ip;
    std::cout << "Введи IP-адрес: ";
    // Читаем всю строку и передаём её в функцию проверки.
    if (std::getline(std::cin, ip) && isIPv4(ip)) {
        std::cout << "IPv4-адрес корректен.\n";
    } else {
        std::cout << "Ошибка: некорректный IPv4-адрес.\n";
    }
    return 0;
}