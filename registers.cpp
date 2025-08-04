#include "registers.h"
#include <iostream>

using namespace std;

// Register file state
vector<rat_entry_t> RAT;
vector<int> ARF;
vector<bool> free_list;
vector<bool> ready_table;
int free_list_head = NUM_ARCH_REGS;  // Start after architectural registers

void init_registers() {
    // Initialize RAT
    RAT.resize(NUM_ARCH_REGS);
    for (int i = 0; i < NUM_ARCH_REGS; i++) {
        RAT[i].phys_reg = i;  // Initially 1:1 mapping
        RAT[i].valid = true;
    }
    
    // Initialize ARF  
    ARF.resize(NUM_ARCH_REGS);
    for (int i = 0; i < NUM_ARCH_REGS; i++) {
        ARF[i] = i;  // Initial mapping
    }
    
    // Initialize free list
    free_list.resize(NUM_PHYS_REGS);
    for (int i = 0; i < NUM_ARCH_REGS; i++) {
        free_list[i] = false;  // Architectural registers are allocated
    }
    for (int i = NUM_ARCH_REGS; i < NUM_PHYS_REGS; i++) {
        free_list[i] = true;   // Extra physical registers are free
    }
    
    // Initialize ready table (all registers initially ready)
    ready_table.resize(NUM_PHYS_REGS);
    for (int i = 0; i < NUM_PHYS_REGS; i++) {
        ready_table[i] = true;
    }
    
    free_list_head = NUM_ARCH_REGS;
    // cout << "Register file initialized: " << NUM_ARCH_REGS << " arch regs, " 
    //      << NUM_PHYS_REGS << " phys regs" << endl;
}

int allocate_physical_register() {
    // Find next free physical register
    for (int i = free_list_head; i < NUM_PHYS_REGS; i++) {
        if (free_list[i]) {
            free_list[i] = false;
            ready_table[i] = false;  // New register not ready until written
            free_list_head = i + 1;
            return i;
        }
    }
    
    // Wrap around
    for (int i = NUM_ARCH_REGS; i < free_list_head; i++) {
        if (free_list[i]) {
            free_list[i] = false;
            ready_table[i] = false;
            free_list_head = i + 1;
            return i;
        }
    }
    
    return -1;  // No free registers
}

void free_physical_register(int phys_reg) {
    if (phys_reg >= NUM_ARCH_REGS && phys_reg < NUM_PHYS_REGS) {
        free_list[phys_reg] = true;
        if (phys_reg < free_list_head) {
            free_list_head = phys_reg;
        }
    }
}

int rename_register(int arch_reg) {
    if (arch_reg == -1) return -1;  // No register
    
    if (arch_reg >= 0 && arch_reg < NUM_ARCH_REGS) {
        return RAT[arch_reg].phys_reg;
    }
    
    return arch_reg;  // Return as-is if invalid
}

void update_rat(int arch_reg, int phys_reg) {
    if (arch_reg >= 0 && arch_reg < NUM_ARCH_REGS) {
        // Free old physical register if it's not an architectural register
        if (RAT[arch_reg].phys_reg >= NUM_ARCH_REGS) {
            free_physical_register(RAT[arch_reg].phys_reg);
        }
        
        RAT[arch_reg].phys_reg = phys_reg;
        RAT[arch_reg].valid = true;
    }
}

void commit_register_mapping(int arch_reg, int phys_reg) {
    if (arch_reg >= 0 && arch_reg < NUM_ARCH_REGS) {
        ARF[arch_reg] = phys_reg;
    }
}

bool is_register_ready(int arch_reg) {
    if (arch_reg == -1) return true;  // No register dependency
    
    int phys_reg = rename_register(arch_reg);
    if (phys_reg >= 0 && phys_reg < NUM_PHYS_REGS) {
        return ready_table[phys_reg];
    }
    
    return true;  // Assume ready if invalid
}

void mark_register_ready(int arch_reg) {
    if (arch_reg == -1) return;
    
    int phys_reg = rename_register(arch_reg);
    if (phys_reg >= 0 && phys_reg < NUM_PHYS_REGS) {
        ready_table[phys_reg] = true;
    }
}
