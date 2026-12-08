#include <iostream>
#include <fstream>
#include <string>
#include <ctime>

#include "config/LineStorage.h"
#include "thread/ThreadManager.h"
#include "benchmark/Benchmark.h"


bool generateFile(const std::string& path, int linesCount, int minLen, int maxLen)
{
    std::ofstream out(path);

    if (!out.is_open())
    {
        return false;
    }

    std::string chars = "abcdefghijklmnopqrstuvwxyz0123456789";
    int charsCount = chars.size();

    srand(time(nullptr));

    for (int i = 0; i < linesCount; i++)
    {
        int length = minLen + rand() % (maxLen - minLen + 1);

        for (int j = 0; j < length; j++)
        {
            out << chars[rand() % charsCount];
        }

        out << '\n';
    }

    return true;
}


std::string cleanPath(std::string path)
{

    if (path.size() >= 2 &&
        ((path.front() == '"' && path.back() == '"') ||
         (path.front() == '\'' && path.back() == '\'')))
    {
        path = path.substr(1, path.size() - 2);
    }

    return path;
}

int main()
{
    std::string path;

    std::cout << "Выберите формат ввода данных\n";
    std::cout << "1 - ввести путь до .txt файла\n";
    std::cout << "2 - сгенерировать файл\n";

    int choice;
    std::cin >> choice;
    std::cin.ignore();

    if (choice == 1)
    {
        std::cout << "Введите путь: ";
        std::getline(std::cin, path);
        path = cleanPath(path);
    }
    else if (choice == 2)
    {
        int linesCount, minLen, maxLen;

        std::cout << "Количество строк для генерации: ";
        std::cin >> linesCount;

        std::cout << "Минимальная длина строки: ";
        std::cin >> minLen;

        std::cout << "Максимальная длина строки: ";
        std::cin >> maxLen;
        std::cin.ignore();

        path = "generated.txt";

        if (linesCount <= 0 || minLen <= 0 || maxLen < minLen ||
            !generateFile(path, linesCount, minLen, maxLen))
        {
            std::cerr << "Проверьте введённые числа\n";
            return 1;
        }

        std::cout << "Файл создан\n";
    }
    else
    {
        std::cerr << "Неверный выбор\n";
        return 1;
    }

    std::cout << "\nВыберите режим:\n";
    std::cout << "1 - поиск\n";
    std::cout << "2 - бенчмарк\n";

    int mode;
    std::cin >> mode;
    std::cin.ignore();

    if (mode != 1 && mode != 2)
    {
        std::cerr << "Неверный выбор\n";
        return 1;
    }

    std::string substring;

    std::cout << "Введите подстроку для поиска: ";
    std::getline(std::cin, substring);

    if (substring.empty())
    {
        std::cerr << "Подстрока не может быть пустой\n";
        return 1;
    }

    if (mode == 2)
    {
        runBenchmark(path, substring);
        return 0;
    }

    if (substring.empty())
    {
        std::cerr << "Подстрока не может быть пустой\n";
        return 1;
    }

    LineStorage data;
    std::ifstream file(path);

    if (!file.is_open())
    {
        std::cerr << "Failed to open file\n";
        return 1;
    }

    std::string line;

    while (std::getline(file, line))
    {
        data.offsets.push_back(data.buffer.size());
        data.buffer += line;
        data.buffer += '\0';
    }

    file.close();


    ThreadManager manager(data);

    manager.Fork(substring);
    manager.Join();
    manager.printRes();

    return 0;
}