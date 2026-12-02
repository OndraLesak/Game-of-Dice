#include <iostream>
#include"game_state.h"
#include<vector>
#include "shared.h"
#include<string>
#include<sstream>
#include"rand_generator.h"

void print_line(const std::string& text, Player player) {
	if (player == Player::PLAYER_2) {
		std::cout << "\t\t\t\t";
	}
	std::cout << text;
}

bool read_selected(std::vector<int>& out_values, Player player) {
	while (true) {
		std::string line;
		std::getline(std::cin, line);

		std::istringstream stream(line);
		std::string token;
		bool pass = false;
		bool valid = true;
		std::vector<int> temporary_values;
		
		while (stream >> token) {
			if (token == "pass") {
				pass = true;
			}
			else {
				try {
					temporary_values.push_back(std::stoi(token));
				}
				catch (const std::invalid_argument&) {
					std::cout << "Invalid input '" << token << "'\n";
					valid = false;
					break;
				}
			}
		}
		if (valid == true) {
			out_values = temporary_values;
			return pass;
		}
	}
}

void print_roll(const std::vector<int>& roll, Player player) {
	print_line("Thrown dice: ", player);
	for (int value : roll) {
		std::cout << value << " ";
	}
	std::cout << "\n";
}

std::vector<int> roll_dices(int count) {//this fnction rolls the adequate number of dice
	std::vector<int> result;
	for (int i = 0; i < count; i++) {
		result.push_back(roll_a_dice());
	}
	return result;
}