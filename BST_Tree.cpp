#include "BST_tree.h"
#include <iostream>
#include <fstream>

using namespace std;

BST_tree::BST_tree() {
    Root = nullptr;
}

// Helper function to create new node
BST_node* createNode(const string& name, const string& address, int account_num, int password, int balance) {
    BST_node* newNode = new BST_node();
    newNode->name = name;
    newNode->address = address;
    newNode->account_num = account_num;
    newNode->password = password;
    newNode->balance = balance;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

void BST_tree::add_Account(const string& name, const string& address, int account_num, int password, int balance) {
    BST_node* newNode = createNode(name, address, account_num, password, balance);
    h.insert(account_num, password); // Store password in hash table

    if (Root == nullptr) {
        Root = newNode;
        return;
    }

    BST_node* current = Root;
    BST_node* parent = nullptr;

    while (current != nullptr) {
        parent = current;
        if (account_num < current->account_num)
            current = current->left;
        else
            current = current->right;
    }

    if (account_num < parent->account_num)
        parent->left = newNode;
    else
        parent->right = newNode;
}

BST_node* BST_tree::delete_Account(BST_node* root, int account_num) {
    if (!root) return nullptr;

    if (account_num < root->account_num) {
        root->left = delete_Account(root->left, account_num);
    } else if (account_num > root->account_num) {
        root->right = delete_Account(root->right, account_num);
    } else {
        if (!root->left && !root->right) {
            delete root;
            return nullptr;
        } else if (!root->left) {
            BST_node* temp = root->right;
            delete root;
            return temp;
        } else if (!root->right) {
            BST_node* temp = root->left;
            delete root;
            return temp;
        } else {
            BST_node* successor = root->right;
            while (successor->left)
                successor = successor->left;

            root->account_num = successor->account_num;
            root->name = successor->name;
            root->address = successor->address;
            root->balance = successor->balance;
            root->password = successor->password;

            root->right = delete_Account(root->right, successor->account_num);
        }
    }
    return root;
}

void BST_tree::withdraw(int account_num, int amount) {
    BST_node* node = search(Root, account_num);
    if (!node) {
        cout << "Account not found.\n";
        return;
    }
    if (node->balance < amount) {
        cout << "Insufficient balance.\n";
        return;
    }
    node->balance -= amount;
    cout << "Withdrawal successful. New balance: " << node->balance << "\n";
}

void BST_tree::deposit(int account_num, int amount) {
    BST_node* node = search(Root, account_num);
    if (!node) {
        cout << "Account not found.\n";
        return;
    }
    node->balance += amount;
    cout << "Deposit successful. New balance: " << node->balance << "\n";
}

void BST_tree::transfer(int from_account, int to_account, int amount) {
    BST_node* from = search(Root, from_account);
    BST_node* to = search(Root, to_account);

    if (!from || !to) {
        cout << "One or both accounts not found.\n";
        return;
    }
    if (from->balance < amount) {
        cout << "Insufficient balance to transfer.\n";
        return;
    }

    from->balance -= amount;
    to->balance += amount;

    cout << "Transfer successful.\n";
}

void BST_tree::editaccount_byAdmin() {
    int acc;
    cout << "Enter account number to edit: ";
    cin >> acc;

    BST_node* node = search(Root, acc);
    if (!node) {
        cout << "Account not found.\n";
        return;
    }

    cout << "Editing account #" << acc << "\n";
    cout << "Current Name: " << node->name << "\n";
    cout << "Enter new name: ";
    cin >> node->name;
    cout << "Enter new address: ";
    cin >> node->address;

    cout << "Updated successfully.\n";
}

void BST_tree::findMax(BST_node* root) {
    if (!root) return;
    while (root->right)
        root = root->right;
    cout << "Account with max number is: " << root->account_num << "\n";
}

BST_node* BST_tree::search(BST_node* root, int account_num) {
    if (!root || root->account_num == account_num)
        return root;
    if (account_num < root->account_num)
        return search(root->left, account_num);
    return search(root->right, account_num);
}

void BST_tree::printinfo(BST_node* root) {
    if (!root) return;
    printinfo(root->left);
    cout << "Account #: " << root->account_num
         << " | Name: " << root->name
         << " | Address: " << root->address
         << " | Balance: $" << root->balance << "\n";
    printinfo(root->right);
}

void BST_tree::transaction_history() {
    // Optional: You can keep a vector of strings for each account
    // or log to a file for simplicity.
    cout << "Transaction history feature is not implemented yet.\n";
}

void BST_tree::load_Server() {
    ifstream file("bank_data.txt");
    if (!file) return;

    string name, address;
    int account, pass, balance;

    while (file >> name >> address >> account >> pass >> balance) {
        add_Account(name, address, account, pass, balance);
    }
    file.close();
}

void BST_tree::update_server(BST_node* root) {
    ofstream file("bank_data.txt", ios::app);
    if (!file || !root) return;

    update_server(root->left);
    file << root->name << " " << root->address << " "
         << root->account_num << " " << root->password << " "
         << root->balance << "\n";
    update_server(root->right);
    file.close();
}
