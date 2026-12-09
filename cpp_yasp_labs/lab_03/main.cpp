#include <cstdint>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

import lab_queue;
import lab_io;

// ЯСП, лабораторная № 3. Шаблон очереди на массиве (4A) и на указателях (4B).
// Добавление в конец, просмотр и извлечение головы, длина, поиск от головы,
// загрузка, печать и сохранение. Типы элементов: число, строка и студент.
// Кузнецов Дмитрий Олегович, группа 91.

// Меню работает с выбранной очередью. Возврат к типам сохраняет её содержимое.
template<template<class> class QueueType, class X>
void run_menu(QueueType<X>& queue, const char* type, const char* format)
{
    while (std::cin)
    {
        std::cout << "\nQueue: " << type
                  << "\n1. Push\n"
                     "2. Peek\n"
                     "3. Pop\n"
                     "4. Size\n"
                     "5. Find\n"
                     "6. Print\n"
                     "7. Load from file\n"
                     "8. Save to file\n"
                     "0. Back\n";
        std::uint32_t choice{};
        if (!read_choice("Choice: ", choice, 0, 8) || choice == 0)
            return;
        try
        {
            switch (choice)
            {
            case 1:
            case 5:
            {
                X value{};
                if (!read_value_from_console(format, value))
                    return;
                if (choice == 1)
                {
                    queue.push(value);
                    std::cout << "Added.\n";
                    break;
                }
                std::uint32_t position{ queue.find(value) };
                if (position)
                    std::cout << "Position: " << position << '\n';
                else
                    std::cout << "Not found.\n";
                break;
            }
            case 2:
            {
                const X& first{ queue.peek() };
                std::cout << "Head: " << first << '\n';
                break;
            }
            case 3:
            {
                X first{ queue.pop() };
                std::cout << "Removed: " << first << '\n';
                break;
            }
            case 4: std::cout << "Size: " << queue.size() << '\n'; break;
            case 6:
                if (queue.size() == 0)
                    std::cout << "Queue is empty.\n";
                else
                    queue.print(std::cout);
                break;
            case 7:
                std::cout << "One record per line: " << format << ".\n";
                load_queue(queue);
                break;
            case 8: save_queue(queue); break;
            }
        }
        catch (const std::exception& error)
        {
            std::cout << "Error: " << error.what() << '\n';
        }
    }
}

template<template<class> class QueueType>
void choose_type(QueueType<std::int32_t>& numbers, QueueType<std::string>& strings,
                 QueueType<Student>& students)
{
    while (std::cin)
    {
        std::cout << "\n1. Integers\n"
                     "2. Strings\n"
                     "3. Students\n"
                     "0. Back\n";

        std::uint32_t type{};
        if (!read_choice("Choice: ", type, 0, 3) || type == 0)
            return;

        switch (type)
        {
        case 1: run_menu(numbers, "integers", "an integer from -2147483648 to 2147483647"); break;
        case 2: run_menu(strings, "strings", "a line of text"); break;
        case 3: run_menu(students, "students", "record number|full name|group"); break;
        }
    }
}

int main()
{
#ifdef _WIN32
    ConsoleEncoding console;
#endif
    ArrayQueue<std::int32_t> array_numbers;
    ArrayQueue<std::string> array_strings;
    ArrayQueue<Student> array_students;
    Queue<std::int32_t> linked_numbers;
    Queue<std::string> linked_strings;
    Queue<Student> linked_students;

    try
    {
        while (std::cin)
        {
            std::cout << "\n1. 4A - Array queue\n"
                         "2. 4B - Linked queue\n"
                         "0. Exit\n";

            std::uint32_t implementation{};
            if (!read_choice("Choice: ", implementation, 0, 2) || implementation == 0)
                break;

            if (implementation == 1)
                choose_type(array_numbers, array_strings, array_students);
            else
                choose_type(linked_numbers, linked_strings, linked_students);
        }
    }
    catch (const std::exception& error)
    {
        std::cerr << "Console error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
