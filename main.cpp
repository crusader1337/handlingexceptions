#include <iostream>
#include <string>
#include <exception>
#include <cmath>
#include <fstream>

class CustomException : public std::exception {
protected:
    std::string message;
public:
    CustomException(const std::string& msg) : message(msg) {}
    
    const char* what() const noexcept override {
        return message.c_str();
    }
};

class MathException : public CustomException {
public:
    MathException(const std::string& msg) : CustomException("Математична помилка: " + msg) {}
};

class DivideByZeroException : public MathException {
public:
    DivideByZeroException() : MathException("Спроба ділення на нуль!") {}
};

class NegativeSquareRootException : public MathException {
public:
    NegativeSquareRootException() : MathException("Спроба здобути корінь з від'ємного числа!") {}
};

class MemoryException : public CustomException {
public:
    MemoryException(const std::string& msg) : CustomException("Помилка виділення пам'яті: " + msg) {}
};

class FileException : public CustomException {
public:
    FileException(const std::string& msg) : CustomException("Помилка файлової системи: " + msg) {}
};

class FileNotFoundException : public FileException {
public:
    FileNotFoundException(const std::string& filename) : FileException("Файл не знайдено (" + filename + ")") {}
};

double divide(double a, double b) {
    if (b == 0.0) {
        throw DivideByZeroException();
    }
    return a / b;
}

double calculateSquareRoot(double value) {
    if (value < 0.0) {
        throw NegativeSquareRootException();
    }
    return std::sqrt(value);
}

void allocateHugeArray(long long size) {
    if (size < 0 || size > 1000000000) {
        throw MemoryException("Запитано занадто великий або від'ємний обсяг пам'яті.");
    }
    int* arr = new int[size];
    delete[] arr;
}

void processFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw FileNotFoundException(filename);
    }
    file.close();
}

int main() {
    setlocale(LC_ALL, "uk_UA.UTF-8");

    try {
        std::cout << "--- Тест 1: Ділення на нуль ---" << std::endl;
        std::cout << "Результат: " << divide(10.0, 0.0) << std::endl;
    } catch (const CustomException& e) {
        std::cerr << "Перехоплено виняток: " << e.what() << std::endl;
    }

    try {
        std::cout << "\n--- Тест 2: Корінь з від'ємного числа ---" << std::endl;
        std::cout << "Результат: " << calculateSquareRoot(-25.0) << std::endl;
    } catch (const CustomException& e) {
        std::cerr << "Перехоплено виняток: " << e.what() << std::endl;
    }

    try {
        std::cout << "\n--- Тест 3: Виділення пам'яті ---" << std::endl;
        allocateHugeArray(-500);
    } catch (const CustomException& e) {
        std::cerr << "Перехоплено виняток: " << e.what() << std::endl;
    }

    try {
        std::cout << "\n--- Тест 4: Робота з файлами ---" << std::endl;
        processFile("non_existent_data.txt");
    } catch (const CustomException& e) {
        std::cerr << "Перехоплено виняток: " << e.what() << std::endl;
    }

    return 0;
}