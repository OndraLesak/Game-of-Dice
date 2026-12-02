#ifndef  SCORING_H
#define SCORING_H

#include <vector>
#include <array>

std::array<int, 7> count_occurrences(const std::vector<int>& roll);

int score_selection(const std::array<int, 7>& selected, const std::array<int, 7>& available);

struct ScoringOption {
	std::array<int, 7>dice_used;
	int points;
};

std::vector<ScoringOption> generate_scoring_options(const std::array<int, 7>& available);

#endif