#ifndef DISPATCH_H
#define DISPATCH_H

#include "sim_proc.h"

void Dispatch();
void init_dispatch();
bool is_dispatch_stalled();
int count_iq_entries(); 

// Issue Queue
typedef struct iq_entry_t {
    instruction_t* instr;
    bool valid;
    bool src1_ready;
    bool src2_ready;
} iq_entry_t;

extern std::vector<iq_entry_t> IQ;
extern int iq_head, iq_tail;

#endif
