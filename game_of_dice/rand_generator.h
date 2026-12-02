#ifndef RAND_GENERATOR_H
#define RAND_GENERATOR_H

#include <vector>

void seed_generator(unsigned short seed); //this function is good for running test

void seed_generator_from_time(); //this function generates a number based on the current time

int roll_a_dice();

#endif