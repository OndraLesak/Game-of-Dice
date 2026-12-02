#ifndef COMMON_H
#define COMMON_H

#include <vector>
#include"game_state.h"
#include<string>

const int GOAL = 5000;
const int DEPTH = 2; //we will work with 3 for now and test later
const double GAMMA = 1;

void print_line(const std::string& text, Player player);

bool read_selected(std::vector<int>& out_values, Player player);

void print_roll(const std::vector<int>& roll, Player player);

std::vector<int> roll_dices(int count);

#endif