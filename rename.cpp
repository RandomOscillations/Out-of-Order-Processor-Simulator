#include "rename.h"
#include "registers.h"
#include "rob.h"
#include <iostream>

using namespace std;

void init_rename() {
    // cout << "Rename stage initialized" << endl;
}

bool is_rename_stalled() {
    return (RR_bundle.size() >= WIDTH) || rob_full();
}

void Rename() {
    // cout << "  Rename stage: ";
    
    if (RN_bundle.empty()) {
        // cout << "(no instructions to rename)" << endl;
        return;
    }
    
    int renamed = 0;
    vector<instruction_t*> remaining_instructions;
    
    for (auto instr : RN_bundle) {
        // Check if RegRead and ROB have space
        if (is_rename_stalled()) {
            remaining_instructions.push_back(instr);
            continue;
        }
        
        // Allocate ROB entry
        int rob_index = allocate_rob_entry(instr);
        if (rob_index == -1) {
            remaining_instructions.push_back(instr);
            continue;
        }
        
        instr->RN_cycle = current_cycle;
        
        // Renaming source registers
        if (instr->src1 != -1) {
            int phys_src1 = rename_register(instr->src1);
            instr->src1_ready = is_register_ready(instr->src1);
        } else {
            instr->src1_ready = true;
        }
        
        if (instr->src2 != -1) {
            int phys_src2 = rename_register(instr->src2);
            instr->src2_ready = is_register_ready(instr->src2);
        } else {
            instr->src2_ready = true;
        }
        
        // Allocate new physical register for destination
        if (instr->dst != -1) {
            int new_phys_reg = allocate_physical_register();
            if (new_phys_reg != -1) {
                update_rat(instr->dst, new_phys_reg);
            }
        }
        
        // Move to RegRead bundle
        RR_bundle.push_back(instr);
        
        // cout << "PC=" << hex << instr->pc << dec;
        // cout << "(ROB=" << rob_index;
        // cout << ",src1_rdy=" << instr->src1_ready;
        // cout << ",src2_rdy=" << instr->src2_ready << ") ";
        
        renamed++;
    }
    
    RN_bundle = remaining_instructions;
    
    // cout << "(" << renamed << " renamed)" << endl;
    // cout << "    ROB entries: " << count_rob_entries() << "/" << ROB_SIZE << endl;
}
