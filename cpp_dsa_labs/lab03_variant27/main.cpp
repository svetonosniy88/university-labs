#include "binary_tree.h"
#include "Stack.h"
#include <iostream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif

using btree::ptrNODE;

// Вариант 27

// Общие операции

bool products(ptrNODE root)
{
    return root && (root->info == '+' || root->info == '-') &&
        root->left && root->left->info == '*' &&
        root->right && root->right->info == '*';
}

ptrNODE factor(ptrNODE root, bool common_left)
{
    ptrNODE first = root->left;
    ptrNODE second = root->right;
    ptrNODE duplicate;

    if (common_left)
    {
        duplicate = first->left;
        root->left = second->left;
        second->left = first->right;
        second->info = root->info;

        delete first;
    }
    else
    {
        duplicate = second->right;
        root->right = first->right;
        first->right = second->left;
        first->info = root->info;

        delete second;
    }

    root->info = '*';

    return duplicate;
}

ptrNODE take_top(StackL& stack)
{
    ptrNODE node = stack.top();
    stack.pop();
    return node;
}

// Рекурсивное решение

bool equal_recursive(ptrNODE a, ptrNODE b)
{
    bool equal;
    if (!a || !b)
        equal = a == b;
    else
        equal = a->info == b->info && equal_recursive(a->left, b->left) && equal_recursive(a->right, b->right);

    return equal;
}

void delete_recursive(ptrNODE root)
{
    if (root)
    {
        delete_recursive(root->left);
        delete_recursive(root->right);
        delete root;
    }
}

bool task27_recursive(ptrNODE root)
{
    bool changed = false;

    if (root)
    {
        bool left_changed = task27_recursive(root->left);
        bool right_changed = task27_recursive(root->right);
        changed = left_changed || right_changed;

        while (products(root))
        {
            bool common_left = equal_recursive(root->left->left, root->right->left);
            if (!common_left && !equal_recursive(root->left->right, root->right->right))
                break;

            ptrNODE duplicate = factor(root, common_left);
            delete_recursive(duplicate);
            changed = true;

            root = common_left ? root->right : root->left;
        }
    }

    return changed;
}

// Итеративное решение

bool equal_iterative(ptrNODE a, ptrNODE b)
{
    StackL first, second;
    first.push(a);
    second.push(b);
    bool equal = true;

    while (equal && !first.empty())
    {
        a = take_top(first);
        b = take_top(second);

        if (!a || !b)
            equal = a == b;
        else if (a->info != b->info)
            equal = false;
        else
        {
            first.push(a->right);
            second.push(b->right);
            first.push(a->left);
            second.push(b->left);
        }
    }

    return equal;
}

void delete_iterative(ptrNODE root)
{
    StackL pending;
    if (root)
        pending.push(root);

    while (!pending.empty())
    {
        ptrNODE node = take_top(pending);

        if (node->left)
            pending.push(node->left);
        if (node->right)
            pending.push(node->right);

        delete node;
    }
}

bool task27_iterative(ptrNODE root)
{
    StackL pending, postorder;
    bool changed = false;

    if (root)
        pending.push(root);

    while (!pending.empty())
    {
        ptrNODE node = take_top(pending);
        postorder.push(node);

        if (node->left)
            pending.push(node->left);
        if (node->right)
            pending.push(node->right);
    }

    while (!postorder.empty())
    {
        ptrNODE node = take_top(postorder);

        while (products(node))
        {
            bool common_left = equal_iterative(node->left->left, node->right->left);
            if (!common_left && !equal_iterative(node->left->right, node->right->right))
                break;

            ptrNODE duplicate = factor(node, common_left);
            delete_iterative(duplicate);
            changed = true;

            node = common_left ? node->right : node->left;
        }
    }

    return changed;
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::string choice;
    std::cout << "Лабораторная работа № 3. Вариант 27\n";

    while (true)
    {
        std::cout << "\n1. Рекурсивное решение\n"
                  << "2. Нерекурсивное решение\n"
                  << "0. Выход\n"
                  << "Выберите способ: ";

        if (!std::getline(std::cin, choice) || choice == "0")
            break;

        if (choice != "1" && choice != "2")
        {
            std::cout << "Введите 0, 1 или 2.\n";
            continue;
        }

        btree::BTREE tree("formula.txt", 'F');
        if (tree.empty())
        {
            std::cout << "Проверьте formula.txt: файл недоступен, пуст или содержит ошибку.\n";
            continue;
        }

        std::cout << "Исходное дерево:\n";
        tree.print();
        std::cout << "Исходная формула: ";
        tree.print_formula();

        bool changed;
        if (choice == "1")
        {
            std::cout << "Рекурсивное решение\n";
            changed = task27_recursive(tree.get_root());
        }
        else
        {
            std::cout << "Нерекурсивное решение\n";
            changed = task27_iterative(tree.get_root());
        }

        if (!changed)
            std::cout << "Совпадений нет.\n";

        std::cout << "Дерево после обработки:\n";
        tree.print();
        std::cout << "Результат: ";
        tree.print_formula();
    }

    return 0;
}
