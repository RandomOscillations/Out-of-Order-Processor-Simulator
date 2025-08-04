#ifndef RETIRE_H
#define RETIRE_H

#include "sim_proc.h"

void Retire();
void init_retire();
void print_instruction_timing(instruction_t* instr);

extern int total_retired;
extern int total_cycles;

#endif
