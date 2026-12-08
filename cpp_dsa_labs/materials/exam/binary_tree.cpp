#include "binary_tree.h"
#include <algorithm>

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

btree::ptrNODE build_formula(std::ifstream& file)
{
	char c = file.get();
	btree::ptrNODE result{new btree::NODE()};
	if ('0' <= c && c <= '9')
		result->info = c;
	else
	{
		result->left = build_formula(file);
		result->info = file.get();
		result->right = build_formula(file);
		c = file.get();
	}
	return result;
}

btree::BTREE::BTREE(const char * file_name, char kind)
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
		break;
	}
	}

	file.close();
}

void btree::BTREE::clear(ptrNODE & ptr)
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

void btree::BTREE::print(std::ostream & stream)
{
	printRec(root, 0, stream);
}


int get_height(btree::ptrNODE p)
{
	return p ? p->height : -1;
}

int get_balance(btree::ptrNODE p)
{
	return get_height(p->left) - get_height(p->right);
}

void update_height(btree::ptrNODE p)
{
	if (p)
		p->height = 1 + std::max(get_height(p->left), get_height(p->right));
}


void rotate_right(btree::ptrNODE& A)
{
	btree::ptrNODE B{ A->left };
	A->left = B->right;
	B->right = A;

	update_height(A);
	update_height(B);

	A = B;
}

void rotate_left(btree::ptrNODE& B)
{
	btree::ptrNODE C{ B->right };
	B->right = C->left;
	C->left = B;

	update_height(B);
	update_height(C);

	B = C;
}

void big_rotate_left(btree::ptrNODE& A)
{
	rotate_right(A -> right);
	rotate_left(A);
}

void big_rotate_right(btree::ptrNODE& A)
{
	rotate_left(A->left);
	rotate_right(A);
}


void balance(btree::ptrNODE& t)
{
	if (t)
	{
		update_height(t);
		if (get_balance(t) == 2)
		{
			if (get_balance(t->left) >= 0)
				rotate_right(t);
			else
				big_rotate_right(t);
		}
		else
		{
			if (get_balance(t) == -2)
			{
				if (get_balance(t->right) <= 0)
					rotate_left(t);
				else
					big_rotate_left(t);
			}
		}
	}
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
	balance(t);
}

void btree::BTREE::add(TInfo elem)
{
	addRec(root, elem);
}

void find_elem(btree::ptrNODE& r, btree::ptrNODE&tmp)
{
	if (r->right)
		find_elem(r->right, tmp);
	else
	{
		tmp->info = r->info;
		tmp->count = r->count;
		tmp = r;
		r = r->left;
	}
}

bool delete_elem(btree::ptrNODE&t, btree::TInfo elem)
{
	bool result{};
	if (t)
		if (elem < t->info)
			result = delete_elem(t->left, elem);
		else
			if (elem > t->info)
				result = delete_elem(t->right, elem);
			else
			{
				if (t->count > 1)
					--t->count;
				else
				{
					btree::ptrNODE tmp{ t };
					if (!tmp->right)
						t = tmp->left;
					else
						if (!tmp->left)
							t = tmp->right;
						else
							find_elem(tmp->left, tmp);
					delete tmp;
				}
			}
	balance(t);
	return result;
}

bool btree::BTREE::erase(TInfo elem)
{
	return delete_elem(root, elem);
}

