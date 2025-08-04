#include "decode.h"
#include <iostream>

using namespace std;

void init_decode() {
    // cout << "Decode Stage" << endl;
}

bool is_decode_stalled() {
    // Rename full
    return (RN_bundle.size() >= WIDTH);
}

void Decode() {
    // cout << "  Decode stage: ";
    
    if (DE_bundle.empty()) {
        // cout << "(no instructions to decode)" << endl;
        return;
    }
    
    int decoded = 0;
    vector<instruction_t*> remaining_instructions;
    
    for (auto instr : DE_bundle) {
        if (RN_bundle.size() >= WIDTH) {
            remaining_instructions.push_back(instr);
            continue;
        }
        
        instr->DE_cycle = current_cycle;
        
        // cout << "PC=" << hex << instr->pc << dec;
        // cout << "(op=" << instr->op_type;
        
        // if (instr->src1 != -1) cout << ",src1=" << instr->src1;
        // if (instr->src2 != -1) cout << ",src2=" << instr->src2;
        // if (instr->dst != -1) cout << ",dst=" << instr->dst;
        // cout << ") ";
        
        RN_bundle.push_back(instr);
        decoded++;
    }
    
    DE_bundle = remaining_instructions;
    
    // cout << "(" << decoded << " decoded)" << endl;
    
    // // Debug: Show bundle sizes
    // cout << "    DE bundle size: " << DE_bundle.size() << endl;
    // cout << "    RN bundle size: " << RN_bundle.size() << endl;
}
