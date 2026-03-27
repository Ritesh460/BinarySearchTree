#include <iostream>
#include <cstring>
using namespace std;

//node structure
struct Node {
  int data;
  Node* left;
  Node* right;
  Node(int value) {
    data = value;
    left = nullptr;
    right = nullptr;
  }
};

//function prototypes
Node* insert(Node* root, int value);
Node* findMin(Node* root);
Node* deleteNode(Node* root, int value);
bool search(Node* root, int value);
void printTree(Node* root, int space, int indent);
//main function
int main () {
  Node* root = nullptr;
  int choice;
  int value;
  bool running = true;
  cout << "Binary Search Tree Program<GET READY>" << endl;
  while (running == true) {
    cout << endl;
    cout << "1. Insert" << endl;
    cout << "2. Delete" << endl;
    cout << "3. Search" << endl;
    cout << "4. Print Tree" << endl;
    cout << "5. Exit" << endl;
    cout << "Enter choice: ";
    cin >> choice;
    //choices
    if (choice == 1) {
      cout << "Enter number (1-999): ";
      cin >> value;
      root = insert(root, value);
    }
    else if (choice == 2) {
      cout << "Enter number to delete: ";
      cin >> value;
      root = deleteNode(root, value);
    }
    else if (choice == 3) {
      cout << "Enter number to search: ";
      cin >> value;
      bool found = search(root, value);
      if (found == true) {
        cout << "Found!" << endl;
      }
      else {
        cout << "Not found." << endl;
      }
    }
    else if (choice == 4) {
      cout << endl;
      cout << "Tree:" << endl;
      printTree(root, 0, 5);
      cout << endl;
    }
    else if (choice == 5) {
      running = false; 
    }
    else {
      cout << "Invalid choice." << endl;
    }
  }
  return 0;
}

//insertion function
Node* insert(Node* root, int value) {
  if (root == nullptr) {
    Node* newNode = new Node(value);
    return newNode;
  }

  if (value < root->data) {
    root->left = insert(root->left, value);
  }
  else if (value > root->data) {
    root->right = insert(root->right, value);
  }

  return root;
}

//finds minimum for deletion
Node* findMin(Node* root) {
  Node* current = root;

  while (current != nullptr && current->left != nullptr) {
    current = current->left;
  }

  return current;
}

//deletion function
Node* deleteNode(Node* root, int value) {
  if (root == nullptr) {
    return nullptr;
  }

  if (value < root->data) {
    root->left = deleteNode(root->left, value);
  }
  else if (value > root->data) {
    root->right = deleteNode(root->right, value);
  }
  else { //this is where node is found
    //no children
    if (root->left == nullptr && root->right == nullptr) {
      delete root;
      return nullptr;
    }
    //one child which is RIGHT
    else if (root->left == nullptr && root->right != nullptr) {
      Node* temp = root->right;
      delete root;
      return temp;
    }
    //one child which is LEFT
    else if (root->left != nullptr && root->right == nullptr) {
      Node* temp = root->left;
      delete root;
      return temp;
        }
    //two children
    else {
      Node* successor = findMin(root->right);
      root->data = successor->data;
      root->right = deleteNode(root->right, successor->data);
    }
  }
  return root;
}

//search function
bool search(Node* root, int value) {
  if (root == nullptr) {
    return false;
  }

  if (root->data == value) {
    return true;
  }
  else {
    if (value < root->data) {
      return search(root->left, value);
    }
    else {
      return search(root->right, value);
    }
  }
}

//print tree
void printTree(Node* root, int space, int indent) {
  if (root == nullptr) {
    return;
  }
  space += indent;
  printTree(root->right, space, indent);
  cout << endl;
  for (int i = indent; i < space; i = i + 1) {
    cout << " ";
  }
  cout << root->data << endl;
  printTree(root->left, space, indent);
}
