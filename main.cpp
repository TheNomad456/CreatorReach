
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

std::vector<std::string> loadContacts(const std::string& filename) {
    std::vector<std::string> contacts;
    std::ifstream file(filename);
    std::string line;

    if (!file.is_open()) {
        std::cerr << "Error: Unable to open " << filename << "\n";
        return contacts;
    }

    while (std::getline(file, line)) {
        if (!line.empty()) {
            contacts.push_back(line);
        }
    }

    return contacts;
}

int main() {
    std::cout << "=== CreatorReach ===\n";
    std::cout << "Content Creator Contact Manager\n\n";

    std::vector<std::string> contacts = loadContacts("contacts.txt");

    for (size_t i = 0; i < contacts.size(); i++) {
        std::cout << i + 1 << ". " << contacts[i] << "\n";
    }

    std::cout << "\nTotal entries: " << contacts.size() << "\n";

    return 0;
}
