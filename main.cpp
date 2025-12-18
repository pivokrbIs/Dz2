#include "header.hpp"

int main(int argc, char* argv[]) {
    int type = 1;
    int count = 0;
    std::vector<std::string> elements;

    if (argc != 1) {
        if (!parseArgs(argc, argv, type, count, elements)) return 1;
    } else {
        std::cout << "No command line arguments provided. Using default values." << std::endl;
        std::cout << "Enter list type (1-4): ";
        std::cin >> type;
        std::cout << "Enter number of elements: ";
        std::cin >> count;
        std::cout << "Enter " << count << " elements separated by comma: ";
        std::string input;
        std::cin.ignore();
        std::getline(std::cin, input);
        std::stringstream ss(input);
        std::string item;
        while (std::getline(ss, item, ',')) {
            elements.push_back(item);
        }

        if (elements.size() != count) {
            std::cerr << "Number of elements doesn't match!\n";
            return 1;
        }
    }

    LinkedList list(type);

    for (auto& el : elements) list.add(el);

    std::cout << "List created. Elements: " << count << std::endl;
    list.display();

    showMenu(list);

    return 0;
}