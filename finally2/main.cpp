#include <iostream>
#include "HashTable.h"
#include <cstdlib>

int main() {
   
    system("chcp 65001 > nul");

    std::cout << "=== Praskovia's Building Materials Store ===\n\n";

    HashTable store;

    // ── Check empty table ──────────────────────
    std::cout << "-- isEmpty() before adding anything:\n";
    std::cout << "   " << (store.isEmpty() ? "Table is empty." : "Table is NOT empty.") << "\n\n";

    // ── Insert products ────────────────────────
    std::cout << "-- Adding products:\n";
    store.insert("Цемент М500",      350.0);
    store.insert("Кирпич красный",   18.5);
    store.insert("Доска обрезная",   250.0);
    store.insert("Металлопрофиль",   420.0);
    store.insert("Гипсокартон",      380.0);
    store.insert("Плитка керамика",  950.0);
    store.insert("Труба ПВХ 50мм",   85.0);
    store.insert("Гвоздь 100мм",     120.0);

    // ── Print full table ───────────────────────
    store.print();

    // ── Search for existing product ────────────
    std::cout << "\n-- Searching for products:\n";
    double price = 0;
    store.search("Цемент М500", price);
    store.search("Гвоздь 100мм", price);
    store.search("Арматура 12мм", price); // doesn't exist

    // ── Update a price ─────────────────────────
    std::cout << "\n-- Updating price of Кирпич красный:\n";
    store.insert("Кирпич красный", 21.0);

    // ── Remove a product ───────────────────────
    std::cout << "\n-- Removing Гипсокартон:\n";
    store.remove("Гипсокартон");
    store.remove("Арматура 12мм"); // doesn't exist

    // ── Size check ────────────────────────────
    std::cout << "\n-- Size after removal: " << store.size() << " items\n";

    // ── Print final state ─────────────────────
    store.print();

    // ── isEmpty check at end ──────────────────
    std::cout << "-- isEmpty() now: "
              << (store.isEmpty() ? "yes" : "no") << "\n";

    return 0;
}
