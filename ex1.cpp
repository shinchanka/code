#include <iostream>
using namespace std;

struct Book {
    string title;
    string author;
    float price;
    Book* left;
    Book* right;

    Book(string t, string a, float p) {
        title = t;
        author = a;
        price = p;
        left = right = NULL;
    }
};

// Insert Book (Sorted by Title)
Book* insert(Book* root, string title, string author, float price) {
    if (root == NULL)
        return new Book(title, author, price);

    if (title < root->title)
        root->left = insert(root->left, title, author, price);
    else if (title > root->title)
        root->right = insert(root->right, title, author, price);

    return root;
}

// Search Book by Title
Book* search(Book* root, string title) {
    if (root == NULL || root->title == title)
        return root;

    if (title < root->title)
        return search(root->left, title);

    return search(root->right, title);
}

// Display Catalog (Inorder = Sorted)
void display(Book* root) {
    if (root != NULL) {
        display(root->left);
        cout << "Title: " << root->title
             << ", Author: " << root->author
             << ", Price: " << root->price << endl;
        display(root->right);
    }
}

// Update Book Price
void update(Book* root, string title, float newPrice) {
    Book* book = search(root, title);
    if (book != NULL) {
        book->price = newPrice;
        cout << "Book updated successfully!\n";
    } else {
        cout << "Book not found!\n";
    }
}

int main() {
    Book* root = NULL;

    // Adding books
    root = insert(root, "C++ Programming", "Bjarne Stroustrup", 500);
    root = insert(root, "Data Structures", "Mark Allen", 450);
    root = insert(root, "Algorithms", "CLRS", 700);

    cout << "\n--- Book Catalog ---\n";
    display(root);

    cout << "\n--- Searching Book ---\n";
    Book* found = search(root, "Algorithms");
    if (found != NULL)
        cout << "Found: " << found->title << " by " << found->author << endl;
    else
        cout << "Book not found\n";

    cout << "\n--- Updating Price ---\n";
    update(root, "Algorithms", 750);

    cout << "\n--- Updated Catalog ---\n";
    display(root);

    return 0;
}