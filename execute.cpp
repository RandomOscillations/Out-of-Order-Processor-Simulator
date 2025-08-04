#include "execute.h"
#include "issue.h"
#include <iostream>
#include <algorithm>

using namespace std;

void init_execute() {
    // cout << "Execute stage initialized" << endl;
}

int get_execution_latency(int op_type) {
    switch (op_type) {
        case 0: return 1;  
        case 1: return 1;   
        case 2: return 5;  
        default: return 1;
    }
}

void Execute() {
    // cout << "  Execute stage: ";
    
    if (execute_list.empty()) {
        // cout << "(no instructions executing)" << endl;
        return;
    }
    
    int completed = 0;
    vector<instruction_t*> still_executing;
    
    for (auto instr : execute_list) {
        // Check if instruction just started executing
        if (instr->EX_cycle == -1) {
            instr->EX_cycle = current_cycle;
        }
        
        // Calculate how long it's been executing
        int exec_cycles = current_cycle - instr->EX_cycle + 1;
        int required_cycles = get_execution_latency(instr->op_type);
        
        if (exec_cycles >= required_cycles) {
            instr->completed = true;
            
            WB_bundle.push_back(instr);
            
            // cout << "PC=" << hex << instr->pc << dec;
            // cout << "(lat=" << required_cycles << ") ";
            completed++;
        } else {
            still_executing.push_back(instr);
        }
    }
    
    // Updating Execute list
    execute_list = still_executing;
    
    // cout << "(" << completed << " completed)" << endl;
    // cout << "    Still executing: " << execute_list.size() << endl;
    // cout << "    WB bundle size: " << WB_bundle.size() << endl;
}
