#include "automaton.h"
#include <iostream>

bool FiniteStateAutomaton::isValidStateFormat(const std::string& state) const {
    return !state.empty() && state[0] == '<' && state[state.length() - 1] == '>';
}

bool FiniteStateAutomaton::stateExists(const std::string& state) const {
    return states.find(state) != states.end();
}

bool FiniteStateAutomaton::addAlphabetSymbol(char symbol) {
    return alphabet.addSymbol(symbol);
}

bool FiniteStateAutomaton::addState(const std::string& state) {
    if (!isValidStateFormat(state)) {
        std::cout << "Error: State must be in format <state_name>." << std::endl;
        return false;
    }
    if (stateExists(state)) {
        std::cout << "Error: State already exists." << std::endl;
        return false;
    }
    states.insert(state);
    return true;
}

bool FiniteStateAutomaton::setInitialState(const std::string& state) {
    if (!stateExists(state)) {
        std::cout << "Error: State '" << state << "' not defined." << std::endl;
        return false;
    }
    initialState = state;
    return true;
}

bool FiniteStateAutomaton::addFinalState(const std::string& state) {
    if (!stateExists(state)) {
        std::cout << "Error: State '" << state << "' not defined." << std::endl;
        return false;
    }
    finalStates.insert(state);
    return true;
}

bool FiniteStateAutomaton::addTransition(const Transition& transition) {
    if (!stateExists(transition.fromState)) {
        std::cout << "Error: State '" << transition.fromState << "' not defined." << std::endl;
        return false;
    }
    if (!stateExists(transition.toState)) {
        std::cout << "Error: State '" << transition.toState << "' not defined." << std::endl;
        return false;
    }
    if (!alphabet.containsSymbol(transition.inputSymbol)) {
        std::cout << "Error: Symbol '" << transition.inputSymbol << "' not in alphabet." << std::endl;
        return false;
    }

    transitions.push_back(transition);
    return true;
}

bool FiniteStateAutomaton::acceptsWord(const std::string& word) const {
    std::string currentState = initialState;

    for (char symbol : word) {
        // Find transition from currentState on symbol
        bool found = false;
        for (const auto& transition : transitions) {
            if (transition.fromState == currentState && transition.inputSymbol == symbol) {
                currentState = transition.toState;
                found = true;
                break;
            }
        }
        if (!found) {
            return false; // No valid transition
        }
    }

    // Check if ended in a final state
    return finalStates.find(currentState) != finalStates.end();
}

void FiniteStateAutomaton::display() const {
    std::cout << "\n===== FINITE STATE AUTOMATON =====\n";
    alphabet.display();

    std::cout << "States: ";
    for (const auto& state : states) {
        std::cout << state << " ";
    }
    std::cout << std::endl;

    std::cout << "Initial State: " << initialState << std::endl;

    std::cout << "Final States: ";
    for (const auto& state : finalStates) {
        std::cout << state << " ";
    }
    std::cout << std::endl;

    std::cout << "Transitions:\n";
    for (const auto& transition : transitions) {
        std::cout << "  " << transition.fromState << " --(" << transition.inputSymbol 
                  << ")--> " << transition.toState << std::endl;
    }
    std::cout << "====================================\n" << std::endl;
}
