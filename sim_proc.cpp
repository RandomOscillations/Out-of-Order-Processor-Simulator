#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include "instruction.h"
#include "sim_proc.h"

// Include all pipeline stage headers
#include "fetch.h"
#include "decode.h"
#include "rename.h"
#include "regread.h"
#include "dispatch.h"
#include "issue.h"
#include "execute.h"
#include "writeback.h"
#include "retire.h"
#include "rob.h"
#include "registers.h"

using namespace std;

std::ofstream output_file;

// Define global variables
vector<instruction_t> instructions;
int current_cycle = 0;
int seq_counter = 0;
int ROB_SIZE, IQ_SIZE, WIDTH;

// Pipeline registers
vector<instruction_t*> DE_bundle;
vector<instruction_t*> RN_bundle;
vector<instruction_t*> RR_bundle;
vector<instruction_t*> DI_bundle;
vector<instruction_t*> WB_bundle;

// Processor state
// int fetch_index;
// bool fetch_stall;

// ROB data structures
// vector<instruction_t*> ROB;
// int rob_head, rob_tail;

// Register file and renaming structures
// vector<int> ARF;
// vector<int> RAT;
// vector<bool> free_list;

int total_instructions = 0;
int simulation_cycles = 0;

// Function to read trace file
bool read_instruction(istream& file, instruction_t& instr) {
    if (file >> hex >> instr.pc >> dec >> instr.op_type >> instr.src1 >> instr.src2 >> instr.dst) {
        // Debug: Print what we're reading
        cout << "Read: PC=" << hex << instr.pc << dec 
             << " op=" << instr.op_type 
             << " src1=" << instr.src1 
             << " src2=" << instr.src2 
             << " dst=" << instr.dst << endl;
        
        instr.seq_num = seq_counter++;
        instr.src1_ready = (instr.src1 == -1);
        instr.src2_ready = (instr.src2 == -1);
        instr.completed = false;
        
        // Initialize timing fields
        instr.FE_cycle = instr.DE_cycle = instr.RN_cycle = instr.RR_cycle = -1;
        instr.DI_cycle = instr.IS_cycle = instr.EX_cycle = instr.WB_cycle = instr.RT_cycle = -1;
        instr.rob_index = instr.iq_index = -1;
        
        return true;
    }
    return false;
}


void init_processor() {
    // Initialize all processor components
    init_fetch();
    init_decode();
    init_rename();
    init_regread();
    init_dispatch();
    init_issue();
    init_execute();
    init_writeback();
    init_retire();
    init_rob();
    init_registers();
    
    // Initialize pipeline registers
    DE_bundle.clear();
    RN_bundle.clear();
    RR_bundle.clear();
    DI_bundle.clear();
    WB_bundle.clear();
    
    cout << "Processor initialization complete" << endl;
}

bool Advance_Cycle() {
    current_cycle++;
    
    // Continue simulation until all instructions are retired
    // or we hit a reasonable cycle limit
    if (total_retired >= (int)instructions.size()) {
        // cout << "All instructions retired!" << endl;
        return false;
    }
    
    // Safety limit to prevent infinite loops
    if (current_cycle > (int)instructions.size() * 10) {
        // cout << "Cycle limit reached!" << endl;
        return false;
    }
    
    return true;
}

int main(int argc, char* argv[]) {
    if (argc != 5) {
        cout << "Usage: ./sim <ROB_SIZE> <IQ_SIZE> <WIDTH> <trace_file>" << endl;
        return 1;
    }
    
    ROB_SIZE = atoi(argv[1]);
    IQ_SIZE = atoi(argv[2]); 
    WIDTH = atoi(argv[3]);
    string trace_file = argv[4];

    output_file.open("val1_test.txt");
    if (!output_file.is_open()) {
        cout << "Error: Cannot open output file val1_test.txt" << endl;
        return 1;
    }
    
    ifstream file(trace_file);
    if (!file.is_open()) {
        cout << "Error: Cannot open trace file " << trace_file << endl;
        return 1;
    }
    
    instruction_t instr;
    
    // Read all instructions from file
    while (read_instruction(file, instr)) {
        instructions.push_back(instr);
    }
    
    file.close();

    total_instructions = instructions.size();
    
    // cout << "Read " << instructions.size() << " instructions" << endl;
    // cout << "ROB_SIZE=" << ROB_SIZE << " IQ_SIZE=" << IQ_SIZE << " WIDTH=" << WIDTH << endl;
    
    // Initialize processor
    init_processor();
    
    // cout << "Starting simulation..." << endl;
    
    // Main simulation loop
    do {
        // cout << "=== Cycle " << current_cycle << " ===" << endl;
        
        // Call pipeline stages in reverse order (important!)
        Retire();
        Writeback(); 
        Execute();
        Issue();
        Dispatch();
        RegRead();
        Rename();
        Decode();
        Fetch();
        
    } while (Advance_Cycle());
    
    // cout << "Simulation completed after " << current_cycle << " cycles" << endl;
    // cout << "Total instructions retired: " << total_retired << endl;

    simulation_cycles = current_cycle;

    // Add summary statistics
    output_file << "# === Simulator Command =========" << endl;
    output_file << "# ./sim " << ROB_SIZE << " " << IQ_SIZE << " " << WIDTH << " " << trace_file << endl;
    output_file << "# === Processor Configuration ===" << endl;
    output_file << "# ROB_SIZE = " << ROB_SIZE << endl;
    output_file << "# IQ_SIZE  = " << IQ_SIZE << endl;
    output_file << "# WIDTH    = " << WIDTH << endl;
    output_file << "# === Simulation Results ========" << endl;
    output_file << "# Dynamic Instruction Count    = " << total_instructions << endl;
    output_file << "# Cycles                       = " << simulation_cycles << endl;
    output_file << "# Instructions Per Cycle (IPC) = " << fixed << setprecision(2) 
                << (double)total_instructions / simulation_cycles << endl;
    
    output_file.close();
    
    cout << "Simulation completed. Results written to val1_test.txt" << endl;
    
    return 0;
}
