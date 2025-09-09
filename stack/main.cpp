#include <iostream>
#include <string>
#include <stack>
#include <vector>
#include <cstring>
using namespace std;

//// cai dat bang mang mot chieu
//struct Stack {
//	int* list;
//	int max;
//	int size;
//};
//// ham khoi tao stack rong
//bool IniStack(Stack& s, int n) {
//	s.list = new int[n];
//	if (s.list == nullptr) {
//		return false;
//	}
//	s.max = n;
//	s.size = 0;
//	return true;
//}
//bool IsEmpty(Stack s) {
//		
//	if (s.size == 0) {
//		return true;
//	}
//	else {
//		return false;
//	}
//}
//bool IsFull(Stack s) {
//	if (s.size == s.max) {
//		return true;
//	}
//	else {
//		return false;
//	}
//}
//bool Push(Stack& s, int value) {
//	if (IsFull(s) == true) {
//		return false;
//	}
//	else {
//		s.list[s.size] = value;
//		s.size++;
//		return true;
//	}
//}
//bool Pop(Stack& s) {
//	if (IsEmpty(s) == true) {
//		return false;
//	}
//	else {
//		s.size--;
//		return true;
//	}
//}
//int Top(Stack s) {
//	if (IsEmpty(s) == true) {
//		return INT_MIN;
//	}
//	else {
//		int value = s.list[s.size - 1];
//		return value;
//	}
//}
//cai dat bang danh sach lien ket

struct Node
{
	char data;
	struct Node* next;
};
typedef Node* node;
struct Stack {
	node head;
	node tail;
	int max;
	int size;
};

void init(Stack& s, int n) {
	s.head = nullptr;
	s.tail = nullptr;
	s.max = n;
	s.size = 0;
}
 bool empty(Stack s) {

	if (s.size == 0) {
		return true;
	}
	else {
		return false;
	}
}
bool full(Stack s) {
	if (s.size == s.max) {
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

bool push(Stack& s, char value) {
	if (full(s) == true) {
		return false;
	}
	node newNode = CreatNode(value);
	if (empty(s) == true) {
		s.head = s.tail = newNode;
	}
	else {
		s.tail->next = newNode;
		s.tail = newNode;
	}
	s.size++;
	return true;
}
bool pop(Stack& s) {
	if (empty(s) == true) {
		return false;
	}
	if (s.head != s.tail) {
		node del = s.tail;
		node cur = s.head;
		while (cur->next != s.tail) {
			cur = cur->next;
		}
		cur->next = nullptr;
		s.tail = cur;
		delete del;
	}
	else {
		node del = s.head;
		s.head = s.head->next;
		delete del;
		if (s.head == nullptr) {
			s.head = s.tail = nullptr;
		}
	}
	s.size--;
	return true;
}
char top(Stack s) {
	if (empty(s) == true) {
		return -1;
	}
	char value = s.tail->data;
	return value;
}
void MakeStack(Stack& s,int n) {
	for (int i = 1;i <= n;i++) {
		push(s, i);
	}

}
bool checkParentheses(string expression) {
	stack<char> s;
	for (char c : expression) {
		if (c == '(') {
			s.push(c);
		}
		else if (c == ')') {
			if (s.empty() || s.top() != '(') {
				return false;
			}
			else {
				s.pop();
			}
		}
	}
	return s.empty();
}

void bt1(Stack& s,int n) {
	cout << "Nhap ket qua: " << endl;
	int number = 0;
	cout << "Nhap So luong: ";
	cin >> number;
	int result[50];
	cout << "Nhap Ket qua: ";
	cout << endl;
	for (int i = 0;i < number;i++) {
		cin >> result[i];
		
	}
	cout << endl;
	cout << "So luong: ";
	cout << number << endl;
	cout << "Ket qua: ";
	for (int i = 0;i < number;i++) {
		cout << result[i] << " ";

	}
	cout << endl << endl;

	if (result[0] == 1) {
		cout << "push";
	}
	else {
		int dis = result[0];

		for (int i = 0;i < dis;i++) {
			if (i == dis - 1) {
				cout << " push ";
			}
			else {
				cout << "push pop ";
			}
		}
	}
	for (int i = 1;i < number;i++) {
		if (result[i] == i + 1) {
			cout << " push ";
		}
		else {
			int dis = result[i] - result[i-1];

			for (int i = 0;i < dis;i++) {
				if (i == dis - 1) {
					cout << " push ";
				}
				else {
					cout << " push pop ";
				}
			}
		}
	}
}
stack<int> _push(int arr[], int n) {
	stack<int> result;
	for (int i = 0;i < n;i++) {
		result.push(arr[i]);
	}
	return result;
}
int spacepos(string s, int posstart) {
	int res = 0;
	res = s.find_first_of(" ", posstart);
	return res;
}
int UuTien(char c) {
	if (c == '^') {
		return 3;
	}
	else if (c == '/' || c == '*') {
		return 2;
	}
	else if (c == '+' || c == '-') {
		return 1;
	}
	else {
		return -1;
	}
}
int main() {
	/*int arr[100];
	int n = 0; cin >> n;
	for (int i = 0;i < n;i++) {
		cin >> arr[i];
	}
	stack<int> s = _push(arr, n);
	vector<int> temp;
	while (!s.empty()) {
		int top = s.top();
		temp.push_back(top);
		s.pop();
	}
	for (int i = 0;i < temp.size()-1;i++) {
		int min = temp[i];
		for (int j = i + 1;j < temp.size();j++) {
			if (temp[j] < min) {
				min = temp[j];
			}
		}
		temp[i] = min;
	}
	for (int i = 0;i < temp.size();i++) {
		cout << temp[i] << " ";
	}*/
	
	
	return 0;
}

