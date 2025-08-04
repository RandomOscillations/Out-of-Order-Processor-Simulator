#include "dispatch.h"
#include <iostream>

using namespace std;

vector<iq_entry_t> IQ;
int iq_head = 0;
int iq_tail = 0;

void init_dispatch() {
    IQ.resize(IQ_SIZE);
    for (int i = 0; i < IQ_SIZE; i++) {
        IQ[i].valid = false;
        IQ[i].instr = nullptr;
    }
    iq_head = iq_tail = 0;
    // cout << "Dispatch stage initialized with IQ_SIZE=" << IQ_SIZE << endl;
}

bool is_dispatch_stalled() {
    // Checking if Issue Queue is full
    int next_tail = (iq_tail + 1) % IQ_SIZE;
    return (next_tail == iq_head && IQ[iq_head].valid);
}

void Dispatch() {
    // cout << "  Dispatch stage: ";
    
    if (DI_bundle.empty()) {
        // cout << "(no instructions to dispatch)" << endl;
        return;
    }
    
    int dispatched = 0;
    vector<instruction_t*> remaining_instructions;
    
    // Process instructions from DI bundle
    for (auto instr : DI_bundle) {
        // Check if IQ has space
        if (is_dispatch_stalled()) {
            remaining_instructions.push_back(instr);
            continue;
        }
        
        // Dispatch to Issue Queue
        instr->DI_cycle = current_cycle;
        
        IQ[iq_tail].instr = instr;
        IQ[iq_tail].valid = true;
        IQ[iq_tail].src1_ready = instr->src1_ready;
        IQ[iq_tail].src2_ready = instr->src2_ready;
        
        instr->iq_index = iq_tail;
        iq_tail = (iq_tail + 1) % IQ_SIZE;
        
        // cout << "PC=" << hex << instr->pc << dec << " ";
        dispatched++;
    }
    
    // Updating DI with remaining instructions
    DI_bundle = remaining_instructions;
    
    // cout << "(" << dispatched << " dispatched)" << endl;
    // cout << "    IQ entries: " << count_iq_entries() << "/" << IQ_SIZE << endl;
}

int count_iq_entries() {
    int count = 0;
    for (int i = 0; i < IQ_SIZE; i++) {
        if (IQ[i].valid) count++;
    }
    return count;
}
