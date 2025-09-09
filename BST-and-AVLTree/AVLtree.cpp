#include <iostream>
#include <stack>

// avl tree
using namespace std;
struct Node {
	int key;
	Node* left;
	Node* right;
	int height;
};
typedef Node* node;
node createNode(int data)
{
	node p = new Node();
	p->key = data;
	p->height = 1;
	p->left = nullptr;
	p->right = nullptr;
	return p;
}
bool getBalance(node cur)
{
	if (cur == nullptr) return 0;

	return height(cur->left) - height(cur->right);
}
int height(node n)
{
	if (n == nullptr) return 0;
	return n->height;
}
node rightRotate(node& x)
{
	node y = x->left;
	node T2 = y->right;

	y->right = x;
	x->left = T2;

	y->height = max(height(y->left), height(y->right)) + 1;
	x->height = max(height(x->left), height(x->right)) + 1;

	return y;
}
node leftRotate(node& x)
{
	node y = x->right;
	node T2 = y->left;
	y->left = x;
	x->right = T2;

	y->height = max(height(y->left), height(y->right)) + 1;
	x->height = max(height(x->left), height(x->right)) + 1;

	return y;
}
node insert(node cur, int key)
{
	if (cur == nullptr)
		return (createNode(key));

	if (key < cur->key)
		cur->left = insert(cur->left, key);
	else if (key > cur->key)
		cur->right = insert(cur->right, key);
	else
		return cur;

	cur->height = 1 + max(cur->left->height , cur->right->height);
	int balance = getBalance(cur);

	if (balance > 1 && key < cur->left->key)
		return rightRotate(cur);
	if (balance < -1 && key > cur->right->key)
		return leftRotate(cur);
	if (balance > 1 && key > cur->left->key)
	{
		cur->left = rightRotate(cur->left);
		return rightRotate(cur);
	}
	if (balance < -1 && key < cur->right->key)
	{
		cur->right = leftRotate(cur->right);
		return leftRotate(cur);
	}

	return cur;
}
node minValueNode(node cur)
{
	if (cur == nullptr)
		return 0;
	node res = cur;

	while (res != nullptr)
		res = res->left;
	
	return res;
}
node deleteNode(Node* root, int key)
{
	if (root == nullptr)
		return root;
	if (key < root->key)
		root->left = deleteNode(root->left, key);
	else if (key > root->key)
		root->right = deleteNode(root->right, key);
	else
	{
		if (root->left == nullptr || root->right == nullptr)
		{
			node temp = root->left ? root->left : root->right;

			if (temp == nullptr)
			{
				temp = root;
				root = nullptr;
			}
			else
			{
				*root = *temp;
			}

			free(temp);
		}
		else
		{
			node minNode = minValueNode(root->right);
			root->key = minNode->key;
			deleteNode(root->right, minNode->key);
		}
	}

	if(root == nullptr)
		return root;

	root->height = 1 + max(root->left->height, root->right->height);

	int balance = getBalance(root);

	if (balance > 1 && getBalance(root->left) >= 0)
		return rightRotate(root);
	if (balance > 1 && getBalance(root->left) < 0)
	{
		root->left = leftRotate(root->left);
		return rightRotate(root);
	}
	if (balance < -1 && getBalance(root->right) <= 0)
		return leftRotate(root);
	if (balance < -1 && getBalance(root->right) > 0)
	{
		root->right = rightRotate(root->right);
		return leftRotate(root);
	}

	return root;

}
int main()
{

}
