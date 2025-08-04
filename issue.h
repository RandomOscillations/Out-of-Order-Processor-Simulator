#ifndef ISSUE_H
#define ISSUE_H

#include "sim_proc.h"

void Issue();
void init_issue();
void wakeup_dependents(int dst_reg);

extern std::vector<instruction_t*> execute_list;

#endif
