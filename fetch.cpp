#include "fetch.h"
#include <iostream>
#include <iomanip>

using namespace std;

int fetch_index = 0;
bool fetch_stall = false;

void init_fetch() {
    fetch_index = 0;
    fetch_stall = false;
    // cout << "Fetch stage initialized" << endl;
}

bool is_fetch_stalled() {
    return fetch_stall;
}

void Fetch() {
    fetch_stall = false;

    if (fetch_index < instructions.size() && DE_bundle.size() < WIDTH) {
        instruction_t* instr = &instructions[fetch_index];
        instr->FE_cycle = current_cycle;
        DE_bundle.push_back(instr);
        fetch_index++;

        cout << "Fetched instruction " << fetch_index-1 << " at cycle " << current_cycle << endl;
    }
    // cout << "  Fetch stage: ";
    
    // Checking if there are any instructions left to fetch
    if (fetch_index >= instructions.size()) {
        // cout << "(no more instructions)" << endl;
        return;
    }
    
    // Try to fetch up to WIDTH instructions
    int fetched = 0;
    
    for (int i = 0; i < WIDTH && fetch_index < instructions.size(); i++) {
        // Check if DE stage has space (stall condition)
        if (DE_bundle.size() >= WIDTH) {
            fetch_stall = true;
            // cout << "(stalled - DE full) ";
            break;
        }
        
        // Fetching the instruction
        instruction_t* instr = &instructions[fetch_index];
        
        instr->FE_cycle = current_cycle;
        
        // Add to DE bundle
        DE_bundle.push_back(instr);
        
        // cout << "PC=" << hex << instr->pc << dec << " ";
        fetched++;
        fetch_index++;
    }
    
    // cout << "(" << fetched << " fetched)" << endl;
    
}
