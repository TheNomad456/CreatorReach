
# CreatorReach

## Project Overview

CreatorReach is a C++ console-based application designed
to support independent game developers in organizing
content creator contacts and preparing marketing outreach.

The application was developed as part of the MSc
Production Software Development course.

The practical motivation behind the project is the
promotion of Nightfall - Welcome to Black Hills,
a text-based, choice-driven psychological thriller
featuring branching narratives and multiple endings.

## Features

- Import contact information from a text file.
- Remove empty lines and numerical separators.
- Detect and remove duplicate entries.
- Automatically recognize contact platforms.
- Support multiple contact methods per creator.
- Support creators with unknown names.
- Display contact and platform statistics.
- Sort creators alphabetically or by platform.
- Filter creators by communication platform.
- Generate platform-specific outreach messages.
- Personalize messages with creator names and game links.
- Navigate functionality through an interactive console menu.

## Technologies

- C++17
- C++ Standard Library
- CMake
- CTest
- Git and GitHub
- Visual Studio Code
- Microsoft Visual C++ Compiler

## Design Pattern

CreatorReach implements the Strategy behavioural
design pattern for contact sorting.

The implementation consists of:

- SortingStrategy: abstract sorting interface.
- AlphabeticalSort: concrete alphabetical sorting strategy.
- PlatformSort: concrete platform-based sorting strategy.

The user selects the desired sorting algorithm at runtime.

This implementation demonstrates abstraction,
inheritance, polymorphism and separation of concerns.

Additional sorting strategies can be introduced without
modifying the existing sorting algorithms.

## Building the Application

Requirements:

- C++17-compatible compiler
- CMake 3.16 or newer

Configure the project:

    cmake -S . -B build

Build the project:

    cmake --build build --config Debug

Run the application on Windows using the Visual Studio
CMake generator:

    build\Debug\CreatorReach.exe

## Contact Data

The application imports contacts from contacts.txt
in the current working directory.

Each line represents a potential creator and may
contain one or more contact methods.

Example format:

    creator@example.com
    twitter.com/ExampleCreator
    @creator.bsky.social
    twitter.com/creator / creator@example.com (Creator)

Creator names are optional.

The original contact information is preserved during
processing, and the input file is not modified.

The application includes a fictional demonstration dataset
(contacts_sample.txt).

If contacts.txt is unavailable, the application automatically
loads the demonstration dataset, allowing users to test
all functionality immediately after building the project.

## Outreach Message Generation

The application generates dedicated outreach templates
for the following platforms:

- Email
- X / Twitter
- Bluesky
- Instagram
- Reddit
- Tumblr
- Website contact forms

Messages can be personalized using an optional creator
name, game title and game link.

The default game title is:

Nightfall - Welcome to Black Hills

Generated messages can be manually copied, reviewed
and sent through the corresponding platform.

The application does not automatically send messages.

## Unit Testing

The project includes 44 automated unit checks covering:

- Data cleaning
- Numerical separator detection
- Platform recognition
- Contact parsing
- Multiple contact methods
- Optional creator names
- Duplicate detection
- Sorting strategies
- Message generation
- Message personalization

Run the test executable:

    build\Debug\CreatorReachTests.exe

Alternatively, execute the registered CTest suite:

    ctest --test-dir build -C Debug --output-on-failure

Verified test results:

    Passed: 44
    Failed: 0
    Total: 44

CTest result:

    100% tests passed

## Known Limitations

- Platform recognition uses rule-based text matching.
- Duplicate detection identifies identical entries.
- Creator accounts on separate rows are not automatically merged.
- Platform sorting uses the first available contact method.
- Platform filtering considers all available contact methods.
- Sorting changes are not permanently saved.
- Outreach messages require manual review and sending.
- Game genre descriptions are currently fixed.
- Automated tests focus on core functionality rather
  than exhaustive interactive menu testing.

## Future Development

Potential future improvements include:

- Persistent outreach status tracking.
- Advanced creator searching.
- Contact export functionality.
- Improved contact normalization.
- Customizable game genre descriptions.
- Additional sorting strategies.

## Conclusion

CreatorReach demonstrates the practical application
of software engineering principles, object-oriented
programming, design patterns, version control and
automated testing in a real-world indie game
marketing workflow.
