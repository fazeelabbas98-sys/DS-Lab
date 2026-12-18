
#include <iostream>
using namespace std;
struct Node {
    int data;
    Node* left;
    Node* right;
};
Node* createNode(int value) {
    Node* newNode = new Node();
    newNode->data =value;
    newNode->left =NULL;
    newNode->right = NULL;
    return newNode;
}
Node* insert(Node* root, int value) {
    if (root == NULL){
        return createNode(value);
    }
    if (value < root->data) {
        root->left = insert(root->left,value);
    }
    else if (value > root->data) {
        root->right = insert(root->right,value);
    }
    return root;
}
Node* findMin(Node* root) {
    if (root->left == NULL) {
        return root;
    }
    return findMin(root->left);
}
Node* deleteNode(Node* root,int key) {
    if (root == NULL) {
        return root;
    }
    if (key < root->data){
        root->left = deleteNode(root->left, key);
    }
    else if (key > root->data) {
        root->right = deleteNode(root->right, key);
    }
    else {
        if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        Node* temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }
    return root;
}
void inOrder(Node* root) {
    if (root == NULL) {
        return;
    }
    inOrder(root->left);
    cout << root->data << " ";
    inOrder(root->right);
}
int main() {
    Node* root = NULL;
    root = insert(root,50);
    root = insert(root,30);
    root = insert(root,70);
    root = insert(root,20);
    root = insert(root,40);
    root = insert(root,60);
    root = insert(root,80);
    cout <<"BST before deletion:";
    inOrder(root);
    int key;
    cout << "Enter value to delete:";
    cin >> key;
    root =deleteNode(root,key);
    cout <<"BST after deletion:";
    inOrder(root);
    return 0;
}
