#include"opponent.h"
#include <unordered_map>

/*This is historic and dead code, which is not used anywhere; however, it may be very usefull in the future.*/
namespace {
	std::unordered_map<long long, double>ev_cache;

	long long create_key(int dice_remaining, int turn_points, int depth) {
		long long key = turn_points; //the folowing product will hash all thre parameters
		key = (key * 10) + dice_remaining; //this is always a one digit numbre
		key = (key * 10) + depth; //we will have to make sure the depth is less than 10 which however should suffice.
		return key;
	}
}

double EV_turn(int dice_remaining, int turn_points, int depth) {
	if (depth == 0) {//basecase
		return turn_points;
	}

	//here we create the key and search the cache
	long long key = create_key(dice_remaining, turn_points, depth);
	auto found = ev_cache.find(key);
	if (found != ev_cache.end()) { //we found the key in the cahce
		return found->second;
	}

	int possible_outcomes = 1;
	for (int i = 0; i < dice_remaining; i++) {
		possible_outcomes *= 6;
	}
	double sum_of_points = 0.0;

	for (int outcome = 0; outcome < possible_outcomes; outcome++) {
		std::vector<int> roll;
		int temporary = outcome;
		for (int i = 0; i < dice_remaining; i++) {
			roll.push_back((temporary % 6) + 1);
			temporary /= 6;
		}

		std::array<int, 7> available = count_occurrences(roll);
		std::vector<ScoringOption>options = generate_scoring_options(available);

		if (options.empty()) { //leaaf, the turn would be over
			sum_of_points += 0.0;
			continue;
		}

		double optimal = 0.0;//placeholder value
		for (const ScoringOption& option : options) {
			int new_turn_points = turn_points + option.points;
			int dice_used = 0;
			for (int face = 1; face <= 6; face++) {
				dice_used += option.dice_used[face];
			}
			int dice_remaining_now = dice_remaining - dice_used;
			if (dice_remaining_now == 0) {
				dice_remaining_now = 6;//reset after 6 were chosen
			}

			double value_if_pass = new_turn_points;
			double value_if_continue = EV_turn(dice_remaining_now, new_turn_points, depth - 1); //reccursion
			double value;

			if (value_if_pass > value_if_continue) {
				value = value_if_pass;
			}
			else {
				value = value_if_continue;
			}

			if (value > optimal) {
				optimal = value;
			}
		}
		sum_of_points += optimal; //the best outcome in this branch
	}
	double result = sum_of_points / possible_outcomes; //sum of points times probability - that is ev
	ev_cache[key] = result; //add to cache
	return result;
}

int choose_optimal(const std::vector<ScoringOption>& options,int dice_remaining, int turn_points, int depth) {
	int best_index = 0;
	double best_value = -1.0;//a plaveholder value

	for (int i = 0; i < static_cast<int>(options.size()); i++) {
		int new_turn_points = turn_points + options[i].points;
		int dice_used = 0;

		for (int face = 1; face <= 6; face++) {
			dice_used += options[i].dice_used[face];
		}
		int dice_remaining_now = dice_remaining - dice_used;
		
		if (dice_remaining_now == 0) {
			dice_remaining_now = 6; // you thow with all again
		}
		double value_if_pass = new_turn_points;
		double value_if_continue = EV_turn(dice_remaining_now, new_turn_points, depth - 1);
		
		double value;
		if (value_if_pass > value_if_continue) {
			value = value_if_pass;
		}
		else {
			value = value_if_continue;
		}
		if (value > best_value) {
			best_value = value;
			best_index = i;
		}
	}
	return best_index;
}

bool continue_turn(int dice_remaining, int turn_points, int depth) {
	double EV_continue = EV_turn(dice_remaining, turn_points, depth);
	return EV_continue>turn_points;
}