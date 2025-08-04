#include "retire.h"
#include "rob.h"
#include "registers.h"
#include <iostream>
#include <iomanip>
#include <fstream>

using namespace std;

extern std::ofstream output_file;

// Statistics
int total_retired = 0;
int total_cycles = 0;

void init_retire() {
    total_retired = 0;
    total_cycles = 0;
    // cout << "Retire stage initialized" << endl;
}

void print_instruction_timing(instruction_t* instr) {
    output_file << instr->seq_num << " ";
    
    // Print functional unit (simplified)
    output_file << "fu{";
    if (instr->op_type == 0) output_file << "0"; // ALU
    else if (instr->op_type == 1) output_file << "1"; // Branch  
    else output_file << "2"; // Load/Store
    output_file << "} ";
    
    // Print source and destination registers
    output_file << "src{";
    if (instr->src1 != -1) output_file << instr->src1;
    else output_file << "-1";
    output_file << ",";
    if (instr->src2 != -1) output_file << instr->src2;
    else output_file << "-1";
    output_file << "} ";
    
    output_file << "dst{";
    if (instr->dst != -1) output_file << instr->dst;
    else output_file << "-1";
    output_file << "} ";
    
    // Print pipeline timing
    output_file << "FE{" << instr->FE_cycle << ",1} ";
    output_file << "DE{" << instr->DE_cycle << ",1} ";
    output_file << "RN{" << instr->RN_cycle << ",1} ";
    output_file << "RR{" << instr->RR_cycle << ",1} ";
    output_file << "DI{" << instr->DI_cycle << ",1} ";
    output_file << "IS{" << instr->IS_cycle << ",1} ";
    
    // Calculate execution duration
    int exec_duration = 1;
    if (instr->op_type == 2) exec_duration = 5; // Load/Store
    output_file << "EX{" << instr->EX_cycle << "," << exec_duration << "} ";
    
    output_file << "WB{" << instr->WB_cycle << ",1} ";
    output_file << "RT{" << instr->RT_cycle << ",1}";
    
    output_file << endl;
}

void Retire() {
    // cout << "  Retire stage: ";
    
    if (rob_empty()) {
        // cout << "(ROB empty)" << endl;
        return;
    }
    
    int retired_this_cycle = 0;
    
    // Retire up to WIDTH instructions per cycle (in-order from ROB head)
    while (retired_this_cycle < WIDTH && can_retire_rob_head()) {
        instruction_t* instr = retire_rob_head();
        if (instr == nullptr) break;
        
        // Set retirement timing
        instr->RT_cycle = current_cycle;
        
        // Commit register mapping to architectural state
        if (instr->dst != -1) {
            int phys_reg = rename_register(instr->dst);
            commit_register_mapping(instr->dst, phys_reg);
        }
        
        // Print instruction timing (this is the final output format)
        print_instruction_timing(instr);
        
        // cout << "PC=" << hex << instr->pc << dec << " ";
        
        retired_this_cycle++;
        total_retired++;
    }
    
    // cout << "(" << retired_this_cycle << " retired)" << endl;
    // cout << "    Total retired: " << total_retired << endl;
}
