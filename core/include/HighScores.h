#ifndef HIGH_SCORES_H
#define HIGH_SCORES_H

#include <array>
#include <string>
#include <vector>

#include "TypeAlias.h"


namespace HighScores {
	void load();
	void save();
	int add(int level, const std::string& player, microseconds score);

	extern std::array<std::vector<std::pair<std::string, microseconds>>, 100> scores; // scores[levelNumber][position]
}


#endif // HIGH_SCORES_H
