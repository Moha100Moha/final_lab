#pragma once
#include <string>

// Each cell in the table holds one product entry
struct Entry {
    std::string key;       // product name  (e.g. "Цемент")
    double value;          // price          (e.g. 350.0)
    bool occupied = false; // is slot in use?
    bool deleted  = false; // was it deleted? (lazy deletion for probing)
};

class HashTable {
public:
    // Default constructor — creates an empty table with 10 slots
    HashTable();

    // Destructor
    ~HashTable();

    // Add or update a product: table["Цемент"] = 350.0
    void insert(const std::string& key, double value);

    // Remove a product by name. Prints a message if not found.
    void remove(const std::string& key);

    // Search for a product by name.
    // Returns true and sets 'result' if found, false otherwise.
    bool search(const std::string& key, double& result) const;

    // Returns true if the table has no entries
    bool isEmpty() const;

    // Returns the number of active entries
    int size() const;

    // Prints the entire table contents
    void print() const;

private:
    Entry* table;       // dynamic array of entries
    int capacity;       // total number of slots
    int count;          // number of active (non-deleted) entries

    // Internal hash function
    int hashFunction(const std::string& key) const;

    // Internal find: returns index of key, or -1 if not found
    int findIndex(const std::string& key) const;
};
