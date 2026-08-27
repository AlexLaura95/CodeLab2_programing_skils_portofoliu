#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <random>

// A simple structure to hold the two parts of our joke
struct Joke {
    std::string setup;
    std::string punchline;
};

int main() {
    std::ifstream file("resources/randomJokes.txt");
    std::vector<Joke> jokes;
    std::string line;

    // 1. Read the file and parse the jokes
    if (file.is_open()) {
        while (std::getline(file, line)) {
            size_t pos = line.find('?');
            if (pos != std::string::npos) {
                // Split the string at the question mark (keeping the '?' on the setup)
                jokes.push_back({line.substr(0, pos + 1), line.substr(pos + 1)});
            }
        }
        file.close();
    } else {
        std::cout << "Error: Could not find resources/randomJokes.txt\n";
        return 1;
    }

    if (jokes.empty()) {
        std::cout << "Error: No valid jokes found in the file.\n";
        return 1;
    }

    // 2. Setup the random number generator
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(0, jokes.size() - 1);

    // 3. User interaction loop
    std::string input;
    std::cout << "Ready! (Type 'Alexa, tell me a joke' or 'quit')\n";

    while (true) {
        std::getline(std::cin, input);

        if (input == "quit") {
            break;
        } else if (input == "Alexa, tell me a joke") {
            // Pick a random joke
            Joke j = jokes[distrib(gen)];
            
            std::cout << j.setup << "\n[Press Enter to reveal punchline]";
            std::string waitInput;
            std::getline(std::cin, waitInput); // Pauses until user presses Enter
            
            std::cout << j.punchline << "\n\n";
        } else {
            std::cout << "Command not recognized.\n";
        }
    }

    return 0;
}