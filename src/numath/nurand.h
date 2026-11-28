#ifndef NURAND_H
#define NURAND_H

#include "../types.h"

// Float random seed.
extern u32 fseed;

// Current random number.
#ifdef PORT /* initialised in the DOL: provided by port_dol_data.c */
extern struct nunrand_s global_rand;
#else
static struct nunrand_s global_rand;
#endif

// Get a random number.
long NuRand(struct nunrand_s* rand);

// Set the float seed.
void NuRandSeed(u32 seed);

// Fetch a random float.
f32 NuRandFloat();


#endif // !NURAND_H
