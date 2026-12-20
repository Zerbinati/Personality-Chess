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
  Modified 2026-12-20 (STEP 2): store the profile identity separately from its name.
*/

#ifndef PERSONALITY_H_INCLUDED
#define PERSONALITY_H_INCLUDED

#include <string>
#include <unordered_map>

namespace Stockfish {

class Personality {
public:
    static constexpr int MinElo = 1320;
    static constexpr int MaxElo = 3190;

    Personality() = default;

    // Loads and validates a complete JSON profile. The current profile is
    // replaced only after the new file has been parsed successfully.
    bool load_from_file(const std::string& filename, std::string* error = nullptr);

    void reset();
    void print_summary() const;

    bool enabled() const { return personalityEnabled; }
    int  elo() const { return personalityEnabled ? Elo : 0; }

    int get_evaluation_param(const std::string& key, int defaultValue = 0) const;

    std::string id;
    std::string name = "Default";
    std::string description = "No description provided";
    std::string sourceFile;

    bool personalityEnabled = false;
    int  Elo = MaxElo;

    bool PersonalityBook = false;
    std::string BookFile = "<empty>";
    int BookWidth = 5;
    int BookDepth = 5;

    std::unordered_map<std::string, int> evaluation;
};

// Single source of truth used by UCI, evaluation, search and book handling.
extern Personality activePersonality;

}  // namespace Stockfish

#endif  // PERSONALITY_H_INCLUDED
