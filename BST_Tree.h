#pragma once
#include "BST_Node.h"
#include "Hashtable.h"
#include <vector>
#include <string>

class BST_Tree {
    std::vector<int> v; // used in findMax

public:
    BST_Tree();
    Hashtable h; // assuming you have this implemented already
    BST_Node* Root = nullptr;

    void add_Account(std::string name, std::string address, int account_num, int password, int balance);
    BST_Node* delete_Account(BST_Node*, int);
    void withdraw(int account_num, int amount);
    void deposit(int account_num, int amount);
    void editaccount_byAdmin();
    void transfer(int from_acc, int to_acc, int amount);
    void transaction_history();
    void findMax(BST_Node*);
    void load_Server();
    void update_server(BST_Node*);
    BST_Node* search(BST_Node*, int);
    void printinfo(BST_Node*);
};
