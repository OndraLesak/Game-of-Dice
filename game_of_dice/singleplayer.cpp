#include<iostream>
#include<sstream>
#include<string>
#include<vector>
#include "rand_generator.h"
#include"scoring.h"
#include "game_state.h"
#include"gambler_ruin.h"
#include <iomanip>
#include"shared.h"



std::string player_name(Player player) {
	if (player == Player::PLAYER_1) {
		return "user";
	}
	return "PC";
}

void run_singleplayer(int goal, double gamma, int depth, std::vector<std::vector<double>> W) {
	seed_generator_from_time();
	GameState state = new_game(goal);

	while (not winner_is(state, Player::PLAYER_2) && !winner_is(state, Player::PLAYER_1)) {
		print_line("It is "+ player_name(state.curr_player)+"'s turn\n",state.curr_player);

		bool turn_over = false;

		while (not turn_over) {
			std::vector<int> roll = roll_dices(state.dice_remaining);
			print_roll(roll, state.curr_player);

			std::array<int, 7> available = count_occurrences(roll);

			// If there are no valid scoring options the turn is over automatically
			std::vector<ScoringOption> options = generate_scoring_options(available);
			if (options.empty()) {
				print_line("Bad luck! You lost " + std::to_string(state.turn_points) + " points )-;\n", state.curr_player);

				if (state.curr_player == Player::PLAYER_1) {
					print_line("Overall score is: " + std::to_string(state.user_score)+" points\n\n", Player::PLAYER_1);
				}
				else {
					print_line("Overall score is: " + std::to_string(state.computer_score)+" points\n\n", Player::PLAYER_2);
				}

				new_turn(state);
				turn_over = true;
				continue;
			}

			std::array<int, 7>selected;
			bool pass = false;

			if (state.curr_player == Player::PLAYER_2) { //is it the computerns turn?
				int opp_bucket = bucket_of(state.user_score, state.target_score);
				int chosen_index = choose_optimal_wr(options, state.dice_remaining, state.turn_points, state.computer_score, opp_bucket, state.target_score, depth, gamma, W);
				selected = options[chosen_index].dice_used;
				print_line("The PC marks dices valued at " + std::to_string(options[chosen_index].points) + " points\n", state.curr_player);
			}
			else {
				int points_scored_user = -1;//placeholder value

				while (points_scored_user == -1) {
					print_line("Mark the dices. Write 'pass' to end your turn afterwards.\n", state.curr_player);

					std::vector<int>chosen;
					pass = read_selected(chosen, state.curr_player);
					selected = count_occurrences(chosen);
					points_scored_user = score_selection(selected, available);

					if (points_scored_user == -1) { //the chosen subset is not valid
						print_line("This choice is not valid. Try again please!\n", state.curr_player);
					}
				}
			}
			int points_scored = score_selection(selected, available); //this one is global whereas points_scored_user is local
			state.turn_points += points_scored;

			int dice_used = 0;
			for (int face = 1; face <= 6; face++) {
				dice_used += selected[face];
			}
			state.dice_remaining -= dice_used;

			if (state.dice_remaining == 0) {
				print_line("You throw with all 6 dice gain - let's go!\n", state.curr_player);
				state.dice_remaining = 6;
			}

			print_line(std::to_string(state.turn_points) + " points accumulated during this turn.\n", state.curr_player);

			std::cout << "\n";

			if (state.curr_player == Player::PLAYER_2) {
				int opp_bucket = bucket_of(state.user_score, state.target_score);
				pass = not continue_turn_wr(state.dice_remaining, state.turn_points, state.computer_score, opp_bucket, state.target_score, depth, gamma, W);
			}

			if (pass) {//the player wanted to pass
				if (state.curr_player == Player::PLAYER_1) {
					state.user_score += state.turn_points;
				}
				else {
					state.computer_score += state.turn_points;
				}

				print_line("End of a turn\n", state.curr_player);
				
				if (state.curr_player == Player::PLAYER_1) {
					print_line("Overall score is: " + std::to_string(state.user_score) + " points\n\n", state.curr_player);
				}
				else {
					print_line("Overall score is: " + std::to_string(state.computer_score) + " points\n\n", state.curr_player);
				}
				new_turn(state);
				turn_over = true;
			}
		}
	}

	if (winner_is(state, Player::PLAYER_1)) {
		print_line("The user wins - congratulations!\n", Player::PLAYER_1);
	}
	else {
		print_line("Game over! The computer won... )-;\n", Player::PLAYER_2);
	}

	return;
}