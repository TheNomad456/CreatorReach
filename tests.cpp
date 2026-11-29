
#define UNIT_TESTING
#include "main.cpp"

#include <stdexcept>

int passed = 0;
int failed = 0;

void check(bool condition, const std::string& testName) {
    if (condition) {
        std::cout << "[PASS] " << testName << "\n";
        passed++;
    }
    else {
        std::cout << "[FAIL] " << testName << "\n";
        failed++;
    }
}

void testDataCleaning() {
    check(trim("  hello  ") == "hello",
          "Remove surrounding whitespace");

    check(trim("   ").empty(),
          "Handle empty whitespace");

    check(isNumber("100"),
          "Recognize numerical separator");

    check(!isNumber("creator123"),
          "Preserve alphanumeric contact");

    check(!isNumber(""),
          "Handle empty numerical input");
}

void testPlatformDetection() {
    check(detectPlatform("creator@example.com") == "Email",
          "Detect email");

    check(detectPlatform("twitter.com/creator") == "X / Twitter",
          "Detect Twitter");

    check(detectPlatform("https://x.com/creator") == "X / Twitter",
          "Detect X");

    check(detectPlatform("@creator.bsky.social") == "Bluesky",
          "Detect Bluesky");

    check(detectPlatform("u/creator") == "Reddit",
          "Detect Reddit");

    check(detectPlatform("creator - Instagram") == "Instagram",
          "Detect Instagram");

    check(detectPlatform("creator.tumblr.com") == "Tumblr",
          "Detect Tumblr");

    check(detectPlatform("https://example.com") == "Website",
          "Detect website");

    check(detectPlatform("unrecognized") == "Unknown",
          "Handle unknown platform");
}

void testContactParsing() {
    Contact contact = parseContact(
        "twitter.com/creator / creator@example.com (Creator)",
        1
    );

    check(contact.id == 1,
          "Preserve creator ID");

    check(contact.name == "Creator",
          "Extract optional creator name");

    check(contact.methods.size() == 2,
          "Extract multiple contact methods");

    check(contact.methods.size() == 2 &&
          contact.methods[0].platform == "X / Twitter" &&
          contact.methods[1].platform == "Email",
          "Identify multiple contact platforms");

    Contact unnamed = parseContact(
        "creator@example.com", 2
    );

    check(unnamed.name.empty(),
          "Support missing creator name");

    check(unnamed.originalEntry == "creator@example.com",
          "Preserve original contact information");

    check(getDisplayName(unnamed) == "creator@example.com",
          "Provide fallback display name");
}

void testDuplicates() {
    std::vector<Contact> contacts = {
        parseContact("first@example.com", 1),
        parseContact("second@example.com", 2),
        parseContact("first@example.com", 3)
    };

    size_t removed = removeDuplicates(contacts);

    check(removed == 1,
          "Remove duplicate entry");

    check(contacts.size() == 2,
          "Preserve unique entries");

    check(contacts.size() == 2 &&
          contacts[0].id == 1 &&
          contacts[1].id == 2,
          "Maintain sequential IDs after cleaning");
}

void testSorting() {
    std::vector<Contact> contacts = {
        parseContact("twitter.com/zeta (Zeta)", 1),
        parseContact("alpha@example.com (Alpha)", 2),
        parseContact("@beta.bsky.social (Beta)", 3)
    };

    AlphabeticalSort alphabetical;
    PlatformSort platform;

    const SortingStrategy* strategy = &alphabetical;
    strategy->sort(contacts);

    check(contacts[0].name == "Alpha" &&
          contacts[1].name == "Beta" &&
          contacts[2].name == "Zeta",
          "Alphabetical sorting strategy");

    check(contacts[0].id == 2,
          "Preserve creator ID after sorting");

    strategy = &platform;
    strategy->sort(contacts);

    check(contacts[0].methods[0].platform == "Bluesky" &&
          contacts[1].methods[0].platform == "Email" &&
          contacts[2].methods[0].platform == "X / Twitter",
          "Platform sorting strategy");
}

void testMessageGeneration() {
    std::string title = "Nightfall - Welcome to Black Hills";

    std::string email = generateMessage(
        "Email", "Alex", title, "https://example.com/game"
    );

    check(email.find("Subject:") != std::string::npos,
          "Generate email subject");

    check(email.find("Hi Alex!") != std::string::npos,
          "Personalize creator greeting");

    check(email.find(title) != std::string::npos,
          "Include game title");

    check(email.find("text-based") != std::string::npos,
          "Include game type");

    check(email.find("psychological thriller") != std::string::npos,
          "Include game genre");

    check(email.find("multiple endings") != std::string::npos,
          "Include multiple endings");

    check(email.find("https://example.com/game") != std::string::npos,
          "Include optional game link");

    std::string twitter = generateMessage(
        "X / Twitter", "", title, ""
    );

    check(twitter.find("Hi there!") != std::string::npos,
          "Handle missing creator name");

    check(twitter.find("Game link:") == std::string::npos,
          "Omit missing game link");

    check(twitter.size() < email.size(),
          "Generate shorter social media message");

    std::vector<std::string> platforms = {
        "Email",
        "X / Twitter",
        "Bluesky",
        "Instagram",
        "Reddit",
        "Tumblr",
        "Website"
    };

    for (const auto& platform : platforms) {
        std::string message = generateMessage(
            platform, "", title, ""
        );

        check(!message.empty() &&
              message.find(title) != std::string::npos,
              "Generate template for " + platform);
    }
}

int main() {
    std::cout << "=== CreatorReach Unit Tests ===\n\n";

    testDataCleaning();
    testPlatformDetection();
    testContactParsing();
    testDuplicates();
    testSorting();
    testMessageGeneration();

    std::cout << "\n=== Test Summary ===\n";
    std::cout << "Passed: " << passed << "\n";
    std::cout << "Failed: " << failed << "\n";
    std::cout << "Total: " << passed + failed << "\n";

    return failed == 0 ? 0 : 1;
}
