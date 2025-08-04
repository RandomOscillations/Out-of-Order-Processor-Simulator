#ifndef SIM_PROC_H
#define SIM_PROC_H

#include <vector>
#include <iostream>
#include "instruction.h"

typedef struct proc_params{
    unsigned long int rob_size;
    unsigned long int iq_size;
    unsigned long int width;
} proc_params;

// Global processor parameters
extern int ROB_SIZE, IQ_SIZE, WIDTH;

// Global simulation state
extern std::vector<instruction_t> instructions;
extern int current_cycle;
extern int seq_counter;

// Pipeline registers (bundles of instructions)
extern std::vector<instruction_t*> DE_bundle;  // Decode bundle
extern std::vector<instruction_t*> RN_bundle;  // Rename bundle  
extern std::vector<instruction_t*> RR_bundle;  // RegRead bundle
extern std::vector<instruction_t*> DI_bundle;  // Dispatch bundle
extern std::vector<instruction_t*> WB_bundle;  // Writeback bundle

extern std::ofstream output_file;

// Processor state
extern int fetch_index;
extern bool fetch_stall;

// ROB data structures
// extern std::vector<instruction_t*> ROB;
// extern int rob_head, rob_tail;

// // Register file and renaming structures
// extern std::vector<int> ARF;        // Architectural Register File
// extern std::vector<int> RAT;        // Register Alias Table
// extern std::vector<bool> free_list; // Free list for physical registers

// Pipeline stage function declarations
void Retire();
void Writeback();
void Execute();
void Issue();
void Dispatch();
void RegRead();
void Rename();
void Decode();
void Fetch();
bool Advance_Cycle();

// Utility functions
bool read_instruction(std::istream& file, instruction_t& instr);

// Initialization functions
void init_processor();

#endif
