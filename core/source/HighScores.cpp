#include "HighScores.h"

#include "utilities/AssetManager.h"

#include <sstream>

namespace HighScores {

	std::array<std::vector<std::pair<std::string, microseconds>>, 100> scores;

	void load() {
		std::istringstream file(AssetManager::loadTextFile("data/scores.txt"));
		std::string line;
		while (std::getline(file, line)) {
			std::stringstream ss(line);
			int level;
			unsigned long score;
			std::string player;
			ss >> level >> player >> score;
			scores[level].emplace_back(player, score);
		}
	}

	void save() {
		std::ostringstream ss;
		for (int i = 0; i < scores.size(); i++) {
			const auto& l = scores[i];
			for (const auto& score : l)
				ss << i << " " << score.first << " " << score.second << "\n";
		}
		AssetManager::saveTextFile("data/scores.txt", ss.str());
	}

	int add(int level, const std::string& player, microseconds score) {
		int pos = 0;
		for (; pos < scores[level].size(); pos++) {
			auto& s = scores[level][pos];
			if (s.first == player) {
				if (score < s.second) {
					s.second = score;
					save();
					return pos; // Improved on own score
				} return -1; // Did not improve on own score
			}
			if (score < s.second) {
				scores[level].insert(scores[level].begin() + pos, std::make_pair(player, score));
				for (int p = pos + 2; p < scores[level].size(); p++) {
					if (scores[level][p].first == player) {
						scores[level].erase(scores[level].begin() + p);
						break;
					}
				}
				save();
				return pos; // Improved on own score
			}
		}
		scores[level].emplace_back(player, score);
		save();
		return pos; // Improved on own score
	}

}
