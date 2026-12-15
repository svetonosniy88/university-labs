#include "binary_tree.h"

btree::ptrNODE build_balance(std::ifstream& file, int cnt)
{
	btree::ptrNODE result{};
	if (cnt)
	{
		result = new btree::NODE();
		file >> result->info;
		int cntL{ cnt / 2 };
		result->left = build_balance(file, cntL);
		result->right = build_balance(file, cnt - cntL - 1);
	}
	return result;
}

btree::ptrNODE btree::BTREE::build_formula(std::ifstream& file)
{
    ptrNODE result = nullptr;
    char symbol;
    if (file >> symbol)
    {
        if (symbol == '(')
        {
            result = new NODE();
            result->left = build_formula(file);
            if (file >> result->info && (result->info == '+' || result->info == '-' || result->info == '*'))
                result->right = build_formula(file);

            if (!result->right || !(file >> symbol) || symbol != ')')
            {
                clear(result);
                file.setstate(std::ios::failbit);
            }
        }
        else if (symbol == ')' || symbol == '+' || symbol == '-' || symbol == '*')
            file.setstate(std::ios::failbit);
        else
            result = new NODE(symbol);
    }
    return result;
}

btree::BTREE::BTREE(const char* file_name, char kind)
{
	std::ifstream file(file_name);
	root = nullptr;
	switch (kind)
	{
	case 'B':
	{
		int cnt{};
		file >> cnt;
		root = build_balance(file, cnt);
		break;
	}
	case 'S':
	{
		TInfo elem{};
		while (file >> elem)
			add(elem);
		break;
	}
	case 'F':
	{
		root = build_formula(file);
		char extra;
		if (file >> extra)
			clear(root);
	}
	}

	file.close();
}

void btree::BTREE::clear(ptrNODE& ptr)
{
	if (ptr)
	{
		clear(ptr->left);
		clear(ptr->right);
		delete ptr;
		ptr = nullptr;
	}
}

btree::BTREE::~BTREE()
{
	clear(root);
}

void printRec(btree::ptrNODE ptr, int level, std::ostream& stream)
{
	if (ptr)
	{
		printRec(ptr->right, level + 1, stream);
		for (int i{}; i < level; ++i)
			stream << "  ";
		stream.width(2);
		stream << ptr->info << '\n';
		printRec(ptr->left, level + 1, stream);
	}
}

void btree::BTREE::print(std::ostream& stream)
{
	printRec(root, 0, stream);
}

void printFormulaRec(btree::ptrNODE ptr, std::ostream& stream)
{
	if (ptr)
	{
		if (!ptr->left && !ptr->right)
			stream << ptr->info;
		else
		{
			stream << '(';
			printFormulaRec(ptr->left, stream);
			stream << ptr->info;
			printFormulaRec(ptr->right, stream);
			stream << ')';
		}
	}
}

void btree::BTREE::print_formula(std::ostream& stream)
{
	printFormulaRec(root, stream);
	stream << '\n';
}

void addRec(btree::ptrNODE& t, btree::TInfo elem)
{
	if (!t)
		t = new btree::NODE(elem);
	else
	{
		if (elem < t->info)
			addRec(t->left, elem);
		else
			if (elem > t->info)
				addRec(t->right, elem);
			else
				++t->count;
	}
}

void btree::BTREE::add(TInfo elem)
{
	addRec(root, elem);
}
