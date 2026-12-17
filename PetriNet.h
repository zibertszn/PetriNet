#pragma once
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

class PetriNet {
public:
    using Count = std::int64_t;
    using Marking = std::map<std::string, Count>;

private:
    struct Transition {
        Marking input;
        Marking output;
    };

    Marking places;
    std::map<std::string, Transition> transitions;

    static void addCount(Count& count, Count value) {
        if (value <= 0)
            throw std::invalid_argument("Weight must be positive");
        if (count > std::numeric_limits<Count>::max() - value)
            throw std::overflow_error("Count overflow");
        count += value;
    }

public:
    void addPlace(const std::string& name, Count tokens = 0) {
        if (tokens < 0)
            throw std::invalid_argument("Negative token count");
        if (!places.emplace(name, tokens).second)
            throw std::invalid_argument("Place already exists: " + name);
    }

    void addTransition(const std::string& name) {
        if (!transitions.emplace(name, Transition{}).second)
            throw std::invalid_argument("Transition already exists: " + name);
    }

    // Дуга: позиция -> переход.
    void addInputArc(const std::string& p, const std::string& t,
        Count weight = 1) {
        (void)places.at(p);
        auto& arcs = transitions.at(t).input;
        if (weight <= 0)
            throw std::invalid_argument("Weight must be positive");
        addCount(arcs[p], weight);
    }

    // Дуга: переход -> позиция.
    void addOutputArc(const std::string& t, const std::string& p,
        Count weight = 1) {
        (void)places.at(p);
        auto& arcs = transitions.at(t).output;
        if (weight <= 0)
            throw std::invalid_argument("Weight must be positive");
        addCount(arcs[p], weight);
    }

    bool isEnabled(const std::string& t) const {
        for (const auto& [p, weight] : transitions.at(t).input)
            if (places.at(p) < weight)
                return false;
        return true;
    }

    bool fire(const std::string& t) {
        if (!isEnabled(t))
            return false;

        const auto& tr = transitions.at(t);
        auto next = places; // Новая маркировка до подтверждения.

        for (const auto& [p, weight] : tr.input)
            next.at(p) -= weight;

        for (const auto& [p, weight] : tr.output)
            addCount(next.at(p), weight);

        places.swap(next);
        return true;
    }

    Count tokens(const std::string& p) const {
        return places.at(p);
    }

    // Позволяет читать число фишек как net["P1"].
    Count operator[](const std::string& p) const {
        return tokens(p);
    }

    Marking marking() const {
        return places;
    }

    std::vector<std::string> enabledTransitions() const {
        std::vector<std::string> result;
        for (const auto& [name, tr] : transitions)
            if (isEnabled(name))
                result.push_back(name);
        return result;
    }

    void printMarking(std::ostream& out = std::cout) const {
        for (const auto& [name, count] : places)
            out << name << ": " << count << "  ";
        out << '\n';
    }
};

