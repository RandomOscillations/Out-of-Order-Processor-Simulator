#include "issue.h"
#include "dispatch.h"
#include <iostream>
#include <algorithm>

using namespace std;

vector<instruction_t*> execute_list;

void init_issue() {
    execute_list.clear();
    // cout << "Issue stage initialized" << endl;
}

void Issue() {
    // cout << "  Issue stage: ";
    
    int issued = 0;
    vector<int> issued_indices;
    
    // Find ready instructions in IQ
    for (int i = 0; i < IQ_SIZE && issued < WIDTH; i++) {
        int idx = (iq_head + i) % IQ_SIZE;
        
        if (!IQ[idx].valid) continue;
        
        instruction_t* instr = IQ[idx].instr;
        
        // Check if instructions are ready 
        if (IQ[idx].src1_ready && IQ[idx].src2_ready) {
            instr->IS_cycle = current_cycle;
            
            execute_list.push_back(instr);
            
            // cout << "PC=" << hex << instr->pc << dec << " ";
            issued++;
            issued_indices.push_back(idx);
        }
    }
    
    // Removing issued instructions from IQ
    for (int idx : issued_indices) {
        IQ[idx].valid = false;
        IQ[idx].instr = nullptr;
        
        while (!IQ[iq_head].valid && iq_head != iq_tail) {
            iq_head = (iq_head + 1) % IQ_SIZE;
        }
    }
    
    // cout << "(" << issued << " issued)" << endl;
    // cout << "    Execute list size: " << execute_list.size() << endl;
}

void wakeup_dependents(int dst_reg) {
    for (int i = 0; i < IQ_SIZE; i++) {
        if (!IQ[i].valid) continue;
        
        instruction_t* instr = IQ[i].instr;
        
        if (instr->src1 == dst_reg) {
            IQ[i].src1_ready = true;
        }
        if (instr->src2 == dst_reg) {
            IQ[i].src2_ready = true;
        }
    }
}
