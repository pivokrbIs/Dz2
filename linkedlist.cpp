#include "header.hpp"

LinkedList::Node::Node(std::string d) : data(d), next(nullptr), prev(nullptr) {}

LinkedList::LinkedList(int t) : head(nullptr), tail(nullptr), size(0), type(t) {}

LinkedList::~LinkedList() { clear(); }

void LinkedList::updateCircularLinks() {
    if (type >= 3 && tail) tail->next = head;
    if (type == 4 && head) head->prev = tail;
}

void LinkedList::add(std::string val) {
    Node* newNode = new Node(val);
    if (!head) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        if (type >= 2) newNode->prev = tail;
        tail = newNode;
    }
    size++;
    updateCircularLinks();
}

bool LinkedList::remove(std::string val, bool all) {
    if (!head) return false;

    Node* current = head;
    Node* prev = nullptr;
    bool deleted = false;
    int visited = 0;

    while (visited < size || (type < 3 && current)) {
        if (current->data == val) {
            if (current == head) {
                head = current->next;
                if (head && type >= 2) head->prev = nullptr;
            } else if (current == tail) {
                tail = prev;
                if (tail) tail->next = (type >= 3 ? head : nullptr);
            } else {
                if (prev) prev->next = current->next;
                if (current->next && type >= 2)
                    current->next->prev = prev;
            }

            Node* toDelete = current;
            current = current->next;
            delete toDelete;
            size--;
            deleted = true;

            if (!all || size == 0) break;
            if (type < 3 && !current) break;
        } else {
            prev = current;
            current = current->next;
            visited++;
            if (type < 3 && !current) break;
        }
    }

    if (size > 0) updateCircularLinks();
    return deleted;
}

std::vector<int> LinkedList::find(std::string val) {
    std::vector<int> positions;
    if (!head) return positions;

    Node* current = head;
    for (int i = 0; i < size; i++) {
        if (current->data == val) positions.push_back(i);
        current = current->next;
    }
    return positions;
}

void LinkedList::clear() {
    if (!head) return;

    Node* current = head;
    for (int i = 0; i < size; i++) {
        Node* next = current->next;
        delete current;
        current = next;
    }
    head = tail = nullptr;
    size = 0;
}

void LinkedList::display() {
    if (!head) {
        std::cout << "List is empty!" << std::endl;
        return;
    }

    std::string typeNames[] = {"", "Singly linked list", "Doubly linked list",
                               "Circular singly linked list", "Circular doubly linked list"};
    std::cout << typeNames[type] << " [" << size << "]: ";

    Node* current = head;
    for (int i = 0; i < size; i++) {
        std::cout << current->data;
        if (i < size - 1) {
            if (type == 2 || type == 4) std::cout << " <-> ";
            else std::cout << " -> ";
        }
        current = current->next;
    }

    if (type >= 3) std::cout << " -> ...";
    std::cout << std::endl;
}

void LinkedList::saveToFile(std::string filename) {
    std::ofstream file(filename);
    if (!file) {
        std::cout << "Error writing to file!" << std::endl;
        return;
    }

    std::string markers[] = {"", ">", "<>", ">0", "<>0"};
    file << markers[type] << "\n";

    Node* current = head;
    for (int i = 0; i < size; i++) {
        file << current->data << (i < size-1 ? " " : "");
        current = current->next;
    }
    std::cout << "List saved to " << filename << std::endl;
}

bool LinkedList::loadFromFile(std::string filename) {
    if (head) {
        std::cout << "Error: list is not empty!" << std::endl;
        return false;
    }

    std::ifstream file(filename);
    if (!file) {
        std::cout << "Error reading file!" << std::endl;
        return false;
    }

    std::string fileType;
    file >> fileType;

    std::string markers[] = {"", ">", "<>", ">0", "<>0"};
    if (fileType != markers[type]) {
        std::cout << "Error: list type doesn't match!" << std::endl;
        return false;
    }

    std::string val;
    while (file >> val) add(val);

    std::cout << "List loaded from " << filename << std::endl;
    return true;
}

bool parseArgs(int argc, char* argv[], int& type, int& count, std::vector<std::string>& elements) {
    if (argc != 7) {
        std::cerr << "Usage: " << argv[0] << " -t <1-4> -c <number> -e <elements,separated,by,comma>\n";
        return false;
    }

    for (int i = 1; i < argc; i += 2) {
        std::string arg = argv[i];
        if (arg == "-t") type = std::stoi(argv[i+1]);
        else if (arg == "-c") count = std::stoi(argv[i+1]);
        else if (arg == "-e") {
            std::stringstream ss(argv[i+1]);
            std::string item;
            while (std::getline(ss, item, ',')) elements.push_back(item);
        }
        else {
            std::cerr << "Unknown parameter: " << arg << std::endl;
            return false;
        }
    }

    if (type < 1 || type > 4) {
        std::cerr << "Type must be 1-4\n";
        return false;
    }

    if (elements.size() != count) {
        std::cerr << "Number of elements doesn't match!\n";
        return false;
    }

    return true;
}

void showMenu(LinkedList& list) {
    int choice;
    std::string value, filename;

    do {
        std::cout << "\nMenu:\n"
                  << "1. Add\n2. Display\n3. Find\n"
                  << "4. Remove (first element)\n5. Remove (all elements)\n"
                  << "6. Clear\n7. Save\n8. Load\n0. Exit\nChoice: ";
        std::cin >> choice;

        switch(choice) {
            case 1:
                std::cout << "Value: "; std::cin >> value;
                list.add(value); break;
            case 2:
                list.display(); break;
            case 3:
                std::cout << "Search: "; std::cin >> value;
                {
                    auto pos = list.find(value);
                    if (pos.empty()) std::cout << "Not found\n";
                    else {
                        std::cout << "Positions: ";
                        for (int p : pos) std::cout << p << " ";
                        std::cout << std::endl;
                    }
                }
                break;
            case 4:
                std::cout << "Remove: "; std::cin >> value;
                if (!list.remove(value)) std::cout << "Not found\n";
                break;
            case 5:
                std::cout << "Remove all: "; std::cin >> value;
                list.remove(value, true); break;
            case 6:
                list.clear(); break;
            case 7:
                std::cout << "Filename: "; std::cin >> filename;
                list.saveToFile(filename); break;
            case 8:
                std::cout << "Filename: "; std::cin >> filename;
                list.loadFromFile(filename); break;
        }
    } while (choice != 0);
}