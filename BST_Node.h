#pragma once
#include <string>

class BST_Node {
public:
    BST_Node* left;
    BST_Node* right;
    std::string name;
    std::string address;
    int account_num;
    int password;
    int balance;

    // Default constructor
    BST_Node();

    // Parameterized constructor
    BST_Node(std::string name, std::string address, int account_num, int password, int balance);
};
