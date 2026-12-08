/*
Лабораторная 3, вариант 27. Построить дерево формулы и вынести общий
множитель за скобки в суммах и разностях, где он стоит с одной и той же стороны.

Пример ввода для защиты:
(((x*y)*z)+((x*2)*z))
Ожидаемый результат:
((x*(y+2))*z)
*/
#include "Formula.h"

#include <exception>
#include <iostream>
#include <string>

using formula::NODE;

void factor_node(NODE*& node)
{
    if ((node->info == '+' || node->info == '-')
        && node->left->info == '*' && node->right->info == '*')
    {
        NODE* first{ node->left };
        NODE* second{ node->right };
        bool common_on_left{ formula::equal_trees(first->left, second->left) };

        if (common_on_left || formula::equal_trees(first->right, second->right))
        {
            NODE* inner{ node };
            if (common_on_left)
            {
                formula::clear_tree(second->left);
                inner->left = first->right;
                inner->right = second->right;
                first->right = inner;
            }
            else
            {
                formula::clear_tree(second->right);
                inner->left = first->left;
                inner->right = second->left;
                first->left = inner;
            }
            node = first;
            delete second;

            NODE*& inner_branch{ common_on_left ? node->right : node->left };
            factor_node(inner_branch);
        }
    }
}

void task27(NODE*& node)
{
    if (node)
    {
        task27(node->left);
        task27(node->right);
        factor_node(node);
    }
}

int main()
{
    std::cout << "Enter formula: ";
    std::string line;
    NODE* root{};
    int status{};

    if (std::getline(std::cin, line))
    {
        try
        {
            root = formula::read_formula(line);
            std::cout << "Original: ";
            formula::print_formula(std::cout, root);

            task27(root);
            std::cout << "\nResult: ";
            formula::print_formula(std::cout, root);
            std::cout << '\n';
        }
        catch (const std::exception& error)
        {
            std::cerr << "Error: " << error.what() << '\n';
            status = 1;
        }
    }

    formula::clear_tree(root);
    return status;
}
