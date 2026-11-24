
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <unordered_set>

std::string trim(const std::string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");

    if (start == std::string::npos) {
        return "";
    }

    size_t end = text.find_last_not_of(" \t\r\n");

    return text.substr(start, end - start + 1);
}

bool isNumber(const std::string& text) {
    return !text.empty() &&
        std::all_of(text.begin(), text.end(),
            [](unsigned char c) {
                return std::isdigit(c) != 0;
            });
}

std::vector<std::string> loadContacts(const std::string& filename) {
    std::vector<std::string> contacts;
    std::ifstream file(filename);
    std::string line;

    if (!file.is_open()) {
        std::cerr << "Error: Unable to open " << filename << "\n";
        return contacts;
    }

    while (std::getline(file, line)) {
        line = trim(line);

        if (line.empty() || isNumber(line)) {
            continue;
        }

        contacts.push_back(line);
    }

    return contacts;
}

size_t removeDuplicates(std::vector<std::string>& contacts) {
    std::unordered_set<std::string> seen;
    std::vector<std::string> uniqueContacts;

    for (const auto& contact : contacts) {
        if (seen.insert(contact).second) {
            uniqueContacts.push_back(contact);
        }
    }

    size_t removed = contacts.size() - uniqueContacts.size();

    contacts = uniqueContacts;

    return removed;
}

int main() {
    std::cout << "=== CreatorReach ===\n";
    std::cout << "Content Creator Contact Manager\n\n";

    std::vector<std::string> contacts = loadContacts("contacts.txt");

    size_t originalCount = contacts.size();
    size_t duplicatesRemoved = removeDuplicates(contacts);

    for (size_t i = 0; i < contacts.size(); i++) {
        std::cout << i + 1 << ". " << contacts[i] << "\n";
    }

    std::cout << "\n=== Import Statistics ===\n";
    std::cout << "Imported contacts: " << originalCount << "\n";
    std::cout << "Duplicates removed: " << duplicatesRemoved << "\n";
    std::cout << "Unique entries: " << contacts.size() << "\n";

    return 0;
}
