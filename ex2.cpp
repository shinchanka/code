#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *left, *right;
    bool lthread, rthread;
};

Node* insert(Node* root, int key) {
    Node *ptr = root;
    Node *parent = NULL;

    while (ptr != NULL) {
        if (key == ptr->data) {
            cout << "Duplicate key not allowed\n";
            return root;
        }

        parent = ptr;

        if (key < ptr->data) {
            if (!ptr->lthread)
                ptr = ptr->left;
            else
                break;
        } else {
            if (!ptr->rthread)
                ptr = ptr->right;
            else
                break;
        }
    }

    Node* newNode = new Node;
    newNode->data = key;
    newNode->lthread = true;
    newNode->rthread = true;

    if (parent == NULL) {
        root = newNode;
        newNode->left = NULL;
        newNode->right = NULL;
    }
    else if (key < parent->data) {
        newNode->left = parent->left;
        newNode->right = parent;
        parent->lthread = false;
        parent->left = newNode;
    }
    else {
        newNode->left = parent;
        newNode->right = parent->right;
        parent->rthread = false;
        parent->right = newNode;
    }

    return root;
}

Node* inorderSuccessor(Node* ptr) {
    if (ptr->rthread)
        return ptr->right;

    ptr = ptr->right;
    while (!ptr->lthread)
        ptr = ptr->left;

    return ptr;
}

void inorder(Node* root) {
    if (root == NULL) {
        cout << "Tree is empty\n";
        return;
    }

    Node* ptr = root;

    while (!ptr->lthread)
        ptr = ptr->left;

    while (ptr != NULL) {
        cout << ptr->data << " ";
        ptr = inorderSuccessor(ptr);
    }
}

bool search(Node* root, int key) {
    Node* ptr = root;

    while (ptr != NULL) {
        if (key == ptr->data)
            return true;

        if (key < ptr->data) {
            if (!ptr->lthread)
                ptr = ptr->left;
            else
                return false;
        } else {
            if (!ptr->rthread)
                ptr = ptr->right;
            else
                return false;
        }
    }
    return false;
}

void display(Node* root) {
    cout << "\nInorder Display: ";
    inorder(root);
    cout << endl;
}

int main() {
    Node* root = NULL;
    int choice, value;

    do {
        cout << "\n1. Insert";
        cout << "\n2. Inorder Traversal";
        cout << "\n3. Search";
        cout << "\n4. Display";
        cout << "\n5. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                cout << "Enter value: ";
                cin >> value;
                root = insert(root, value);
                break;

            case 2:
                cout << "Inorder: ";
                inorder(root);
                cout << endl;
                break;

            case 3:
                cout << "Enter value to search: ";
                cin >> value;
                if (search(root, value))
                    cout << "Found\n";
                else
                    cout << "Not Found\n";
                break;

            case 4:
                display(root);
                break;

            case 5:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice\n";
        }

    } while (choice != 5);

    return 0;
}