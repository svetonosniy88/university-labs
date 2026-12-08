#pragma once
#include <fstream>
#include <iostream>

namespace btree
{
	using TInfo = int;
	struct NODE
	{
		TInfo info;
		int count{ 1 };
		int height{ 0 };
		NODE* left, *right;
		NODE() { left = right = nullptr; }
		NODE(TInfo info, NODE*left = nullptr, NODE* right = nullptr) : info(info), left(left), right(right)
		{}
		~NODE()
		{
			left = right = nullptr;
		}
	};

	using ptrNODE = NODE * ;

	struct BTREE
	{
	private:
		ptrNODE root;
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
		static bool is_leaf(ptrNODE ptr)
		{
			return !ptr->left && !ptr->right;
		}
		void add(TInfo elem);
		bool erase(TInfo elem);
	};
}