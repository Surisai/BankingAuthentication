#include "BST_Node.h"

BST_Node::BST_Node() {
    left = nullptr;
    right = nullptr;
    name = "";
    address = "";
    account_num = 0;
    password = 0;
    balance = 0;
}

BST_Node::BST_Node(std::string name, std::string address, int account_num, int password, int balance) {
    left = nullptr;
    right = nullptr;
    this->name = name;
    this->address = address;
    this->account_num = account_num;
    this->password = password;
    this->balance = balance;
}
