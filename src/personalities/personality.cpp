/*
  Stockfish, a UCI chess playing engine derived from Glaurung 2.1
  Copyright (C) 2004-2023 The Stockfish developers (see AUTHORS file)

  Stockfish is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  Stockfish is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

/*
  This file is part of the modified Personality engine.
  Modified 2026-12-19: normalized the upstream license header.
  Modified 2026-12-20 (STEP 2): require the JSON profile ID and report it on successful loading.
*/

#include "personality.h"

#include <array>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <utility>

#include "../nlohmann/json.hpp"

namespace Stockfish {

namespace {

using json = nlohmann::json;

struct ParameterSpec {
    const char* name;
    int minValue;
    int maxValue;
};

constexpr std::array<ParameterSpec, 23> ParameterSpecs{{
    {"Aggressiveness",       0, 50},
    {"RiskTaking",           0, 50},
    {"KingSafety",           0, 50},
    {"PieceActivity",        0, 50},
    {"PawnStructure",        0, 50},
    {"KnightPair",           0, 50},
    {"BishopPair",           0, 50},
    {"Defense",              0, 50},
    {"EndgameKnowledge",     0, 50},
    {"PieceSacrifice",       0, 50},
    {"CenterControl",        0, 50},
    {"PositionClosure",      0, 50},
    {"PieceTrade",           0, 50},
    {"KingAttack",           0, 50},
    {"PositionalSacrifice",  0, 50},
    {"KnightVsBishop",     -50, 50},
    {"PawnPush",             0, 50},
    {"OpenFileControl",      0, 50},
    {"RookActivity",         0, 50},
    {"PawnStorm",            0, 50},
    {"SacrificeFrequency",   0, 50},
    {"KingMobility",         0, 50},
    {"PieceCoordination",    0, 50},
}};

const ParameterSpec* find_spec(const std::string& key) {
    for (const auto& spec : ParameterSpecs)
        if (key == spec.name)
            return &spec;

    return nullptr;
}

constexpr std::array<const char*, 12> TopLevelKeys{{
    "id", "name", "description", "Personality", "Elo", "Elo_Note",
    "PersonalityBook", "BookFile", "BookWidth", "BookDepth",
    "evaluation", "explanation"
}};

bool allowed_top_level_key(const std::string& key) {
    for (const char* allowed : TopLevelKeys)
        if (key == allowed)
            return true;
    return false;
}

bool read_int(const json& object, const char* key, int defaultValue, int& value,
              std::string& error) {
    if (!object.contains(key)) {
        value = defaultValue;
        return true;
    }

    if (!object[key].is_number_integer()) {
        error = std::string("Field '") + key + "' must be an integer";
        return false;
    }

    value = object[key].get<int>();
    return true;
}

}  // namespace

Personality activePersonality;

void Personality::reset() {
    *this = Personality{};
}

bool Personality::load_from_file(const std::string& filename, std::string* errorOut) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        if (errorOut)
            *errorOut = "Unable to open file: " + filename;
        return false;
    }

    try {
        json document;
        file >> document;

        if (!document.is_object()) {
            if (errorOut)
                *errorOut = "The JSON root must be an object";
            return false;
        }

        for (const auto& [key, value] : document.items()) {
            (void) value;
            if (!allowed_top_level_key(key)) {
                if (errorOut)
                    *errorOut = "Unknown top-level JSON field: " + key;
                return false;
            }
        }

        Personality candidate;
        candidate.sourceFile = filename;

        if (!document.contains("id") || !document["id"].is_string()
            || document["id"].get<std::string>().empty())
            throw std::runtime_error("Field 'id' must be a nonempty string");

        if (document.contains("name") && !document["name"].is_string())
            throw std::runtime_error("Field 'name' must be a string");
        if (document.contains("description") && !document["description"].is_string())
            throw std::runtime_error("Field 'description' must be a string");
        if (document.contains("Personality") && !document["Personality"].is_boolean())
            throw std::runtime_error("Field 'Personality' must be a boolean");
        if (document.contains("PersonalityBook") && !document["PersonalityBook"].is_boolean())
            throw std::runtime_error("Field 'PersonalityBook' must be a boolean");
        if (document.contains("BookFile") && !document["BookFile"].is_string())
            throw std::runtime_error("Field 'BookFile' must be a string");

        candidate.id = document["id"].get<std::string>();
        candidate.name = document.value("name", std::string("Default"));
        candidate.description = document.value("description", std::string("No description provided"));
        candidate.personalityEnabled = document.value("Personality", true);
        candidate.PersonalityBook = document.value("PersonalityBook", false);

        std::string error;
        if (!read_int(document, "Elo", MaxElo, candidate.Elo, error)
            || !read_int(document, "BookWidth", 5, candidate.BookWidth, error)
            || !read_int(document, "BookDepth", 5, candidate.BookDepth, error)) {
            if (errorOut)
                *errorOut = error;
            return false;
        }

        if (candidate.Elo < MinElo || candidate.Elo > MaxElo) {
            if (errorOut) {
                std::ostringstream os;
                os << "Elo must be in the range " << MinElo << ".." << MaxElo;
                *errorOut = os.str();
            }
            return false;
        }

        if (candidate.BookWidth < 1 || candidate.BookWidth > 20) {
            if (errorOut)
                *errorOut = "BookWidth must be in the range 1..20";
            return false;
        }

        if (candidate.BookDepth < 1 || candidate.BookDepth > 30) {
            if (errorOut)
                *errorOut = "BookDepth must be in the range 1..30";
            return false;
        }

        const std::string configuredBook = document.value("BookFile", std::string("<empty>"));
        if (configuredBook.empty() || configuredBook == "<empty>")
            candidate.BookFile = "<empty>";
        else
            // Profiles store only a file name. Older values such as
            // "books/tal.bin" are normalized automatically.
            candidate.BookFile = std::filesystem::path(configuredBook).filename().string();

        if (candidate.PersonalityBook && candidate.BookFile == "<empty>") {
            if (errorOut)
                *errorOut = "PersonalityBook is true but BookFile is empty";
            return false;
        }

        if (document.contains("evaluation")) {
            if (!document["evaluation"].is_object()) {
                if (errorOut)
                    *errorOut = "Field 'evaluation' must be an object";
                return false;
            }

            for (const auto& [key, value] : document["evaluation"].items()) {
                const ParameterSpec* spec = find_spec(key);
                if (!spec) {
                    if (errorOut)
                        *errorOut = "Unknown evaluation parameter: " + key;
                    return false;
                }

                if (!value.is_number_integer()) {
                    if (errorOut)
                        *errorOut = "Evaluation parameter '" + key + "' must be an integer";
                    return false;
                }

                const int parsed = value.get<int>();
                if (parsed < spec->minValue || parsed > spec->maxValue) {
                    if (errorOut) {
                        std::ostringstream os;
                        os << "Evaluation parameter '" << key << "' must be in the range "
                           << spec->minValue << ".." << spec->maxValue;
                        *errorOut = os.str();
                    }
                    return false;
                }

                candidate.evaluation.emplace(key, parsed);
            }
        }

        if (document.contains("explanation")) {
            if (!document["explanation"].is_object()) {
                if (errorOut)
                    *errorOut = "Field 'explanation' must be an object";
                return false;
            }

            for (const auto& [key, value] : document["explanation"].items()) {
                if (!find_spec(key)) {
                    if (errorOut)
                        *errorOut = "Unknown explanation parameter: " + key;
                    return false;
                }
                if (!value.is_string()) {
                    if (errorOut)
                        *errorOut = "Explanation for '" + key + "' must be a string";
                    return false;
                }
            }
        }

        // Missing supported parameters have a neutral value of zero. This keeps
        // older and partial profiles loadable without retaining values from the
        // previously active profile.
        for (const auto& spec : ParameterSpecs)
            candidate.evaluation.try_emplace(spec.name, 0);

        *this = std::move(candidate);
        return true;
    }
    catch (const std::exception& e) {
        if (errorOut)
            *errorOut = std::string("JSON parse/validation error: ") + e.what();
        return false;
    }
}

int Personality::get_evaluation_param(const std::string& key, int defaultValue) const {
    const auto it = evaluation.find(key);
    return it == evaluation.end() ? defaultValue : it->second;
}

void Personality::print_summary() const {
    std::cout << "info string Personality loaded: " << name << std::endl;
    std::cout << "info string Personality ID: " << id << std::endl;
    std::cout << "info string Personality enabled: "
              << (personalityEnabled ? "true" : "false") << std::endl;
    std::cout << "info string Personality Elo: " << Elo << std::endl;
    std::cout << "info string Personality book: "
              << (PersonalityBook ? BookFile : "disabled")
              << " width=" << BookWidth
              << " depth=" << BookDepth << std::endl;

    for (const auto& spec : ParameterSpecs)
        std::cout << "info string Personality parameter " << spec.name << "="
                  << get_evaluation_param(spec.name, 0) << std::endl;
}

}  // namespace Stockfish
