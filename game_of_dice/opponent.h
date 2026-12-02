#ifndef OPPONENT_H
#define OPPONENT_H

#include<array>
#include<vector>
#include"scoring.h"

//this function calculates the expected value of continuing including loss to a certain depth
double EV_turn(int dice_remaining, int turn_points, int depth);

//this function maximizes expected value of each subset
int choose_optimal(const std::vector<ScoringOption>& options,int dice_remaining, int turn_points, int depth);

//Decision if to continue or not
bool continue_turn(int dice_remaining, int turn_points, int depth);

#endif 