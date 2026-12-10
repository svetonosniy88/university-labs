#pragma once
#include <fstream>
#include <iostream>

namespace btree
{
	using TInfo = char;
	struct NODE
	{
		TInfo info;
		int count{ 1 };
		NODE* left, * right;
		NODE() { left = right = nullptr; }
		NODE(TInfo info, NODE* left = nullptr, NODE* right = nullptr) : info(info), left(left), right(right)
		{
		}
		~NODE()
		{
			left = right = nullptr;
		}
	};

	using ptrNODE = NODE*;

	struct BTREE
	{
	private:
		ptrNODE root;
		ptrNODE build_formula(std::ifstream& file);
	public:
		BTREE() { root = nullptr; }
		BTREE(const char* file_name, char kind = 'B');
		~BTREE();
		bool empty() { return root == nullptr; }
		ptrNODE get_root()
		{
			return root;
		}
		void set_root(ptrNODE ptr)
		{
			root = ptr;
		}
		void clear(ptrNODE& ptr);
		void print(std::ostream& stream = std::cout);
		void print_formula(std::ostream& stream = std::cout);
		bool is_leaf(ptrNODE ptr)
		{
			return ptr && !ptr->left && !ptr->right;
		}
		void add(TInfo elem);
	};
}
