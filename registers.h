#ifndef REGISTERS_H
#define REGISTERS_H

#include "sim_proc.h"

#define NUM_ARCH_REGS 67  // R0-R66
#define NUM_PHYS_REGS 128 // Physical registers (more than architectural)

// Register renaming structures
typedef struct rat_entry_t {
    int phys_reg;     // Physical register mapping
    bool valid;       // Is mapping valid
} rat_entry_t;

// Register renaming functions
void init_registers();
int allocate_physical_register();
void free_physical_register(int phys_reg);
int rename_register(int arch_reg);
void update_rat(int arch_reg, int phys_reg);
void commit_register_mapping(int arch_reg, int phys_reg);
bool is_register_ready(int arch_reg);
void mark_register_ready(int arch_reg);

// Register file state
extern std::vector<rat_entry_t> RAT;        // Register Alias Table
extern std::vector<int> ARF;                // Architectural Register File
extern std::vector<bool> free_list;         // Free list for physical registers
extern std::vector<bool> ready_table;       // Ready bits for physical registers
extern int free_list_head;

#endif
