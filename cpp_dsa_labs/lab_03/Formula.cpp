#include "Formula.h"

#include <cstddef>
#include <sstream>
#include <stdexcept>

namespace formula
{
    namespace
    {
        constexpr std::size_t max_depth{ 512 };

        bool is_terminal(char symbol)
        {
            return (symbol >= '0' && symbol <= '9')
                || symbol == 'x' || symbol == 'y' || symbol == 'z';
        }

        bool is_operator(char symbol)
        {
            return symbol == '+' || symbol == '-' || symbol == '*' || symbol == '^';
        }

        void read_node(std::istream& input, NODE*& node, std::size_t depth)
        {
            if (depth == max_depth)
                throw std::invalid_argument("Formula is nested too deeply.");

            char symbol{};
            if (!(input >> symbol))
                throw std::invalid_argument("Expected a formula.");

            if (is_terminal(symbol))
                node = new NODE{ symbol };
            else if (symbol == '(')
            {
                node = new NODE{};
                read_node(input, node->left, depth + 1);

                if (!(input >> symbol) || !is_operator(symbol))
                    throw std::invalid_argument("Expected an operator: +, -, * or ^.");
                node->info = symbol;

                read_node(input, node->right, depth + 1);
                if (!(input >> symbol) || symbol != ')')
                    throw std::invalid_argument("Expected a closing parenthesis.");
            }
            else
                throw std::invalid_argument("Expected a digit, x, y, z or an opening parenthesis.");
        }
    }

    NODE* read_formula(const std::string& line)
    {
        std::istringstream input(line);
        NODE* root{};

        try
        {
            read_node(input, root, 0);

            char extra{};
            if (input >> extra)
                throw std::invalid_argument("Unexpected text after the formula.");
        }
        catch (...)
        {
            clear_tree(root);
            throw;
        }

        return root;
    }

    void print_formula(std::ostream& output, const NODE* node)
    {
        if (node)
        {
            if (!node->left)
                output << node->info;
            else
            {
                output << '(';
                print_formula(output, node->left);
                output << node->info;
                print_formula(output, node->right);
                output << ')';
            }
        }
    }

    bool equal_trees(const NODE* first, const NODE* second)
    {
        bool equal{ first == second };
        if (!equal && first && second)
            equal = first->info == second->info
                && equal_trees(first->left, second->left)
                && equal_trees(first->right, second->right);
        return equal;
    }

    void clear_tree(NODE* node)
    {
        if (node)
        {
            clear_tree(node->left);
            clear_tree(node->right);
            delete node;
        }
    }
}
