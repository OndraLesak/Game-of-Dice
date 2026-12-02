#include "game_state.h"

GameState new_game(int target_score) { //this function set all the values to default
	GameState state;
	state.user_score = 0;
	state.computer_score = 0;
	state.turn_points = 0;
	state.dice_remaining = 6;
	state.curr_player = Player::PLAYER_1; //in our version the user always starts
	state.target_score = target_score;
	return state;
}

void new_turn(GameState& state) {
	state.turn_points = 0;
	state.dice_remaining = 6;
	if (state.curr_player == Player::PLAYER_1) {
		state.curr_player = Player::PLAYER_2;
	}
	else {
		state.curr_player = Player::PLAYER_1;
	}
}

bool winner_is(const GameState& state, Player player) {
	int score;
	if (player == Player::PLAYER_1) {
		score = state.user_score;
	}
	else {
		score = state.computer_score;
	}
	return score >= state.target_score;
}