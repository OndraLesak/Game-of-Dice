#include "rand_generator.h"
#include <chrono>
#include<vector>

unsigned short state = 0x1234; //we should assign this variable a non-zero value, so that the algorythm dos not break in any case

void seed_generator(unsigned short seed) {
	if (seed != 0) { // we make sure again the value is non-zero
		state = seed;
	}
}

void seed_generator_from_time() {
	auto now = std::chrono::high_resolution_clock::now();
	auto nanosec = now.time_since_epoch().count();
	unsigned short seed = static_cast<unsigned short>(nanosec); //we change the type even thou we loose most of the information
	seed_generator(seed);
}

int roll_a_dice() { //LFSR
	unsigned short bit = (state ^ (state >> 2) ^ (state >> 3) ^ (state >> 5)) & 1;
	state = (state >> 1) | (bit << 15);
	return(state % 6) + 1;
}