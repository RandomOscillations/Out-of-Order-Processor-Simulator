#include "rob.h"
#include <iostream>

using namespace std;

vector<rob_entry_t> ROB;
int rob_head = 0;
int rob_tail = 0;
int rob_count = 0;

void init_rob() {
    ROB.resize(ROB_SIZE);
    for (int i = 0; i < ROB_SIZE; i++) {
        ROB[i].valid = false;
        ROB[i].ready = false;
        ROB[i].exception = false;
        ROB[i].instr = nullptr;
        ROB[i].dest_reg = -1;
    }
    rob_head = rob_tail = rob_count = 0;
    // cout << "ROB initialized with size=" << ROB_SIZE << endl;
}

bool rob_full() {
    return rob_count >= ROB_SIZE;
}

bool rob_empty() {
    return rob_count == 0;
}

int allocate_rob_entry(instruction_t* instr) {
    if (rob_full()) {
        return -1; 
    }
    
    int index = rob_tail;
    ROB[index].instr = instr;
    ROB[index].valid = true;
    ROB[index].ready = false;
    ROB[index].exception = false;
    ROB[index].dest_reg = instr->dst;
    
    instr->rob_index = index;
    rob_tail = (rob_tail + 1) % ROB_SIZE;
    rob_count++;
    
    return index;
}

void mark_rob_ready(int rob_index) {
    if (rob_index >= 0 && rob_index < ROB_SIZE && ROB[rob_index].valid) {
        ROB[rob_index].ready = true;
    }
}

bool can_retire_rob_head() {
    return !rob_empty() && ROB[rob_head].valid && ROB[rob_head].ready;
}

instruction_t* retire_rob_head() {
    if (!can_retire_rob_head()) {
        return nullptr;
    }
    
    instruction_t* instr = ROB[rob_head].instr;
    
    // Clearing ROB entry
    ROB[rob_head].valid = false;
    ROB[rob_head].ready = false;
    ROB[rob_head].instr = nullptr;
    
    rob_head = (rob_head + 1) % ROB_SIZE;
    rob_count--;
    
    return instr;
}

int count_rob_entries() {
    return rob_count;
}
