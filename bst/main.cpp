#include <iostream>

using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) : data(value), left(nullptr), right(nullptr) {}
};
typedef Node* node;

Node* insertNode(Node* root, int value) {
  
    if (root == nullptr) {
        return new Node(value);
    }

   
    if (value < root->data) {
        root->left = insertNode(root->left, value);
    }
   
    else if (value > root->data) {
        root->right = insertNode(root->right, value);
    }

    
    return root;
}


void inOrderTraversal(Node* root) {
    if (root != nullptr) {
        inOrderTraversal(root->left);
        std::cout << root->data << " ";
        inOrderTraversal(root->right);
    }
}
node insert(node root,int value, char z)
{
    if (root == nullptr)
    {
        return new Node(value);
    }
    //if (value == root->data)
       // return root;
    if (z == 'L')
        root->left = insert(root->left, value, z);
    else if (z == 'R')
        root->right = insert(root->right, value, z);

    return root;
}

int main() {
    
    int n; cin >> n;
    node root = nullptr;

    for (int i = 0;i < n;i++)
    {
        int x, y;
        char z;
        cin >> x >> y >> z;

        if(i == 0)
            root = insert(root, x, z);
        root = insert(root, y, z);

    }
    inOrderTraversal(root);
    return 0;
}
