#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>

class PetriNet {
public:
    using PlaceId = std::size_t;
    using TransitionId = std::size_t;
    using Count = std::int64_t;

private:
    struct Place {
        std::string name;
        Count tokens;
    };

    using Arcs = std::map<PlaceId, Count>;

    struct Transition {
        std::string name;
        Arcs input;
        Arcs output;
    };

    std::vector<Place> places_;
    std::vector<Transition> transitions_;

    static void addArc(Arcs& arcs, PlaceId p, Count weight) {
        if (weight <= 0)
            throw std::invalid_argument("Invalid arc weight");

        auto& current = arcs[p];

        if (weight > std::numeric_limits<Count>::max() - current)
            throw std::overflow_error("Arc weight overflow");

        current += weight;
    }

public:
    PlaceId addPlace(std::string name, Count tokens = 0) {
        if (tokens < 0)
            throw std::invalid_argument("Negative token count");

        places_.push_back({ std::move(name), tokens });
        return places_.size() - 1;
    }

    TransitionId addTransition(std::string name) {
        transitions_.push_back({ std::move(name), {}, {} });
        return transitions_.size() - 1;
    }

    void addInputArc(PlaceId p, TransitionId t, Count weight = 1) {
        (void)places_.at(p);
        addArc(transitions_.at(t).input, p, weight);
    }

    void addOutputArc(TransitionId t, PlaceId p, Count weight = 1) {
        (void)places_.at(p);
        addArc(transitions_.at(t).output, p, weight);
    }

    bool isEnabled(TransitionId t) const {
        for (const auto& [p, weight] : transitions_.at(t).input) {
            if (places_[p].tokens < weight)
                return false;
        }

        return true;
    }

    bool fire(TransitionId t) {
        if (!isEnabled(t))
            return false;

        const auto& tr = transitions_[t];

        for (const auto& [p, weight] : tr.output) {
            Count remaining = places_[p].tokens;

            auto it = tr.input.find(p);
            if (it != tr.input.end())
                remaining -= it->second;

            if (weight > std::numeric_limits<Count>::max() - remaining)
                throw std::overflow_error("Token count overflow");
        }

        for (const auto& [p, weight] : tr.input)
            places_[p].tokens -= weight;

        for (const auto& [p, weight] : tr.output)
            places_[p].tokens += weight;

        return true;
    }

    std::vector<TransitionId> enabledTransitions() const {
        std::vector<TransitionId> result;

        for (TransitionId t = 0; t < transitions_.size(); ++t) {
            if (isEnabled(t))
                result.push_back(t);
        }

        return result;
    }

    std::vector<Count> marking() const {
        std::vector<Count> result;

        for (const auto& p : places_)
            result.push_back(p.tokens);

        return result;
    }

    Count tokens(PlaceId p) const {
        return places_.at(p).tokens;
    }

    void printMarking() const {
        for (const auto& p : places_)
            std::cout << p.name << ": " << p.tokens << "  ";

        std::cout << '\n';
    }
};