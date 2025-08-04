#include "writeback.h"
#include "registers.h"
#include "rob.h"
#include "issue.h"
#include <iostream>

using namespace std;

void init_writeback() {
    // cout << "Writeback stage initialized" << endl;
}

void Writeback() {
    // cout << "  Writeback stage: ";
    
    if (WB_bundle.empty()) {
        // cout << "(no instructions to writeback)" << endl;
        return;
    }
    
    int written_back = 0;
    
    // Process all instructions in WB
    for (auto instr : WB_bundle) {
        instr->WB_cycle = current_cycle;
        
        if (instr->dst != -1) {
            mark_register_ready(instr->dst);
            
            // Wakeup insrruction in Issue Queue
            wakeup_dependents(instr->dst);
        }
        
        // Mark ROB entry as ready for retirement
        if (instr->rob_index != -1) {
            mark_rob_ready(instr->rob_index);
        }
        
        // cout << "PC=" << hex << instr->pc << dec;
        if (instr->dst != -1) {
            // cout << "(dst=" << instr->dst << ")";
        }
        cout << " ";
        
        written_back++;
    }
    
    // Writeback after processing
    WB_bundle.clear();
    
    // cout << "(" << written_back << " written back)" << endl;
}
