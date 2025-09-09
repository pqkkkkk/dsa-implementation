#include <iostream>
#include <stack>
using namespace std;

struct Node {
	int key;
	Node* left;
	Node* right;
};
typedef Node* node;
node createNode(int data)
{
	node p = new Node();
	p->key = data;
	p->left = nullptr;
	p->right = nullptr;

	return p;
}
void insert(node& root, int x)
{
	bool stop = false;
    node newNode = createNode(x);

	if (!root)
	{
		root = newNode;
		return;
	}

	node prev = nullptr;
	node temp = root;

	while (temp)
	{
		if (x < temp->key)
		{
			prev = temp;
			temp = temp->left;
			
		}
		else if (x > temp->key)
		{
			prev = temp;
			temp = temp->right;
		}
		else return;
	}

	if (x < prev->key) prev->left = newNode;
	else prev->right = newNode;
}
void preOrderTraversal_NLR(node root)
{
	if (!root) return;

	cout << root->key << " ";
	stack<node> node_stack;
	node_stack.push(root);
	while (!node_stack.empty())
	{
		node cur = node_stack.top();
		node_stack.pop();

		if (cur->right)
		{
			cout << cur->right->key << " ";
			node_stack.push(cur->right);
		}

		if (cur->left)
		{
			cout << cur->left->key << " ";
			node_stack.push(cur->left);
		}
		
	}

}
void inOrderTraversal_LNR(node root)
{
	if (!root) return;

	inOrderTraversal_LNR(root->left);
	cout << root->key << " ";
	inOrderTraversal_LNR(root->right);
}
void postOrderTraversall_LRN(node root)
{
	// cach nay khong biet dung khong
	/*if (!root) return;

	postOrderTraversall_LRN(root->left);
	if (root->right) cout << root->right->key << " ";
	cout << root->key << " ";*/
	
	if (!root) return;
	postOrderTraversall_LRN(root->left);
	postOrderTraversall_LRN(root->right);
	cout << root->key << " ";
}
int maxDepth(node root, int cur_depth)
{
	if (root == nullptr)
		return 0;
	int left_depth = maxDepth(root->left, cur_depth + 1);
	int right_depth = maxDepth(root->right, cur_depth + 1);

	return max(left_depth, right_depth);
}
void printLongestPath(node root)
{
	
}
int main()
{

}
