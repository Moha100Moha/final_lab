#include <iostream>
#include <string>
#include "voting.h"

int main() {
    // Step 1: Load surnames from file
    // The file should have one surname per line (at least 10 surnames)
    enrolled("students.txt");

    // Step 2: Accept manual input from keyboard
    std::cout << "Enter surnames one by one (type 'end' to finish):\n";
    std::string input;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, input);

        if (input == "end") {
            // Print results and exit
            printResults();
            break;
        }

        if (!input.empty()) {
            unenrolled(input);
        }
    }

    return 0;
}
