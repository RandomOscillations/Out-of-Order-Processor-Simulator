#ifndef FETCH_H
#define FETCH_H

#include "sim_proc.h"

void Fetch();
void init_fetch();
bool is_fetch_stalled();

extern int fetch_index;
extern bool fetch_stall;

#endif
