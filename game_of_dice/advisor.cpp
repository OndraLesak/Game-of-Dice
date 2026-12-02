#include<iostream>
#include<vector>
#include"scoring.h"
#include"gambler_ruin.h"
#include"shared.h"
#include "advisor.h"
#include<sstream>

void run_advisor() {
	std::cout << "Your score: ";
	int my_score;
	std::cin >> my_score;

	std::cout << "Your opponent's score: ";
	int opp_score;
	std::cin >> opp_score;

	std::cout << "The target score: ";
	int target_score;
	std::cin >> target_score;

	std::cout << "The points you accumulated durng this turn: ";
	int turn_points;
	std::cin >> turn_points;
	std::cin.ignore();

	std::vector<std::vector<double>> W;
	bool loaded = load_win_table(target_score, BUCKET_SIZE, GAMMA, W);
	if (not loaded) {
		std::cout << "Initializing the decision table...\n";
		W = compute_win_table(target_score, 15, 2, GAMMA);
		save_win_table(GAMMA, W, target_score, BUCKET_SIZE);
	}

	std::cout << "Write the dice you got: ";
	std::vector<int> roll;
	std::string line;
	std::getline(std::cin, line);
	std::istringstream stream(line);
	int value;
	while (stream >> value) {
		roll.push_back(value);
	}

	std::array<int, 7> available = count_occurrences(roll);
	std::vector<ScoringOption> options = generate_scoring_options(available);

	if (options.empty()) {
		std::cout << "There is no valid combination\n";
		std::cout << "You loose all your accumulated points\n";
		return;
	}

	int dice_remaining = static_cast<int>(roll.size());
	int opp_bucket = bucket_of(opp_score, target_score);
	int index = choose_optimal_wr(options, dice_remaining, turn_points, my_score, opp_bucket, target_score, DEPTH, GAMMA, W);

	std::cout << "\nSuggestion: ";
	for (int face = 1; face <= 6; face++) {
		for (int i = 0; i < options[index].dice_used[face]; i++) {
			std::cout << face << " ";
		}
	}
	std::cout << "\n";

	int new_turn_points = turn_points + options[index].points;
	int dice_used = 0;
	for (int face = 1; face <= 6; face++) {
		dice_used += options[index].dice_used[face];
	}

	int dice_remaining_new = dice_remaining - dice_used;
	if (dice_remaining_new == 0) {
		dice_remaining_new = 6;
	}

	bool _continue = continue_turn_wr(dice_remaining_new, new_turn_points, my_score, opp_bucket, target_score, DEPTH, GAMMA, W);

	if (_continue) {
		std::cout << "Throw again!\n";
	}
	else {
		std::cout << "Take yout points\n";
	}

}