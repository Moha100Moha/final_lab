#include "voting.h"
#include <iostream>
#include <fstream>
#include <string>

// ─────────────────────────────────────────────
//  Internal data structures
// ─────────────────────────────────────────────

struct VoteEntry {
    std::string surname;   // the actual surname stored here
    bool occupied = false; // is this slot taken?
    int duplicates = 0;    // how many times this surname appeared again
};

static VoteEntry table[TABLE_SIZE]; // our hash table
static int voterCount = 0;          // unique voters
static int duplicateCount = 0;      // total duplicate attempts

// ─────────────────────────────────────────────
//  Hash function
//  Logic:
//    - Go through each character in the surname
//    - Multiply its ASCII code by (position + 1)
//    - Add everything up
//    - Take modulo TABLE_SIZE to stay in bounds
//
//  Example: "Иванов"
//    'И'(1080) * 1 + 'в'(1074) * 2 + 'а'(1072) * 3 + ... → sum % 53
// ─────────────────────────────────────────────
int hashFunction(const std::string& surname) {
    long long sum = 0;
    for (int i = 0; i < (int)surname.size(); i++) {
        // cast to unsigned char to handle Cyrillic (multi-byte) safely
        unsigned char c = (unsigned char)surname[i];
        sum += (long long)c * (i + 1);
    }
    return (int)(sum % TABLE_SIZE);
}

// ─────────────────────────────────────────────
//  Core registration logic (shared by enrolled & unenrolled)
//  Uses linear probing to handle collisions:
//    if slot is taken by a DIFFERENT surname, move to next slot
// ─────────────────────────────────────────────
static void registerVote(const std::string& surname) {
    int index = hashFunction(surname);
    int startIndex = index;

    // Linear probing: keep moving forward until we find
    // an empty slot OR the same surname (duplicate)
    while (table[index].occupied) {
        if (table[index].surname == surname) {
            // Duplicate vote — mark it
            table[index].duplicates++;
            duplicateCount++;
            std::cout << "  [!] Duplicate: " << surname
                      << " (already voted)\n";
            return;
        }
        // Collision with a different surname — probe next slot
        index = (index + 1) % TABLE_SIZE;

        if (index == startIndex) {
            // Table is full (shouldn't happen if TABLE_SIZE is large enough)
            std::cout << "  [ERROR] Hash table is full!\n";
            return;
        }
    }

    // Empty slot found — register the new voter
    table[index].surname = surname;
    table[index].occupied = true;
    table[index].duplicates = 0;
    voterCount++;
    std::cout << "  [+] Registered: " << surname << "\n";
}

// ─────────────────────────────────────────────
//  enrolled — reads surnames from a .txt file
// ─────────────────────────────────────────────
void enrolled(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cout << "[ERROR] Could not open file: " << filepath << "\n";
        return;
    }

    std::cout << "\n--- Reading from file: " << filepath << " ---\n";
    std::string surname;
    while (std::getline(file, surname)) {
        // Skip empty lines
        if (!surname.empty()) {
            registerVote(surname);
        }
    }
    file.close();
    std::cout << "--- File reading done ---\n\n";
}

// ─────────────────────────────────────────────
//  unenrolled — registers a single surname
// ─────────────────────────────────────────────
void unenrolled(const std::string& surname) {
    registerVote(surname);
}

// ─────────────────────────────────────────────
//  printResults — final summary
// ─────────────────────────────────────────────
void printResults() {
    std::cout << "\n========== VOTING RESULTS ==========\n";
    std::cout << "Total unique voters : " << voterCount << "\n";
    std::cout << "Total duplicates    : " << duplicateCount << "\n";
    std::cout << "\nList of voters:\n";

    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i].occupied) {
            std::cout << "  - " << table[i].surname;
            if (table[i].duplicates > 0) {
                std::cout << "  (+" << table[i].duplicates << " duplicate(s))";
            }
            std::cout << "\n";
        }
    }
    std::cout << "====================================\n";
}
