#include <iostream>
#include<sstream>
#include<string>
#include<vector>
#include"rand_generator.h"
#include "scoring.h"
#include"game_state.h"
#include "multiplayer.h"
#include"shared.h"

namespace {
	std::string player_name(Player player) {
		if (player == Player::PLAYER_1) {
			return "Player 1";
		}
		else {
			return "Player 2";
		}
	}
}

void run_multiplayer(int goal) {
	seed_generator_from_time();

	GameState state = new_game(goal);

	while (not winner_is(state, Player::PLAYER_1) && not winner_is(state, Player::PLAYER_2)) {
		print_line("It is " + player_name(state.curr_player) + "\n", state.curr_player);

		int curr_score;

		if (state.curr_player == Player::PLAYER_1) {
			curr_score = state.user_score;
		}
		else {
			curr_score = state.computer_score;
		}
		print_line("Overall score is " + std::to_string(curr_score) + " points.\n", state.curr_player);

		bool turn_over = false;

		while (not turn_over) {
			std::vector<int> roll = roll_dices(state.dice_remaining);
			print_roll(roll, state.curr_player);

			std::array<int, 7> available = count_occurrences(roll);
			std::vector<ScoringOption>options = generate_scoring_options(available);

			if (options.empty()) {
				print_line("You lost " + std::to_string(state.turn_points) + " points. Better luck next time.\n", state.curr_player);
				new_turn(state);
				turn_over = true;
				continue;
			}
			std::array<int, 7>selected;
			bool pass = false;
			int points_scored_by_user = -1;

			while (points_scored_by_user == -1) {
				print_line("Please mark dices - write 'pass' to end turn.\n", state.curr_player);
				std::vector<int> choosen;
				pass = read_selected(choosen, state.curr_player);
				selected = count_occurrences(choosen);
				points_scored_by_user = score_selection(selected, available);
				if (points_scored_by_user == -1) {
					print_line("This choice is not valid; try again please\n", state.curr_player);
				}
			}

			state.turn_points += points_scored_by_user;

			int dice_used = 0;
			for (int face = 1; face <= 6; face++) {
				dice_used += selected[face];
			}

			state.dice_remaining -= dice_used;

			if (state.dice_remaining == 0) {
				print_line("You throw all 6 agin, let's go!\n", state.curr_player);
				state.dice_remaining = 6;
			}
			print_line("You scored " + std::to_string(state.turn_points) + " points during this turn\n", state.curr_player);
			
			if (pass) {
				if (state.curr_player == Player::PLAYER_1) {
					state.user_score += state.turn_points;
				}
				else {
					state.computer_score += state.turn_points;
				}
				print_line("The turn is over\n", state.curr_player);
				new_turn(state);
				turn_over = true;
			}
		
		}
	}
	std::cout << "Game over\n";
	if (winner_is(state, Player::PLAYER_1)) {
		print_line("Player 1 won, congratulations!", Player::PLAYER_1);
	}
	else {
		print_line("Player 2 won, congratulations!", Player::PLAYER_2);
	}
}