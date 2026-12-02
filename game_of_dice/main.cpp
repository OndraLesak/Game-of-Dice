#include<iostream>
#include "singleplayer.h"
#include"multiplayer.h"
#include"advisor.h"
#include"gamemode.h"
#include"gambler_ruin.h"
#include"game_state.h"
#include "shared.h"

GameMode select_gamemode() {
	std::cout << "Choose gamemode:\n";
	std::cout << "1\tSingleplayer (the user agains the computer)\n";
	std::cout << "2\tMultiplayer (2 users)\n";
	std::cout << "3\tAdvisor (Advises the user on how to play given a set of dice)\n";

	int choice;
	std::cin >> choice;
	std::cin.ignore();

	if (choice == 1) {
		return GameMode::SINGLEPLAYER;
	}
	if (choice == 2) {
		return GameMode::MULTIPLAYER;
	}
	if (choice == 3) {
		return GameMode::ADVISOR;
	}
	return GameMode::INVALID;
}

int main() {
	std::cout << "Initializing...\n";
	//prepared for multithreading
	std::vector<std::vector<double>> W;
	bool table_is_ready = load_win_table(GOAL, BUCKET_SIZE, GAMMA, W);
	if (not table_is_ready) {
		std::cout << "I am preparing the decision table...";
		W = compute_win_table(GOAL, 4, 2, GAMMA);
		save_win_table(GAMMA, W, GOAL, BUCKET_SIZE);
	}

	GameMode gamemode = select_gamemode(); //ui_module

	if (gamemode == GameMode::SINGLEPLAYER) {
		run_singleplayer(GOAL, GAMMA, DEPTH, W);
	}
	else if (gamemode == GameMode::MULTIPLAYER) {
		run_multiplayer(GOAL);
	}
	else if (gamemode == GameMode::ADVISOR) {
		run_advisor();
	}
	else {
		std::cout << "Invalid gamemode\n";
	}

	return 0;
}