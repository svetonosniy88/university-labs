#include "binary_tree.h"
#include <stack>
#include <queue>
#include "forward_list.h"
#include <string>

using pNODE = btree::ptrNODE;

//std::string print_to_string(btree::ptrNODE tree)
//{
//	std::string result{};
//	if /*(!tree->left && !tree->right)*/(btree::BTREE::is_leaf(tree))
//		result = tree->info;
//	else
//		result = '(' + print_to_string(tree->left) + tree->info +
//		print_to_string(tree->right) + ')';
//	return result;
//}

int task6(btree::ptrNODE tree)
{
	int result{};
	if (btree::BTREE::is_leaf(tree))
		result = tree->info-'0';
	else
	{
		int x{ task6(tree->left) }, y{ task6(tree->right) };
		switch (tree->info)
		{
		case '+':
			result = x + y;
			break;
		case '-':
			result = x - y;
			break;
		case '*':
			result = x * y;

			break;
		
		}
	}
	return result;
}

bool is_formula(btree::ptrNODE tree) {
	bool result{};
	if (tree) {
		if (btree::BTREE::is_leaf(tree)) {
			result = tree->info >= '0' && tree->info <= '9';
		}
		else {
			if (tree->left && tree->right && 
				(tree->info == '+' || tree->info == '*' || tree->info == '-'))
				result = is_formula(tree->left) && is_formula(tree->right);
		}
	}
	return result;
}

int main()
{
	std::ifstream file("data.txt");
	if (file)
	{
		btree::BTREE tree("data.txt", 'S');
		tree.print();
		/*std::cout << "---------------------\n";
		std::cout << print_to_string(tree.get_root()) << '\n';
		std::cout << task6(tree.get_root()) << '\n';
		std::cout << is_formula(tree.get_root()) << '\n';*/
	}
	else
		std::cout << "File error\n";
}