#include <iostream>
#include <stack>
#include <queue>
#include <vector>
using namespace std;

struct Node {
	int key;
	Node* next;
};

typedef Node* node;

struct List {
	node head;
	node tail;
};

void iniList(List*& l)
{
	l = new List;
	l->head = nullptr;
	l->tail = nullptr;
}
node getNode(int data)
{
	node newNode = new Node;

	if (newNode == nullptr)
	{
		cout << "Khong du bo nho";
		return nullptr;
	}
	else {
		newNode->key = data;
		newNode->next = nullptr;
		return newNode;
	}
}
void addFirst(List*& l,int data)
{
	node p = getNode(data);

	if (l->head == nullptr) l->head = l->tail = p;
	else
	{
		p->next = l->head;
		l->head = p;
	}
}
void addLast(List*& l, int data)
{
	node p = getNode(data);

	if (l->head == nullptr) l->head = l->tail = p;
	else
	{
		l->tail->next = p;
		l->tail = p;
	}
}
void makeList(List*& l,int n)
{
	for (int i = 0;i < n;i++)
	{
		int x; cin >> x;
		addLast(l, x);
	}
}
void printList(List* l)
{
	for (node p = l->head;p != nullptr;p = p->next)
	{
		cout << p->key << " ";
	}
	cout << endl;
}
void reverseList(List*& l)
{
	node prev = nullptr;
	node cur = l->head;
	node next = nullptr;

	while (cur != nullptr)
	{
		next = cur->next;
		cur->next = prev;
		prev = cur;
		cur = next;
	}
	l->tail = l->head;
	l->head = prev;

}
void removeElement(List*& l,int key)
{
	node cur = l->head;
	node prev = nullptr;

	while (cur != nullptr)
	{
		if (cur->key == key)
		{
			node del = cur;
			cur = cur->next;
			if (del == l->head)
			{
				l->head = l->head->next;
				delete del;
				if (l->head == nullptr)
				{
					l->head = l->tail = nullptr;
				}
			}
			else if (del == l->tail)
			{
				if (l->head == l->tail)
				{
					delete del;
					l->head = l->tail = nullptr;
				}
				else
				{
					prev->next = nullptr;
					l->tail = prev;
					delete del;
				}
			}
			else
			{
				prev->next = cur;
				delete del;
			}
		}
		else {
			prev = cur;
			cur = cur->next;
		}

	}
}
// Stack
struct Stack {
	List* list;
	int max;
	int size;
};

Stack iniStack(int n)
{
	Stack s{};
	s.list->head = nullptr;
	s.list->tail = nullptr;
	s.max = n;
	s.size = 0;
	return s;
}
bool isEmpty(Stack s)
{
	if (s.size == 0) return true;
	else return false;
}
bool isFull(Stack s)
{
	if (s.size == s.max) return true;
	else return false;
}
bool push(Stack& s, int data)
{
	if (isFull(s) == true) return false;
	else
	{
		addLast(s.list, data);
		s.size++;
		return true;
	}
}
bool pop(Stack& s, int data)
{
	if (isEmpty(s) == true) return false;
	if(s.list->head != s.list->tail)
	{
		node prev = s.list->head;
		while (prev->next != s.list->tail) prev = prev->next;
		node del = s.list->tail;
		prev->next = nullptr;
		s.list->tail = prev;
		delete del;
	}
	else {
		node del = s.list->head;
		s.list->head = s.list->head->next;
		delete del;

		if (s.list->head == nullptr)
		{
			s.list->head = s.list->tail = nullptr;
		}
	}
	s.size--;
	return true;
}
int top(Stack s)
{
	int res = -1;

	if (isEmpty(s) == false)
	{
		res = s.list->tail->key;
	}

	return res;
}




int main()
{
	List* l;
	iniList(l);
	int n;
	cout << "Nhap so phan tu cua dslk: ";
	cin >> n;
	makeList(l, n);
	printList(l);
	removeElement(l, 1);
	printList(l);
	delete l;
}