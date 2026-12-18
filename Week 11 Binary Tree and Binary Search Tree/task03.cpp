#include <iostream>
using namespace std;
struct Node {
    int data;
    Node* left;
    Node* right;
};
Node* createNode(int value){
    Node* newNode=new Node();
    newNode->data=value;
    newNode->left=NULL;
    newNode->righ =NULL;
    return newNode;
}
Node* insert(Node* root,int value) {
    if(root ==NULL){
        return createNode(value);
    }
    if(value < root->data){
        root->left=insert(root->left,value);
    }
    else if(value>root->data){
        root->right=insert(root->right,value);
    }
    return root;
}
void inOrder(Node* root){
    if (root ==NULL)
        return;

    inOrder(root->left);
    cout<< root->data <<" ";
    inOrder(root->right);
}
bool search(Node* root,int key) {
    if (root == NULL) {
        return false;
    }
    if (root->data ==key) {
        return true;
    }
    if (key < root->data) {
        return search(root->left,key);
    }
    else {
        return search(root->right,key);
    }
}
int main() {
    Node* root =NULL;
    root=insert(root,50);
    root=insert(root,30);
    root=insert(root,70);
    root=insert(root,20);
    root=insert(root,40);
    root=insert(root,60);
    root =insert(root,80);
    cout <<"BST elements:";
    inOrder(root);
    int key;
    cout << "Enter value to search:";
    cin >>key;
    if (search(root, key)) {
        cout << key <<"found in the BST";
    }
    else {
        cout <<key<<"not found in the BST";
    }
    return 0;
}
