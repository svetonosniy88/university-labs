#pragma once

#include <iosfwd>
#include <string>

namespace formula
{
    struct NODE
    {
        char info{};
        NODE* left{};
        NODE* right{};
    };

    NODE* read_formula(const std::string& line);
    void print_formula(std::ostream& output, const NODE* node);
    bool equal_trees(const NODE* first, const NODE* second);
    void clear_tree(NODE* node);
}
