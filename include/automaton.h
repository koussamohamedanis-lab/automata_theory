#ifndef AUTOMATON_H
#define AUTOMATON_H

#include <vector>
#include <string>
#include <set>
#include "alphabet.h"

/**
 * @struct Transition
 * @brief Represents a state transition in a finite state automaton
 */
struct Transition {
    std::string fromState;
    char inputSymbol;
    std::string toState;
};

/**
 * @class FiniteStateAutomaton
 * @brief Manages a Deterministic Finite State Automaton (DFA)
 * 
 * Handles states, alphabet, initial state, final states, and transitions.
 */
class FiniteStateAutomaton {
private:
    Alphabet alphabet;
    std::set<std::string> states;
    std::string initialState;
    std::set<std::string> finalStates;
    std::vector<Transition> transitions;

    /**
     * @brief Check if a state is valid (exists in states set)
     * @param state State to check
     * @return true if state exists
     */
    bool stateExists(const std::string& state) const;

    /**
     * @brief Check if a state has valid format (enclosed in < >)
     * @param state State to check
     * @return true if valid format
     */
    bool isValidStateFormat(const std::string& state) const;

public:
    /**
     * @brief Add a symbol to the alphabet
     * @return true if added successfully
     */
    bool addAlphabetSymbol(char symbol);

    /**
     * @brief Add a state
     * @param state State to add (format: <state_name>)
     * @return true if added successfully
     */
    bool addState(const std::string& state);

    /**
     * @brief Set the initial state
     * @param state Initial state
     * @return true if set successfully
     */
    bool setInitialState(const std::string& state);

    /**
     * @brief Add a final state
     * @param state Final state
     * @return true if added successfully
     */
    bool addFinalState(const std::string& state);

    /**
     * @brief Add a transition
     * @param transition Transition to add
     * @return true if added successfully
     */
    bool addTransition(const Transition& transition);

    /**
     * @brief Check if a word is accepted by the automaton
     * @param word Word to check
     * @return true if word is accepted
     */
    bool acceptsWord(const std::string& word) const;

    /**
     * @brief Get all states
     */
    const std::set<std::string>& getStates() const { return states; }

    /**
     * @brief Get initial state
     */
    const std::string& getInitialState() const { return initialState; }

    /**
     * @brief Get final states
     */
    const std::set<std::string>& getFinalStates() const { return finalStates; }

    /**
     * @brief Get alphabet
     */
    const Alphabet& getAlphabet() const { return alphabet; }

    /**
     * @brief Get transitions
     */
    const std::vector<Transition>& getTransitions() const { return transitions; }

    /**
     * @brief Display automaton
     */
    void display() const;
};

#endif
