#ifndef ROB_H
#define ROB_H

#include "sim_proc.h"

// ROB entry structure
typedef struct rob_entry_t {
    instruction_t* instr;
    bool valid;
    bool ready; 
    bool exception; 
    int dest_reg;
} rob_entry_t;

void init_rob();
bool rob_full();
bool rob_empty();
int allocate_rob_entry(instruction_t* instr);
void mark_rob_ready(int rob_index);
bool can_retire_rob_head();
instruction_t* retire_rob_head();
int count_rob_entries();

extern std::vector<rob_entry_t> ROB;
extern int rob_head, rob_tail;
extern int rob_count;

#endif
