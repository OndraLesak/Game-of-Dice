#include "gambler_ruin.h"
#include<unordered_map>
#include <fstream>

int bucket_count(int target_score) { //this function calculates the number of backets based on the varied target score (which the user may set
	return (target_score / BUCKET_SIZE) + 1;
}

int bucket_of(int score, int target_score) {
	int buckets = bucket_count(target_score);
	int b = score / BUCKET_SIZE;
	if (b >= buckets - 1) {
		b = buckets - 1; //we reached the target already
	}
	return b;
}

namespace {
	int placeholder_score(int bucket, int target_score) {
		int buckets = bucket_count(target_score);
		if (bucket >= buckets - 1) {
			return target_score;
		}
		return (bucket * BUCKET_SIZE) + (BUCKET_SIZE / 2);//middle of the bucket
	}

	//this functions creates keys for the global cache
	long long make_cache_key(int dice_remaining, int turn_points, int my_score, int opp_bucket) {
		long long key = my_score;
		key = key * 100 + opp_bucket;
		key = key * 10000 + turn_points;
		key = key * 10 + dice_remaining;
		return key;
	}

	double turn_win_probability(
		int dice_remaining, int turn_points, int my_score, int opp_bucket, int target_score, int depth, 
		double GAMMA, const std::vector<std::vector<double>>& W, 
		std::unordered_map<long long, double>& cache) {

		if (my_score + turn_points >= target_score) {
			return 1.0; // taking the points now wins the game
		}

		long long key = make_cache_key(dice_remaining, turn_points, my_score, opp_bucket);
		auto found = cache.find(key);
		if (found != cache.end()) {
			return found->second;
		}

		if (depth == 0) {
			int bucket_now = bucket_of(my_score + turn_points, target_score);
			double value = 1.0 - W[opp_bucket][bucket_now];
			cache[key] = value;
			return value;
		}

		int possible_outcomes = 1;
		for (int i = 0; i < dice_remaining; i++) {
			possible_outcomes *= 6;
		}

		double sum_of_probabilities = 0.0;

		for (int outcome = 0; outcome < possible_outcomes; outcome++) {
			std::vector<int> roll;
			int temporary = outcome;
			for (int i = 0; i < dice_remaining; i++) {
				roll.push_back((temporary % 6) + 1);
				temporary /= 6;
			}

			std::array<int, 7> available = count_occurrences(roll);
			std::vector<ScoringOption> options = generate_scoring_options(available);

			if (options.empty()) {
				int bucket_before = bucket_of(my_score, target_score);
				double value = 1.0 - W[opp_bucket][bucket_before];
				sum_of_probabilities += value;
				continue;
			}

			double best_value = 0.0;
			for (const ScoringOption& option : options) {
				int new_turn_points = turn_points + option.points;

				int dice_used = 0;
				for (int face = 1; face <= 6; face++) {
					dice_used += option.dice_used[face];
				}
				int dice_remaining_now = dice_remaining - dice_used;
				if (dice_remaining_now == 0) {
					dice_remaining_now = 6;
				}

				double value_if_take;
				if (my_score + new_turn_points >= target_score) {
					value_if_take = 1.0;
				}
				else {
					int bucket_now = bucket_of(my_score + new_turn_points, target_score);
					value_if_take = 1.0 -W[opp_bucket][bucket_now];
				}

				double value_if_continue = turn_win_probability(dice_remaining_now, new_turn_points, my_score, opp_bucket, target_score, depth - 1,GAMMA, W, cache);
				double weighted_if_continue = value_if_continue * GAMMA;
				
				double value;
				if (value_if_take > weighted_if_continue) {
					value = value_if_take;
				}
				else {
					value = weighted_if_continue;
				}
				if (value > best_value) {
					best_value = value;
				}
			}
			sum_of_probabilities += best_value;
		}
		double result = sum_of_probabilities / possible_outcomes;
		cache[key] = result;
		return result;
	}

}

std::vector<std::vector<double>> compute_win_table(int target_score, int iterations, int turn_depth, double GAMMA) {
	int buckets = bucket_count(target_score);
	int top = buckets - 1;

	std::vector<std::vector<double>> W(buckets, std::vector<double>(buckets, 0.5));

	for (int a = 0; a < buckets; a++) {
		for (int b = 0; b < buckets; b++) {
			if (a == top) {
				W[a][b] = 1.0; //already reached the target score - no point in continuing
			}
			else if (b == top) {
				W[a][b] = 0.0; // opp reached the target. game is lost
			}
		}
	}

	for (int j = 0; j < iterations; j++) {
		std::vector<std::vector<double>> new_W = W;
		std::unordered_map<long long, double>cache;

		for (int a = 0; a < top; a++) {
			for (int b = 0; b < top; b++) {
				int my_score = placeholder_score(a, target_score);
				new_W[a][b] = turn_win_probability(6, 0, my_score, b, target_score, turn_depth, GAMMA, W, cache);
			}
		}
		W = new_W;
	}
	return W;
}

int choose_optimal_wr(const std::vector<ScoringOption>& options, int dice_remaining, int turn_ponts, int my_score, int opp_bucket,
	int target_score, int turn_depth, double GAMMA, const std::vector<std::vector<double>>& W) {
	int best_index = 0;
	double best_value = -1.0; //placeholder value

	for (int i = 0; i < static_cast<int>(options.size()); i++) {
		int new_turn_points = turn_ponts + options[i].points;

		int dice_used = 0;
		for (int face = 1; face <= 6; face++) {
			dice_used += options[i].dice_used[face];
		}
		int dice_remaining_now = dice_remaining - dice_used;
		if (dice_remaining_now == 0) {
			dice_remaining_now = 6;
		}

		double value_if_take;
		if (my_score + new_turn_points >= target_score) {
			value_if_take = 1.0;
		}
		else {
			int bucket_now = bucket_of(my_score + new_turn_points, target_score);
			value_if_take = 1.0 - W[opp_bucket][bucket_now];
		}

		std::unordered_map<long long, double>cache;
		double value_if_continue = turn_win_probability(dice_remaining_now, new_turn_points, my_score, opp_bucket, target_score, turn_depth - 1, GAMMA, W, cache);
		double weighted_if_continue = value_if_continue * GAMMA;

		double value;
		if (value_if_take > weighted_if_continue) {
			value = value_if_take;
		}
		else {
			value = weighted_if_continue;
		}

		if (value > best_value) {
			best_value = value;
			best_index = i;
		}
	}
	return best_index;
}

bool continue_turn_wr(int dice_remaining, int turn_points, int my_score, int opp_bucket, int target_score,
	int turn_depth, double GAMMA, const std::vector<std::vector<double>>& W) {

	std::unordered_map<long long, double> cache;
	double win_porbability_continue = turn_win_probability(dice_remaining, turn_points, my_score, opp_bucket, target_score, turn_depth, GAMMA, W, cache);
	double weighted_if_continue = win_porbability_continue * GAMMA;
	int bucket_now = bucket_of(my_score + turn_points, target_score);
	double win_porbability_take = 1.0 - W[opp_bucket][bucket_now];

	return weighted_if_continue > win_porbability_take;
}

void save_win_table(double GAMMA,const std::vector<std::vector<double>>& W, int target_score, int bucket_size) {
	std::ofstream out("win_table.txt");

	out << target_score << " " << bucket_size << " "<<GAMMA<<"\n"; //this will tell us for which game the table was counted

	for (const std::vector<double>& row : W) {
		for (double value : row) {
			out << value << " ";
		}
		out << "\n";
	}
	out.close();
}

bool load_win_table(int target_score, int bucket_size, double GAMMA, std::vector<std::vector<double>>& out_W) {
	std::ifstream in("win_table.txt"); //the file does not exist
	if (!in) {
		return false;
	}

	int s_target_score;
	int s_bucket_size;
	double s_GAMMA;
	in >> s_target_score >> s_bucket_size>>s_GAMMA;

	if (s_target_score != target_score || s_bucket_size != bucket_size||s_GAMMA!=GAMMA) {
		return false; // the files differs
	}

	int buckets = bucket_count(target_score);
	out_W.assign(buckets, std::vector<double>(buckets, 0.0));

	for (int a = 0; a < buckets; a++) {
		for (int b = 0; b < buckets; b++) {
			in >> out_W[a][b]; //load into memomory
		}
	}

	return true;
}