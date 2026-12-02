#ifndef GAME_STATE_H
#define GAME_STATE_H

enum class Player { //this enum determins whos turn it is
	PLAYER_1,
	PLAYER_2
};

struct GameState {
	int user_score;
	int computer_score;
	int turn_points;
	int dice_remaining;
	Player curr_player;
	int target_score; //this will have deflaut value 10K, that may be changed
};

GameState new_game(int target_score = 10000);
void new_turn(GameState& state);
bool winner_is(const GameState& state, Player winner);

#endif