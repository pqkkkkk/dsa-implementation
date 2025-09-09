#include <iostream>
#include <queue>
#include <stack>
using namespace std;

struct Node {
	int data;
	Node* left;
	Node* right;
};

typedef Node* node;

node GetNode(int data) {
	node newNode = new Node();
	if (!newNode) {
		cout << "Khong du bo nho";
		newNode = nullptr;
	}
	else {
		newNode->data = data;
		newNode->left = nullptr;
		newNode->right = nullptr;
	}
	return newNode;
}
node insertNode(node& root, int data) {
	if (root == nullptr) {
		root = GetNode(data);
		return root;
	}
	queue<node> q;
	q.push(root);
	while (!q.empty()) {
		node temp = q.front();
		q.pop();
		if (temp->left != nullptr) {
			q.push(temp->left);
		}
		else {
			temp->left = GetNode(data);
			return root;
		}
		if (temp->right != nullptr) {
			q.push(temp->right);
		}
		else {
			temp->right = GetNode(data);
			return root;
		}
	}
	
}
void inorderTraversal(node root) {
	if (root == nullptr) {
		return;
	}
	inorderTraversal(root->left);
	cout << root->data << " ";
	inorderTraversal(root->right);
}
void levelOrder(node root) {
	queue<node> q;
	q.push(root);
	while (!q.empty()) {
		node temp = q.front();
		q.pop();
		cout << temp->data << " ";
		if (temp->left != nullptr) {
			q.push(temp->left);
		}
		if (temp->right != nullptr) {
			q.push(temp->right);
		}
	}
}
int heightOfTree(node root) {
	if (root == nullptr) {
		return 0;
	}
	else {
		int lDepth = heightOfTree(root->left);
		int rDepth = heightOfTree(root->right);
		if (lDepth > rDepth) {
			return lDepth + 1;
		}
		else {
			return rDepth + 1;
		}
	}
}
void delDeepest(node& root, node d_node) {
	queue<node> q;
	q.push(root);
	node temp = nullptr;
	while (!q.empty()) {
		temp = q.front();
		q.pop();
		if (temp == d_node) {
			temp = nullptr;
			delete(d_node);
			return;
		}
		if (temp->right) {
			if (temp->right == d_node) {
				temp->right = nullptr;
				delete(d_node);
				return;
			}
			else {
				q.push(temp->right);
			}
		}
		if (temp->left) {
			if (temp->left == d_node) {
				temp->left = nullptr;
				delete(d_node);
				return;
			}
			else {
				q.push(temp->left);
			}
		}
	}
}
node deletion(node& root, int key) {
	if (root == nullptr) {
		return nullptr;
	}
	if (root->left == nullptr && root->right == nullptr) {
		if (root->data == key) {
			return nullptr;
		}
		else {
			return root;
		}
	}
	queue<node> q;
	q.push(root);
	node temp = nullptr;
	node key_node = nullptr;
	while (!q.empty()) {
		temp = q.front();
		q.pop();
		if (temp->data == key) {
			key_node = temp;
		}
		if (temp->left) {
			q.push(temp->left);
		}
		if (temp->right) {
			q.push(temp->right);
		}
	}
	if (key_node != nullptr) {
		int x = temp->data;
		delDeepest(root,temp);
		key_node->data = x;
	}
	return root;
}
//vector<int> findSpiral(Node* root) {
//	vector<int> res;
//	if (root->left == nullptr && root->right == nullptr) {
//		res.push_back(root->data);
//		return res;
//	}
//	res.push_back(root->data);
//	int turn = 0;
//	queue<Node*> q;
//	q.push(root);
//	Node* temp = nullptr;
//	while (!q.empty()) {
//		temp = q.front();
//		q.pop();
//		if (turn == 0) {
//			if (temp->left) {
//				res.push_back(temp->left->data);
//			}
//			if (temp->right) {
//				res.push_back(temp->right->data);
//				q.push(temp->right);
//			}
//			if (temp->left) {
//				q.push(temp->left);
//			}
//			turn = 1;
//			break;
//		}
//		if (turn == 1) {
//			if (temp->right) {
//				res.push_back(temp->right->data);
//			}
//			if (temp->left) {
//				res.push_back(temp->left->data);
//				q.push(temp->left);
//			}
//			if (temp->right) {
//				q.push(temp->right);
//			}
//			turn = 0;
//			break;
//		}
//		
//	}
//	return res;
//}
vector<int> findSpiral(node root) {
	vector<int> res;
	if (root == nullptr) {
		return res;
	}
	stack<Node*> s1;
	stack<Node*> s2;
	s1.push(root);
	while (!s1.empty() || !s2.empty()) {
		while (!s1.empty()) {
			Node* temp = s1.top();
			s1.pop();
			res.push_back(temp->data);
			if (temp->right) {
				s2.push(temp->right);
			}
			if (temp->left) {
				s2.push(temp->left);
			}
		}
		while (!s2.empty()) {
			Node* temp = s2.top();
			s2.pop();
			res.push_back(temp->data);
			if (temp->left) {
				s1.push(temp->left);
			}
			if (temp->right) {
				s1.push(temp->right);
			}
		}

	}
	return res;
}
vector<int> reverseLevelOrder(node root) {
	vector<int> res;
	if (root == nullptr) {
		return res;
	}
	stack<int> mid;
	queue<Node*> q;
	q.push(root);
	mid.push(root->data);
	while (!q.empty()) {
		Node* temp = q.front();
		q.pop();
		if (temp->right) {
			mid.push(temp->right->data);
			q.push(temp->right);
		}
		if (temp->left) {
			mid.push(temp->left->data);
			q.push(temp->left);
		}
	}
	while (!mid.empty()) {
		res.push_back(mid.top());
		mid.pop();
	}
	return res;
}
bool isBST(node root) {
	bool flag = true;
	queue<Node*> q;
	q.push(root);
	while (!q.empty() && flag == true) {
		Node* temp = q.front();
		q.pop();
		if (temp->right) {
			if (temp->right->data > temp->data) {
				q.push(temp->right);
			}
			else {
				flag = false;
			}
		}
		if (temp->left) {
			if (temp->left->data < temp->data) {
				q.push(temp->left);
			}
			else {
				flag = false;
			}
		}
	}
	return flag;
}
void IterativePreorder(node root) {
	if (root == nullptr) {
		return;
	}
	stack<Node*> s;
	s.push(root);
	while (!s.empty()) {
		Node* temp = s.top();
		cout << temp->data << " ";
		s.pop();
		if (temp->right) {
			s.push(temp->right);
		}
		if (temp->left) {
			s.push(temp->left);
		}
	}
}
void LeftBoundary(Node* root, vector<int>& res) {
	if (root == nullptr) {
		return;
	}
	if (root->left) {
		res.push_back(root->data);
		LeftBoundary(root->left,res);
	}
	else if (root->right) {
		res.push_back(root->data);
		LeftBoundary(root->right,res);
	}
}
void RightBoundary(Node* root, vector<int>& res) {
	if (root == nullptr) {
		return;
	}
	if (root->right) {
		RightBoundary(root, res);
		res.push_back(root->data);
	}
	else if (root->left) {
		RightBoundary(root->left, res);
		res.push_back(root->data);
	}
}
void PrintLeafs(Node* root, vector<int>& res) {
	if (root == nullptr) {
		return;
	}
	PrintLeafs(root->left,res);
	if (!(root->left) && !(root->right)) {
		res.push_back(root->data);
	}
	PrintLeafs(root->right,res);
}
vector<int> boundaryOfTree(Node* root) {
	vector<int> res;
	if (root == nullptr) {
		return res;
	}
	res.push_back(root->data);
	LeftBoundary(root, res);
	PrintLeafs(root->left,res);
	PrintLeafs(root->right,res);
	RightBoundary(root, res);
	return res;
}
int main() {
	node root = nullptr;
	insertNode(root, 10);
	insertNode(root, 9);
	insertNode(root, 30);
	insertNode(root, 8);
	insertNode(root, 60);
	insertNode(root, 50);
	cout << "inorderTravelsal: ";
	inorderTraversal(root); cout << endl;
	cout << "levelTravelsal: "; levelOrder(root); cout << endl;
	cout <<"height of tree: " <<  heightOfTree(root); cout << endl;
	vector<int> spiral = findSpiral(root);
	cout << "Spiral Travelsal: ";
	for (int i = 0;i < spiral.size();i++) {
		cout << spiral[i] << " ";
	}
	cout << endl;
	delete root;
	return 0;
 }