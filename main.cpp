
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <unordered_set>
#include <map>

struct ContactMethod {
    std::string platform;
    std::string address;
};

struct Contact {
    int id;
    std::string name;
    std::vector<ContactMethod> methods;
    std::string originalEntry;
};

class SortingStrategy {
public:
    virtual void sort(
        std::vector<Contact>& contacts
    ) const = 0;

    virtual ~SortingStrategy() = default;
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

std::string getDisplayName(const Contact& contact) {
    if (!contact.name.empty()) {
        return contact.name;
    }

    if (!contact.methods.empty()) {
        return contact.methods.front().address;
    }

    return "Unknown creator";
}


class AlphabeticalSort : public SortingStrategy {
public:
    void sort(
        std::vector<Contact>& contacts
    ) const override {

        std::stable_sort(
            contacts.begin(),
            contacts.end(),
            [](const Contact& a, const Contact& b) {
                return toLower(getDisplayName(a)) <
                       toLower(getDisplayName(b));
            }
        );
    }
};


class PlatformSort : public SortingStrategy {
public:
    void sort(
        std::vector<Contact>& contacts
    ) const override {

        std::stable_sort(
            contacts.begin(),
            contacts.end(),
            [](const Contact& a, const Contact& b) {

                std::string platformA =
                    a.methods.empty()
                    ? "Unknown"
                    : a.methods.front().platform;

                std::string platformB =
                    b.methods.empty()
                    ? "Unknown"
                    : b.methods.front().platform;

                if (platformA == platformB) {
                    return toLower(getDisplayName(a)) <
                           toLower(getDisplayName(b));
                }

                return platformA < platformB;
            }
        );
    }
};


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

std::vector<std::string> splitContactMethods(
    const std::string& text) {

    std::vector<std::string> methods;
    size_t start = 0;

    while (start < text.size()) {
        size_t slash = text.find(" / ", start);
        size_t dash = text.find(" - ", start);
        size_t separator = slash;

        if (dash != std::string::npos) {
            std::string remaining = trim(text.substr(dash + 3));

            bool looksLikeContact =
                remaining.find('@') != std::string::npos ||
                remaining.find(".com/") != std::string::npos ||
                remaining.find("bsky.social") != std::string::npos ||
                remaining.find("bsky.app/") != std::string::npos ||
                remaining.find("https://") != std::string::npos ||
                remaining.find("http://") != std::string::npos ||
                remaining.rfind("r/", 0) == 0 ||
                remaining.rfind("u/", 0) == 0;

            if (looksLikeContact &&
                (separator == std::string::npos ||
                 dash < separator)) {
                separator = dash;
            }
        }

        if (separator == std::string::npos) {
            std::string method = trim(text.substr(start));

            if (!method.empty()) {
                methods.push_back(method);
            }

            break;
        }

        std::string method =
            trim(text.substr(start, separator - start));

        if (!method.empty()) {
            methods.push_back(method);
        }

        start = separator + 3;
    }

    return methods;
}

Contact parseContact(const std::string& line, int id) {
    Contact contact;

    contact.id = id;
    contact.originalEntry = line;

    std::string content = line;

    // Extract an optional name from trailing parentheses.
    size_t nameStart = content.rfind('(');

    if (nameStart != std::string::npos &&
        content.back() == ')') {

        contact.name = trim(content.substr(
            nameStart + 1,
            content.size() - nameStart - 2));

        content = trim(content.substr(0, nameStart));
    }

    // Extract individual contact methods.
    std::vector<std::string> addresses =
        splitContactMethods(content);

    for (const auto& address : addresses) {
        ContactMethod method;

        method.address = address;
        method.platform = detectPlatform(address);

        contact.methods.push_back(method);
    }

    return contact;
}

std::vector<Contact> loadContacts(
    const std::string& filename) {

    std::vector<Contact> contacts;
    std::ifstream file(filename);
    std::string line;

    if (!file.is_open()) {
        std::cerr << "Error: Unable to open "
                  << filename << "\n";

        return contacts;
    }

    while (std::getline(file, line)) {
        line = trim(line);

        if (line.empty() || isNumber(line)) {
            continue;
        }

        contacts.push_back(
            parseContact(
                line,
                static_cast<int>(contacts.size()) + 1
            )
        );
    }

    return contacts;
}

size_t removeDuplicates(std::vector<Contact>& contacts) {
    std::unordered_set<std::string> seen;
    std::vector<Contact> uniqueContacts;

    for (const auto& contact : contacts) {
        if (seen.insert(contact.originalEntry).second) {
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

void displayContacts(const std::vector<Contact>& contacts) {
    for (const auto& contact : contacts) {
        std::cout << contact.id << ". ";

        if (!contact.name.empty()) {
            std::cout << contact.name;
        }
        else if (!contact.methods.empty()) {
            std::cout << contact.methods.front().address;
        }
        else {
            std::cout << "Unknown creator";
        }

        std::cout << "\n";

        for (const auto& method : contact.methods) {
            std::cout << "   [" << method.platform << "] "
                      << method.address << "\n";
        }

        std::cout << "\n";
    }
}

size_t countContactMethods(
    const std::vector<Contact>& contacts) {

    size_t total = 0;

    for (const auto& contact : contacts) {
        total += contact.methods.size();
    }

    return total;
}


void displayMenu() {
    std::cout << "\n========================================\n";
    std::cout << "             CREATORREACH\n";
    std::cout << "     Content Creator Contact Manager\n";
    std::cout << "========================================\n\n";

    std::cout << "1. Display all creators\n";
    std::cout << "2. Display contact statistics\n";
    std::cout << "3. Sort creators\n";
    std::cout << "4. Filter by platform\n";
    std::cout << "5. Generate outreach message\n";
    std::cout << "0. Exit application\n";

    std::cout << "\nSelect an option: ";
}


void displayStatistics(
    const std::vector<Contact>& contacts,
    size_t originalCount,
    size_t duplicatesRemoved) {

    std::cout << "\n=== Import Statistics ===\n";

    std::cout << "Imported entries: "
              << originalCount << "\n";

    std::cout << "Duplicates removed: "
              << duplicatesRemoved << "\n";

    std::cout << "Unique entries: "
              << contacts.size() << "\n";

    std::cout << "Total contact methods: "
              << countContactMethods(contacts) << "\n";

    std::map<std::string, size_t> platformCounts;

    for (const auto& contact : contacts) {
        for (const auto& method : contact.methods) {
            platformCounts[method.platform]++;
        }
    }

    std::cout << "\n=== Platform Statistics ===\n";

    for (const auto& entry : platformCounts) {
        std::cout << entry.first << ": "
                  << entry.second << "\n";
    }
}


void sortContacts(std::vector<Contact>& contacts) {
    std::cout << "\n=== Sorting Options ===\n";
    std::cout << "1. Alphabetical sorting\n";
    std::cout << "2. Sort by platform\n";
    std::cout << "0. Return to main menu\n";
    std::cout << "\nSelect a sorting method: ";

    std::string choice;

    if (!std::getline(std::cin, choice)) {
        return;
    }

    choice = trim(choice);

    AlphabeticalSort alphabeticalStrategy;
    PlatformSort platformStrategy;

    const SortingStrategy* strategy = nullptr;

    if (choice == "1") {
        strategy = &alphabeticalStrategy;
    }
    else if (choice == "2") {
        strategy = &platformStrategy;
    }
    else if (choice == "0") {
        return;
    }
    else {
        std::cout << "\nInvalid sorting option.\n";
        return;
    }

    strategy->sort(contacts);

    std::cout << "\nContacts sorted successfully!\n\n";

    displayContacts(contacts);
}


void filterByPlatform(const std::vector<Contact>& contacts) {
    std::map<std::string, size_t> platformCounts;

    for (const auto& contact : contacts) {
        for (const auto& method : contact.methods) {
            platformCounts[method.platform]++;
        }
    }

    std::vector<std::string> platforms;

    std::cout << "\n=== Filter by Platform ===\n";

    for (const auto& entry : platformCounts) {
        platforms.push_back(entry.first);

        std::cout << platforms.size() << ". "
                  << entry.first << " ("
                  << entry.second << " contact methods)\n";
    }

    std::cout << "0. Return to main menu\n";
    std::cout << "\nSelect a platform: ";

    std::string choice;

    if (!std::getline(std::cin, choice)) {
        return;
    }

    choice = trim(choice);

    if (choice == "0") {
        return;
    }

    std::string selectedPlatform;

    for (size_t i = 0; i < platforms.size(); i++) {
        if (choice == std::to_string(i + 1)) {
            selectedPlatform = platforms[i];
            break;
        }
    }

    if (selectedPlatform.empty()) {
        std::cout << "\nInvalid platform selection.\n";
        return;
    }

    std::vector<Contact> filteredContacts;

    for (const auto& contact : contacts) {
        for (const auto& method : contact.methods) {
            if (method.platform == selectedPlatform) {
                filteredContacts.push_back(contact);
                break;
            }
        }
    }

    std::cout << "\n=== " << selectedPlatform
              << " Creators ===\n\n";

    displayContacts(filteredContacts);

    std::cout << "Matching creators: "
              << filteredContacts.size() << "\n";
}


std::string generateMessage(
    const std::string& platform,
    const std::string& creatorName,
    const std::string& gameTitle,
    const std::string& gameLink) {

    std::string greeting = creatorName.empty()
        ? "Hi there!"
        : "Hi " + creatorName + "!";

    std::string link = gameLink.empty()
        ? ""
        : "\n\nGame link: " + gameLink;

    if (platform == "Email") {
        return
            "Subject: Indie psychological thriller - " +
            gameTitle + "\n\n" +

            greeting + "\n\n" +

            "I'm an independent game developer working on " +
            gameTitle + ", a text-based, choice-driven "
            "psychological thriller with a branching narrative "
            "and multiple endings.\n\n"

            "Every decision influences how the story unfolds, "
            "encouraging players to explore different paths "
            "and outcomes.\n\n"

            "I thought the game might be a good fit for your "
            "content and wanted to ask if you would be "
            "interested in checking it out.\n\n"

            "I'd be happy to share more information and "
            "provide a review key when available." +

            link + "\n\n"

            "Thank you for your time!\n\n"
            "Best regards,\n"
            "[Developer Name]";
    }

    if (platform == "X / Twitter") {
        return
            greeting + " I'm developing " + gameTitle +
            ", a text-based psychological thriller where "
            "your choices shape the story and unlock "
            "multiple endings. Would you be interested "
            "in checking it out?" + link;
    }

    if (platform == "Bluesky") {
        return
            greeting + " I'm an indie developer working on " +
            gameTitle + ", a text-based, choice-driven "
            "psychological thriller with branching paths "
            "and multiple endings. Thought it might be "
            "something you'd enjoy exploring!" + link;
    }

    if (platform == "Instagram") {
        return
            greeting + "\n\n"

            "I'm an indie game developer working on " +
            gameTitle + ", a text-based psychological "
            "thriller where player choices shape the "
            "story and lead to different endings.\n\n"

            "Would you be interested in checking it out? "
            "I'd love to share more details with you!" + link;
    }

    if (platform == "Reddit") {
        return
            greeting + "\n\n"

            "I'm an independent developer working on " +
            gameTitle + ", a text-based, choice-driven "
            "psychological thriller focused on branching "
            "storylines, decision-making and multiple endings.\n\n"

            "I wanted to ask whether this type of game "
            "might be relevant to your content. "
            "I'd be happy to share more information "
            "if you're interested." + link;
    }

    if (platform == "Tumblr") {
        return
            greeting + "\n\n"

            "I'm developing " + gameTitle +
            ", an interactive, text-based psychological "
            "thriller where your decisions determine "
            "how the story unfolds and which ending "
            "you discover.\n\n"

            "I thought it might be something you'd enjoy. "
            "Let me know if you'd like to hear more!" + link;
    }

    if (platform == "Website") {
        return
            greeting + "\n\n"

            "I'm an independent game developer reaching "
            "out regarding " + gameTitle +
            ", a text-based, choice-driven psychological "
            "thriller featuring a branching narrative "
            "and multiple endings.\n\n"

            "I would love to explore the possibility "
            "of having the game featured in your content.\n\n"

            "Please let me know if you would be "
            "interested in receiving further information." +

            link + "\n\n"

            "Thank you for your consideration.";
    }

    return
        greeting + "\n\n"

        "I'm an independent developer working on " +
        gameTitle + ", a text-based, choice-driven "
        "psychological thriller with multiple endings.\n\n"

        "Would you be interested in checking it out?" + link;
}


void outreachMenu() {
    std::vector<std::string> platforms = {
        "Email",
        "X / Twitter",
        "Bluesky",
        "Instagram",
        "Reddit",
        "Tumblr",
        "Website"
    };

    std::cout << "\n=== Outreach Message Generator ===\n\n";

    for (size_t i = 0; i < platforms.size(); i++) {
        std::cout << i + 1 << ". "
                  << platforms[i] << "\n";
    }

    std::cout << "0. Return to main menu\n";
    std::cout << "\nSelect a platform: ";

    std::string choice;

    if (!std::getline(std::cin, choice)) {
        return;
    }

    choice = trim(choice);

    if (choice == "0") {
        return;
    }

    std::string selectedPlatform;

    for (size_t i = 0; i < platforms.size(); i++) {
        if (choice == std::to_string(i + 1)) {
            selectedPlatform = platforms[i];
            break;
        }
    }

    if (selectedPlatform.empty()) {
        std::cout << "\nInvalid platform selection.\n";
        return;
    }

    std::string creatorName;
    std::string gameTitle;
    std::string gameLink;

    std::cout << "\nCreator name (optional): ";

    if (!std::getline(std::cin, creatorName)) {
        return;
    }

    std::cout << "Game title "
              << "(Enter for Nightfall - Welcome to Black Hills): ";

    if (!std::getline(std::cin, gameTitle)) {
        return;
    }

    std::cout << "Game link (optional): ";

    if (!std::getline(std::cin, gameLink)) {
        return;
    }

    creatorName = trim(creatorName);
    gameTitle = trim(gameTitle);
    gameLink = trim(gameLink);

    if (gameTitle.empty()) {
        gameTitle = "Nightfall - Welcome to Black Hills";
    }

    std::string message = generateMessage(
        selectedPlatform,
        creatorName,
        gameTitle,
        gameLink
    );

    std::cout << "\n=== Generated Outreach Message ===\n";
    std::cout << "Platform: " << selectedPlatform << "\n\n";

    std::cout << "----------------------------------------\n";
    std::cout << message << "\n";
    std::cout << "----------------------------------------\n";

    std::cout << "\nMessage ready to copy and personalize.\n";
}

#ifndef UNIT_TESTING

int main() {
    std::string filename = "contacts.txt";

    std::ifstream inputFile(filename);

    if (!inputFile.is_open()) {
        filename = "contacts_sample.txt";

        std::cout << "Using demonstration contact dataset.\n";
    }

    inputFile.close();

    std::vector<Contact> contacts = loadContacts(filename);

    size_t originalCount = contacts.size();
    size_t duplicatesRemoved = removeDuplicates(contacts);

    std::string choice;

    while (true) {
        displayMenu();

        if (!std::getline(std::cin, choice)) {
            break;
        }

        choice = trim(choice);

        if (choice == "1") {
            displayContacts(contacts);
        }
        else if (choice == "2") {
            displayStatistics(
                contacts,
                originalCount,
                duplicatesRemoved
            );
        }

        else if (choice == "3") {
            sortContacts(contacts);
        }

        else if (choice == "4") {
            filterByPlatform(contacts);
        }
        else if (choice == "5") {
            outreachMenu();
        }
        else if (choice == "0") {
            std::cout << "\nThank you for using CreatorReach!\n";
            break;
        }
        else {
            std::cout << "\nInvalid option. Please try again.\n";
        }
    }

    return 0;
}
#endif

