#include "scoring.h"

std::array<int, 7> count_occurrences(const std::vector<int>& roll) {
	std::array<int, 7> counts = { 0 };
	for (int value : roll) {
		counts[value]++;
	}
	return counts;
}

namespace { //the following functions will be used inside this file only
	int single_die(int face) { //this function avaluates dice singularily
		if (face == 1) {
			return 100;
		}

		if (face == 5) {
			return 50;
		}
		return 0;
	}

	int triplets(int face, int count) {
		int base_value;
		switch (face) { //in the following switch we calculate the base value with doubling
		case 1:
			base_value = 1000;
			break;
		case 2:
			base_value = 200;
			break;
		case 3:
			base_value = 300;
			break;
		case 4:
			base_value = 400;
			break;
		case 5:
			base_value = 500;
			break;
		case 6:
			base_value = 600;
			break;
		default:
			return 0;
		}
	
		int extra_dice = count - 3;
		int value = base_value;
		for (int i = 0; i < extra_dice; i++) {
			value *= 2;
		}

		return value;
	}
}

int score_selection(const std::array<int, 7>& selected, const std::array<int, 7>& available) {
	for (int face = 1; face <= 6; face++) { //this calculates if the selection is a valid subset
		if (selected[face] > available[face]) {
			return -1;
		}
	}

	int selected_dice = 0; // the user must select at least some dice
	for (int face = 1; face <= 6; face++) {
		selected_dice += selected[face];
	}
	if (selected_dice == 0) {
		return -1;
	}

	//as we cannot know where user will place his stright with others
	static const std::array<std::array<int, 7>, 4> positions = { {
		{0,0,0,0,0,0,0}, //there is no straight
		{0,1,1,1,1,1,1}, //full straight - all positions are taken
		{0,1,1,1,1,1,0}, //small or big stright DOWN
		{0,0,1,1,1,1,1}, //small or big UP
} };
	static const int p_value[4] = { 0,1500,500,750 };
	int optimal_total = -1; //placeholder value, everyrthing is better
	std::array<int, 7>remainder = selected;

	for (int p = 0; p < 4; p++) {
		bool fits = true;
		std::array<int, 7> remainder = selected; //reset

		for (int face = 1; face <= 6; face++) {
			if (selected[face] < positions[p][face]) {
				fits = false;
				break;
			}
			remainder[face] -= positions[p][face];
		}
		if (not fits) {
			continue;
		}
		int remainder_total = 0;
		bool remainder_valid = true;

		for (int face = 1; face <= 6; face++) {
			int count = remainder[face];
			if (count == 0) {
				continue;
			}
			if (count >= 3) {
				remainder_total += triplets(face, count);
			}
			else if (face == 1 || face == 5) {
				remainder_total += count * single_die(face);
			}
			else {
				remainder_valid = false;
				break;
			}
		}

		if (not remainder_valid) {
			continue;
		}

		int total = p_value[p] + remainder_total;
		if (total > optimal_total) {
			optimal_total = total;
		}
	}
	return optimal_total;
}

namespace { //we try to generate all playable subsets of a given throw
	void build_subsets(int face,
			std::array<int, 7>& selected,
			const std::array<int, 7>& available,
			std::vector<ScoringOption>& results) {
		if (face > 6) { //basecase
			int points = score_selection(selected, available);
			if (points > 0) {
				ScoringOption option;
				option.dice_used = selected;
				option.points = points;
				results.push_back(option);
			}
			return;
		}
		for (int count = 0; count <= available[face]; count++) { //recursive case
			selected[face] = count;
			build_subsets(face + 1, selected, available, results);
		}
		selected[face] = 0; //clean-up
	}
}

std::vector<ScoringOption> generate_scoring_options(const std::array<int, 7>& available) {
	std::vector<ScoringOption> results;
	std::array<int, 7>selected = { 0 };

	build_subsets(1, selected, available, results);

	return results;
}