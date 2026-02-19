#ifndef ALPHABET_H
#define ALPHABET_H

#include <vector>
#include <set>
#include <string>
#include <iostream>

/**
 * @class Alphabet
 * @brief Manages a collection of terminal symbols (alphabet)
 * 
 * Ensures uniqueness and provides validation for alphabet symbols.
 */
class Alphabet {
private:
    std::vector<char> symbols;
    std::set<char> symbolSet;

public:
    /**
     * @brief Add a symbol to the alphabet
     * @param symbol Character to add
     * @return true if added successfully, false if already exists
     */
    bool addSymbol(char symbol);

    /**
     * @brief Check if a symbol exists in the alphabet
     * @param symbol Character to check
     * @return true if symbol exists
     */
    bool containsSymbol(char symbol) const;

    /**
     * @brief Get all symbols
     * @return const reference to symbols vector
     */
    const std::vector<char>& getSymbols() const { return symbols; }

    /**
     * @brief Get alphabet size
     * @return Number of symbols
     */
    size_t size() const { return symbols.size(); }

    /**
     * @brief Display alphabet
     */
    void display() const;

    /**
     * @brief Clear all symbols
     */
    void clear();
};

#endif
