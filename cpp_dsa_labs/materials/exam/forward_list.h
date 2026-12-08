#pragma once

#include <iostream>
#include <functional>
#include <fstream>

namespace flist
{
	using TInfo = int;

	struct NODE
	{
		TInfo info;
		NODE* next;
		NODE() {}
		NODE(TInfo info, NODE* ptr = nullptr) : info(info), next(ptr) {}
		~NODE()
		{
			next = nullptr;
		}
	};

	using ptrNODE = NODE*;

	struct FLIST
	{
	private:
		ptrNODE head;

	public:
		static void add_by_pointer(ptrNODE& ptr, TInfo elem)
		{
			ptr = new NODE(elem, ptr);
		}
		static void del_by_pointer(ptrNODE& ptr)
		{
			if (ptr)
			{
				ptrNODE tmp{ ptr };
				ptr = ptr->next;
				delete tmp;
			}
			else
				std::cout << "Error";
		}
		FLIST()
		{
			head = new NODE(0);
		}
		~FLIST();
		ptrNODE get_head()
		{
			return head;
		}
		bool empty();
		void create_by_queue(std::ifstream& file);
		void print(std::ostream& stream = std::cout);
	};

}
