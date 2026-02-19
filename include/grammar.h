#ifndef GRAMMAR_H
#define GRAMMAR_H

#include <vector>
#include <string>
#include <set>
#include "alphabet.h"

/**
 * @struct Rule
 * @brief Represents a production rule in a context-free grammar
 */
struct Rule {
    std::string leftHandSide;   // Non-terminal (e.g., <S>)
    std::string rightHandSide;  // Terminals and non-terminals
};

/**
 * @class Grammar
 * @brief Manages a context-free grammar (CFG)
 * 
 * Handles terminals (alphabet), non-terminals, axiom, and production rules.
 */
class Grammar {
private:
    Alphabet terminals;
    std::set<std::string> nonTerminals;
    std::string axiom;
    std::vector<Rule> productionRules;

    /**
     * @brief Check if a string is a valid non-terminal format (enclosed in < >)
     * @param symbol String to check
     * @return true if valid format
     */
    bool isValidNonTerminalFormat(const std::string& symbol) const;

    /**
     * @brief Check if a non-terminal exists
     * @param nonTerminal Non-terminal to check
     * @return true if exists
     */
    bool nonTerminalExists(const std::string& nonTerminal) const;

    /**
     * @brief Validate right-hand side of a rule
     * @param rhs Right-hand side string
     * @return true if valid
     */
    bool validateRightHandSide(const std::string& rhs) const;

public:
    /**
     * @brief Add a terminal symbol
     * @return true if added successfully
     */
    bool addTerminal(char symbol);

    /**
     * @brief Add a non-terminal
     * @param nonTerminal Non-terminal string (e.g., <S>)
     * @return true if added successfully
     */
    bool addNonTerminal(const std::string& nonTerminal);

    /**
     * @brief Set the axiom (start symbol)
     * @param axiom Start symbol
     * @return true if set successfully
     */
    bool setAxiom(const std::string& axiom);

    /**
     * @brief Add a production rule
     * @param rule Rule to add
     * @return true if added successfully
     */
    bool addRule(const Rule& rule);

    /**
     * @brief Generate all possible words up to a maximum length
     * @param maxLength Maximum word length
     * @return Vector of generated words (terminals only)
     */
    std::vector<std::string> generateWords(int maxLength);

    /**
     * @brief Get all terminals
     */
    const Alphabet& getTerminals() const { return terminals; }

    /**
     * @brief Get all non-terminals
     */
    const std::set<std::string>& getNonTerminals() const { return nonTerminals; }

    /**
     * @brief Get axiom
     */
    const std::string& getAxiom() const { return axiom; }

    /**
     * @brief Get production rules
     */
    const std::vector<Rule>& getRules() const { return productionRules; }

    /**
     * @brief Display grammar
     */
    void display() const;

    /**
     * @brief Remove trailing/leading whitespace from string
     */
    std::string trim(const std::string& str) const;
};

#endif
