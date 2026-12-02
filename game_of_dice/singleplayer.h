#ifndef SINGLEPLAYER_H
#define SINGLEPLAYER_H

#include <vector>
#include"gamemode.h"
#include"game_state.h"

void run_singleplayer(int goal, double gamma,int depth, std::vector<std::vector<double>> W);

void print_line(const std::string& text, Player player);

bool read_selected(std::vector<int>& out_values);

double gamma_input();

void print_roll(const std::vector<int>& roll, Player player);

std::string player_name(Player player);

#endif
