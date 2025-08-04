#include "regread.h"
#include "registers.h"
#include <iostream>

using namespace std;

void init_regread() {
    // cout << "RegRead stage initialized" << endl;
}

bool is_regread_stalled() {
    return (DI_bundle.size() >= WIDTH);
}

void RegRead() {
    // cout << "  RegRead stage: ";
    
    if (RR_bundle.empty()) {
        // cout << "(no instructions to read)" << endl;
        return;
    }
    
    int processed = 0;
    vector<instruction_t*> remaining_instructions;
    
    for (auto instr : RR_bundle) {
        if (is_regread_stalled()) {
            remaining_instructions.push_back(instr);
            continue;
        }
        
        instr->RR_cycle = current_cycle;
        
        // Checking source register
        instr->src1_ready = is_register_ready(instr->src1);
        instr->src2_ready = is_register_ready(instr->src2);
        
        // Move to DI
        DI_bundle.push_back(instr);
        
        // cout << "PC=" << hex << instr->pc << dec << " ";
        processed++;
    }
    
    RR_bundle = remaining_instructions;
    
    // cout << "(" << processed << " processed)" << endl;
}
