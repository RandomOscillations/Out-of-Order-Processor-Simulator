#ifndef INSTRUCTION_H
#define INSTRUCTION_H

typedef struct instruction_t {
    unsigned long int pc;
    int op_type; 
    int src1, src2, dst;
    
    int FE_cycle, DE_cycle, RN_cycle, RR_cycle;
    int DI_cycle, IS_cycle, EX_cycle, WB_cycle, RT_cycle;
    
    int seq_num;  
    bool src1_ready, src2_ready;  
    bool completed;  
    
    // ROB and IQ indices
    int rob_index;
    int iq_index;
} instruction_t;

#endif
