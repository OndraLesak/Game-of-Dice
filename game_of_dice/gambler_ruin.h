#ifndef GAMBLER_RUIN_H
#define GAMBLER_RUIN_H

#include<vector>
#include"scoring.h"

const int BUCKET_SIZE = 1000;

int bucket_of(int score, int target_score);

int bucket_count(int target_score);

//find the best option based on gamblers ruin
int choose_optimal_wr(const std::vector<ScoringOption>& options, int dice_remaining, int turn_ponts, int my_score, int opp_bucket,
	int target_score, int turn_depth, double GAMMA, const std::vector<std::vector<double>>& W);

bool continue_turn_wr(int dice_remaining, int turn_points, int my_score, int opp_bucket, int target_score,
	int turn_depth, double GAMMA,const std::vector<std::vector<double>>& W);

void save_win_table(double GAMMA, const std::vector<std::vector<double>>& W, int target_score, int bucket_size);

bool load_win_table(int target_score, int bucket_size, double GAMMA, std::vector<std::vector<double>>& out_W);

std::vector<std::vector<double>> compute_win_table(int target_score, int iterations, int turn_depth, double GAMMA);

#endif