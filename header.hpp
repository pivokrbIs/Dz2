#ifndef DZ2_HEADER_HPP
#define DZ2_HEADER_HPP

#include "bits/stdc++.h"

class LinkedList {
private:
    struct Node {
        std::string data;
        Node* next;
        Node* prev;
        Node(std::string d);
    };

    Node* head;
    Node* tail;
    int size;
    int type;

    void updateCircularLinks();

public:
    LinkedList(int t);
    ~LinkedList();

    void add(std::string val);
    bool remove(std::string val, bool all = false);
    std::vector<int> find(std::string val);
    void clear();
    void display();
    void saveToFile(std::string filename);
    bool loadFromFile(std::string filename);

    bool isEmpty() const { return size == 0; }
    int getSize() const { return size; }
    int getType() const { return type; }
};

bool parseArgs(int argc, char* argv[], int& type, int& count, std::vector<std::string>& elements);
void showMenu(LinkedList& list);

#endif //DZ2_HEADER_HPP