#include <iostream>
#include <queue>
#include <string>
using namespace std;
//struct Queue {
//	int* list;
//	int max;
//	int size;
//};
//bool IniQueue(Queue& q, int n) {
//	q.list = new int[n];
//	if (q.list == nullptr) {
//		return false;
//	}
//	q.max = n;
//	q.size = 0;
//	return true;
//}
//bool IsEmpty(const Queue& q) {
//	if (q.size == 0) {
//		return true;
//	}
//	else {
//		return false;
//	}
//}
//bool IsFull(const Queue& q) {
//	if (q.size == q.max) {
//		return true;
//	}
//	else {
//		return false;
//	}
//}
//bool Push(Queue& q, int value) {
//	if (IsFull(q) == true) {
//		return false;
//	}
//	else {
//		q.list[q.size] = value;
//		q.size++;
//		return true;
//	}
//}
//bool Pop(Queue& q) {
//	if (IsEmpty(q) == true) {
//		return false;
//	}
//	else {
//		for (int i = 0;i < q.size;i++) {
//			q.list[i] = q.list[i + 1];
//		}
//		q.size--;
//	}
//}
//int Front(Queue q) {
//	if (IsEmpty(q) == true) {
//		return INT_MIN;
//	}
//	else {
//		return q.list[0];
//	}
//
struct Node {
	char data;
	Node* next;
};
typedef Node* node;
struct Queue {
	node head;
	node tail;
	int max;
	int size;
};
void IniQueue(Queue& q, int n) {
	q.head = nullptr;
	q.tail = nullptr;
	q.max = n;
	q.size = 0;
}
bool IsEmpty(const Queue& q) {

	if (q.size == 0) {
		return true;
	}
	else {
		return false;
	}
}
bool IsFull(Queue q) {
	if (q.size == q.max) {
		return true;
	}
	else {
		return false;
	}
}
node CreatNode(char value) {
	node newNode = new Node;
	if (newNode == nullptr) {
		cout << "khong du vung nho" << endl;
		return nullptr;
	}
	newNode->data = value;
	newNode->next = nullptr;
	return newNode;
}
bool Push(Queue& q,char value) {
	if (IsFull(q) == true) {
		return false;
	}
	else {
		node newNode = CreatNode(value);
		if (IsEmpty(q) == true) {
			 q.head = q.tail = newNode;
		}
		else {
			q.tail->next = newNode;
			q.tail = newNode;
		}
		q.size++;
		return true;
	}
}
bool Pop(Queue& q) {
	if (IsEmpty(q) == true) {
		return false;
	}
	node del = q.head;
	q.head = q.head->next;
	delete del;
	if (q.head = nullptr) {
		q.head = q.tail = nullptr;
	}
	q.size--;
	return false;
}
char Front(const Queue& q) {
	if (IsEmpty(q) == true) {
		return -1;
	}
	char top = q.head->data;
	return top;
}
//int bt1(Queue& q,int value) {
//	if (q.size < 2) {
//		if (q.size == 0) {
//			Push(q, value);
//			return INT_MIN;
//		}
//		if (q.size == 1) {
//			if (value > q.head->data) {
//				node newNode = CreatNode(value);
//				newNode->next = q.head;
//				q.head = newNode;
//				q.size++;
//				return INT_MIN;
//			}
//			else {
//				Push(q, value);
//				return INT_MIN;
//			}
//		}
//		if (q.size == 2) {
//			node newNode = CreatNode(value);
//			if (value > q.head->data) {
//
//				newNode->next = q.head;
//				q.head = newNode;
//				q.size++;
//				return INT_MIN;
//			}
//			else if (value < q.tail->data) {
//				Push(q, value);
//				return INT_MIN;
//			}
//			else {
//				newNode->next = q.tail;
//				q.head->next = newNode;
//				q.size++;
//				return INT_MIN;
//			}
//		}
//		
//	}
//	
//	else {
//		node newNode = CreatNode(value);
//		if (q.size == 2) {
//			
//			if (value > q.head->data) {
//
//				newNode->next = q.head;
//				q.head = newNode;
//				q.size++;
//				
//			}
//			else if (value < q.tail->data) {
//				Push(q, value);
//				
//			}
//			else {
//				newNode->next = q.tail;
//				q.head->next = newNode;
//				q.size++;
//				
//			}
//		}
//		else {
//			if (value > q.head->data) {
//
//				newNode->next = q.head;
//				q.head = newNode;
//				q.size++;
//			}
//			else if (value < q.tail->data) {
//				Push(q, value);
//			}
//			else {
//				node newNode = CreatNode(value);
//				for (node p = q.head;p->next != nullptr;p = p->next) {
//					if (value <= p->data && value >= p->next->data) {
//						newNode->next = p->next;
//						p->next = newNode;
//						q.size++;
//						break;
//					}
//				}
//			}
//		}
//		int n1 = q.head->data;
//
//		int n2 = q.head->next->data;
//		int n3 = q.head->next->next->data;
//		return n1 + n2 + n3;
//	}
//	
//}
//Queue MakeQueue(node cur, Queue a) {
//	Queue q;
//	IniQueue(q, 10);
//
//	for (node p1 = a.head;p1->next != cur;p1 = p1->next) {
//		if (q.size == 0) {
//			if (p1->data < cur->data) {
//				Push(q, p1->data);
//			}
//		}
//		else {
//			if (p1->data < Front(q) && p1->data < cur->data) {
//				Push(q, p1->data);
//			}
//			else {}
//		}
//	}
//	return q;
//}
//
//	    
//
//void bt2(Queue a, Queue & b) {
//	for (node p = a.head;p != nullptr;p = p->next) {
//		Queue temp = MakeQueue(p,a);
//		Push(b, Front(temp));
//	}
//	
//}
void bt3(string s,Queue& re,Queue& q) {
	/*Queue q;
	IniQueue(q, s.length());*/
	for (int i = 0;i < s.length();i++) {
		if (i == 0) {
			Push(re, s[i]);
			Push(q, s[i]);
		}
		else {
			if (IsEmpty(q) == true) {
				Push(q, s[i]);
				Push(re, s[i]);
			}
			else if (s[i] == Front(q)) {
				Pop(q);
				Push(re, '#');
			}
			else {
				Push(q, s[i]);
				Push(re, Front(q));
			}
		}
	}
}
int main() {
	/*Queue q;
	int n = 0;
	cout << "Nhap so phan tu toi da cua hang doi: ";
	cin >> n;
	cout << endl;
	IniQueue(q,n);
	int a = 0;
	cout << "Nhap so phan tu cua hang doi: ";
	cin >> a;
	for (int i = 0;i < a;i++) {
		int x = 0;
		cout << "Nhap phan tu can them vao: ";
		cin >> x;
		cout << "Ket qua: " << bt1(q, x) << endl;
	}
	delete q.head;*/
	/*delete q.tail;*/
	string s = " ";
	cout << "Nhap chuoi: ";
	getline(cin, s);
	cout << endl;
	Queue re;
	IniQueue(re, s.length());
	Queue q;
	IniQueue(q, s.length());
	bt3(s, re,q);
	for (node p = re.head;p != nullptr;p = p->next) {
		cout << p->data;
	}
	delete re.head;
	

	return 0;
}

