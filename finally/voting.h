#pragma once
#include <string>

// Size of our hash table — bigger than max expected entries to reduce collisions
const int TABLE_SIZE = 53; // prime number helps distribute hashes evenly

// Our custom hash function
// Takes a surname string, returns an index within [0, TABLE_SIZE)
int hashFunction(const std::string& surname);

// Loads surnames from a .txt file (one surname per line)
// and registers each one as a vote
void enrolled(const std::string& filepath);

// Registers a single surname typed from keyboard as a vote
void unenrolled(const std::string& surname);

// Prints final results: voter count, duplicates, list of voters
void printResults();
