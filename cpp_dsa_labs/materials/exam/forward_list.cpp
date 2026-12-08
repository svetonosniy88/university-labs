#include "forward_list.h"

flist::FLIST::~FLIST()
{
	while (!empty())
		del_by_pointer(head);
}

bool flist::FLIST::empty()
{
	return head->next == nullptr;
}


void flist::FLIST::create_by_queue(std::ifstream& file)
{
	ptrNODE tail{ head };
	TInfo elem{};
	while (file >> elem)
	{
		add_by_pointer(tail->next, elem);
		tail = tail->next;
	}
}

void flist::FLIST::print(std::ostream& stream)
{
	if (empty())
		stream << "Empty list";
	else
	{
		ptrNODE ptr{head->next};
		while (ptr)
		{
			stream << ptr->info << ' ';
			ptr = ptr->next;
		}
	}
	stream << '\n';
}


