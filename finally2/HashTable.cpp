#include "HashTable.h"
#include <iostream>

// ─────────────────────────────────────────────
//  Constructor — 10 empty slots by default
// ─────────────────────────────────────────────
HashTable::HashTable() : capacity(10), count(0) {
    table = new Entry[capacity];
}

// ─────────────────────────────────────────────
//  Destructor — free heap memory
// ─────────────────────────────────────────────
HashTable::~HashTable() {
    delete[] table;
}

// ─────────────────────────────────────────────
//  Hash function
//  Same idea as Task 1: sum of (ASCII * position)
//  modulo capacity, but we also multiply by a
//  prime (31) for better distribution across
//  short product names like "Гвоздь", "Труба"
// ─────────────────────────────────────────────
int HashTable::hashFunction(const std::string& key) const {
    long long sum = 0;
    long long prime = 31;
    long long power = 1;
    for (unsigned char c : key) {
        sum = (sum + c * power) % capacity;
        power = (power * prime) % capacity;
    }
    return (int)(sum % capacity);
}

// ─────────────────────────────────────────────
//  findIndex — internal helper
//  Returns the index of the key if found,
//  or -1 if it doesn't exist in the table.
//  Uses linear probing, skips over deleted slots.
// ─────────────────────────────────────────────
int HashTable::findIndex(const std::string& key) const {
    int index = hashFunction(key);
    int start = index;

    while (table[index].occupied || table[index].deleted) {
        if (table[index].occupied && table[index].key == key) {
            return index; // found it
        }
        index = (index + 1) % capacity;
        if (index == start) break; // full loop, not found
    }
    return -1;
}

// ─────────────────────────────────────────────
//  insert — add or update a product + price
// ─────────────────────────────────────────────
void HashTable::insert(const std::string& key, double value) {
    // If key already exists — update its value
    int existing = findIndex(key);
    if (existing != -1) {
        table[existing].value = value;
        std::cout << "  [~] Updated: \"" << key << "\" -> " << value << " руб.\n";
        return;
    }

    // Warn if table is getting full (> 70%)
    if (count >= capacity * 0.7) {
        std::cout << "  [!] Warning: table is over 70% full. Consider resizing.\n";
    }

    // Find a free or previously deleted slot
    int index = hashFunction(key);
    while (table[index].occupied) {
        index = (index + 1) % capacity;
    }

    table[index].key      = key;
    table[index].value    = value;
    table[index].occupied = true;
    table[index].deleted  = false;
    count++;
    std::cout << "  [+] Added: \"" << key << "\" -> " << value << " руб.\n";
}

// ─────────────────────────────────────────────
//  remove — delete a product by name
//  Uses "lazy deletion": marks slot as deleted
//  but doesn't clear it, so probing still works
// ─────────────────────────────────────────────
void HashTable::remove(const std::string& key) {
    int index = findIndex(key);
    if (index == -1) {
        std::cout << "  [!] Not found: \"" << key << "\"\n";
        return;
    }
    table[index].occupied = false;
    table[index].deleted  = true;
    count--;
    std::cout << "  [-] Removed: \"" << key << "\"\n";
}

// ─────────────────────────────────────────────
//  search — look up price by product name
// ─────────────────────────────────────────────
bool HashTable::search(const std::string& key, double& result) const {
    int index = findIndex(key);
    if (index == -1) {
        std::cout << "  [?] \"" << key << "\" not found in table.\n";
        return false;
    }
    result = table[index].value;
    std::cout << "  [*] \"" << key << "\" costs " << result << " руб.\n";
    return true;
}

// ─────────────────────────────────────────────
//  isEmpty
// ─────────────────────────────────────────────
bool HashTable::isEmpty() const {
    return count == 0;
}

// ─────────────────────────────────────────────
//  size
// ─────────────────────────────────────────────
int HashTable::size() const {
    return count;
}

// ─────────────────────────────────────────────
//  print — display all current entries
// ─────────────────────────────────────────────
void HashTable::print() const {
    std::cout << "\n===== Hash Table Contents (" << count << " items) =====\n";
    if (count == 0) {
        std::cout << "  (empty)\n";
    } else {
        for (int i = 0; i < capacity; i++) {
            if (table[i].occupied) {
                std::cout << "  [" << i << "] "
                          << table[i].key << " : "
                          << table[i].value << " руб.\n";
            }
        }
    }
    std::cout << "=============================================\n";
}
