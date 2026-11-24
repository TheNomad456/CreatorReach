
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <unordered_set>

struct Contact {
    int id;
    std::string address;
    std::string platform;
};

std::string trim(const std::string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");

    if (start == std::string::npos) {
        return "";
    }

    size_t end = text.find_last_not_of(" \t\r\n");

    return text.substr(start, end - start + 1);
}

std::string toLower(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(),
        [](unsigned char c) {
            return std::tolower(c);
        });

    return text;
}

bool isNumber(const std::string& text) {
    return !text.empty() &&
        std::all_of(text.begin(), text.end(),
            [](unsigned char c) {
                return std::isdigit(c) != 0;
            });
}

std::string detectPlatform(const std::string& address) {
    std::string text = toLower(address);

    if (text.find("bsky.social") != std::string::npos ||
        text.find("bsky.app") != std::string::npos) {
        return "Bluesky";
    }

    if (text.find("twitter.com/") != std::string::npos ||
        text.find("x.com/") != std::string::npos ||
        text.find(" - x") != std::string::npos) {
        return "X / Twitter";
    }

    if (text.find("instagram") != std::string::npos) {
        return "Instagram";
    }

    if (text.find("reddit.com") != std::string::npos ||
        text.find(" - reddit") != std::string::npos ||
        text.rfind("r/", 0) == 0 ||
        text.rfind("u/", 0) == 0) {
        return "Reddit";
    }

    if (text.find("tumblr.com") != std::string::npos) {
        return "Tumblr";
    }

    if (text.find("facebook.com") != std::string::npos) {
        return "Facebook";
    }

    if (text.find("youtube.com") != std::string::npos ||
        text.find("youtu.be") != std::string::npos) {
        return "YouTube";
    }

    if (text.find("twitch.tv") != std::string::npos) {
        return "Twitch";
    }

    size_t at = text.find('@');

    if (at != std::string::npos && at > 0 &&
        text.find('.', at) != std::string::npos) {
        return "Email";
    }

    if (text.find("https://") != std::string::npos ||
        text.find("http://") != std::string::npos ||
        text.find("www.") != std::string::npos) {
        return "Website";
    }

    return "Unknown";
}

std::vector<Contact> loadContacts(const std::string& filename) {
    std::vector<Contact> contacts;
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

        Contact contact;

        contact.id = static_cast<int>(contacts.size()) + 1;
        contact.address = line;
        contact.platform = detectPlatform(line);

        contacts.push_back(contact);
    }

    return contacts;
}

size_t removeDuplicates(std::vector<Contact>& contacts) {
    std::unordered_set<std::string> seen;
    std::vector<Contact> uniqueContacts;

    for (const auto& contact : contacts) {
        if (seen.insert(contact.address).second) {
            uniqueContacts.push_back(contact);
        }
    }

    size_t removed = contacts.size() - uniqueContacts.size();

    contacts = uniqueContacts;

    for (size_t i = 0; i < contacts.size(); i++) {
        contacts[i].id = static_cast<int>(i) + 1;
    }

    return removed;
}

int main() {
    std::cout << "=== CreatorReach ===\n";
    std::cout << "Content Creator Contact Manager\n\n";

    std::vector<Contact> contacts = loadContacts("contacts.txt");

    size_t originalCount = contacts.size();
    size_t duplicatesRemoved = removeDuplicates(contacts);

    for (const auto& contact : contacts) {
        std::cout << contact.id << ". "
                  << "[" << contact.platform << "] "
                  << contact.address << "\n";
    }

    std::cout << "\n=== Import Statistics ===\n";
    std::cout << "Imported contacts: " << originalCount << "\n";
    std::cout << "Duplicates removed: " << duplicatesRemoved << "\n";
    std::cout << "Unique entries: " << contacts.size() << "\n";

    return 0;
}
