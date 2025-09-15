/*
    Name 1: Neev Mehra
    Name 2: Rubayat Areen
    UTEID 1: nm34484
    UTEID 2: rfa482
*/

/***************************************************************/
/*                                                             */
/*   LC-3b Instruction Level Simulator                         */
/*                                                             */
/*   EE 460N                                                   */
/*   The University of Texas at Austin                         */
/*                                                             */
/***************************************************************/

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/***************************************************************/
/*                                                             */
/* Files: isaprogram   LC-3b machine language program file     */
/*                                                             */
/***************************************************************/

/***************************************************************/
/* These are the functions you'll have to write.               */
/***************************************************************/

void process_instruction();

/***************************************************************/
/* A couple of useful definitions.                             */
/***************************************************************/
#define FALSE 0
#define TRUE  1

/***************************************************************/
/* Use this to avoid overflowing 16 bits on the bus.           */
/***************************************************************/
#define Low16bits(x) ((x) & 0xFFFF)

/***************************************************************/
/* Main memory.                                                */
/***************************************************************/
/* MEMORY[A][0] stores the least significant byte of word at word address A
   MEMORY[A][1] stores the most significant byte of word at word address A 
*/

#define WORDS_IN_MEM    0x08000 
int MEMORY[WORDS_IN_MEM][2];

/***************************************************************/

/***************************************************************/

/***************************************************************/
/* LC-3b State info.                                           */
/***************************************************************/
#define LC_3b_REGS 8

int RUN_BIT;	/* run bit */


typedef struct System_Latches_Struct{

  int PC,		/* program counter */
    N,		/* n condition bit */
    Z,		/* z condition bit */
    P;		/* p condition bit */
  int REGS[LC_3b_REGS]; /* register file. */
} System_Latches;

/* Data Structure for Latch */

System_Latches CURRENT_LATCHES, NEXT_LATCHES;

/***************************************************************/
/* A cycle counter.                                            */
/***************************************************************/
int INSTRUCTION_COUNT;

/***************************************************************/
/*                                                             */
/* Procedure : help                                            */
/*                                                             */
/* Purpose   : Print out a list of commands                    */
/*                                                             */
/***************************************************************/
void help() {                                                    
  printf("----------------LC-3b ISIM Help-----------------------\n");
  printf("go               -  run program to completion         \n");
  printf("run n            -  execute program for n instructions\n");
  printf("mdump low high   -  dump memory from low to high      \n");
  printf("rdump            -  dump the register & bus values    \n");
  printf("?                -  display this help menu            \n");
  printf("quit             -  exit the program                  \n\n");
}

/***************************************************************/
/*                                                             */
/* Procedure : cycle                                           */
/*                                                             */
/* Purpose   : Execute a cycle                                 */
/*                                                             */
/***************************************************************/
void cycle() {                                                

  process_instruction();
  CURRENT_LATCHES = NEXT_LATCHES;
  INSTRUCTION_COUNT++;
}

/***************************************************************/
/*                                                             */
/* Procedure : run n                                           */
/*                                                             */
/* Purpose   : Simulate the LC-3b for n cycles                 */
/*                                                             */
/***************************************************************/
void run(int num_cycles) {                                      
  int i;

  if (RUN_BIT == FALSE) {
    printf("Can't simulate, Simulator is halted\n\n");
    return;
  }

  printf("Simulating for %d cycles...\n\n", num_cycles);
  for (i = 0; i < num_cycles; i++) {
    if (CURRENT_LATCHES.PC == 0x0000) {
	    RUN_BIT = FALSE;
	    printf("Simulator halted\n\n");
	    break;
    }
    cycle();
  }
}

/***************************************************************/
/*                                                             */
/* Procedure : go                                              */
/*                                                             */
/* Purpose   : Simulate the LC-3b until HALTed                 */
/*                                                             */
/***************************************************************/
void go() {                                                     
  if (RUN_BIT == FALSE) {
    printf("Can't simulate, Simulator is halted\n\n");
    return;
  }

  printf("Simulating...\n\n");
  while (CURRENT_LATCHES.PC != 0x0000)
    cycle();
  RUN_BIT = FALSE;
  printf("Simulator halted\n\n");
}

/***************************************************************/ 
/*                                                             */
/* Procedure : mdump                                           */
/*                                                             */
/* Purpose   : Dump a word-aligned region of memory to the     */
/*             output file.                                    */
/*                                                             */
/***************************************************************/
void mdump(FILE * dumpsim_file, int start, int stop) {          
  int address; /* this is a byte address */

  printf("\nMemory content [0x%.4x..0x%.4x] :\n", start, stop);
  printf("-------------------------------------\n");
  for (address = (start >> 1); address <= (stop >> 1); address++)
    printf("  0x%.4x (%d) : 0x%.2x%.2x\n", address << 1, address << 1, MEMORY[address][1], MEMORY[address][0]);
  printf("\n");

  /* dump the memory contents into the dumpsim file */
  fprintf(dumpsim_file, "\nMemory content [0x%.4x..0x%.4x] :\n", start, stop);
  fprintf(dumpsim_file, "-------------------------------------\n");
  for (address = (start >> 1); address <= (stop >> 1); address++)
    fprintf(dumpsim_file, " 0x%.4x (%d) : 0x%.2x%.2x\n", address << 1, address << 1, MEMORY[address][1], MEMORY[address][0]);
  fprintf(dumpsim_file, "\n");
  fflush(dumpsim_file);
}

/***************************************************************/
/*                                                             */
/* Procedure : rdump                                           */
/*                                                             */
/* Purpose   : Dump current register and bus values to the     */   
/*             output file.                                    */
/*                                                             */
/***************************************************************/
void rdump(FILE * dumpsim_file) {                               
  int k; 

  printf("\nCurrent register/bus values :\n");
  printf("-------------------------------------\n");
  printf("Instruction Count : %d\n", INSTRUCTION_COUNT);
  printf("PC                : 0x%.4x\n", CURRENT_LATCHES.PC);
  printf("CCs: N = %d  Z = %d  P = %d\n", CURRENT_LATCHES.N, CURRENT_LATCHES.Z, CURRENT_LATCHES.P);
  printf("Registers:\n");
  for (k = 0; k < LC_3b_REGS; k++)
    printf("%d: 0x%.4x\n", k, CURRENT_LATCHES.REGS[k]);
  printf("\n");

  /* dump the state information into the dumpsim file */
  fprintf(dumpsim_file, "\nCurrent register/bus values :\n");
  fprintf(dumpsim_file, "-------------------------------------\n");
  fprintf(dumpsim_file, "Instruction Count : %d\n", INSTRUCTION_COUNT);
  fprintf(dumpsim_file, "PC                : 0x%.4x\n", CURRENT_LATCHES.PC);
  fprintf(dumpsim_file, "CCs: N = %d  Z = %d  P = %d\n", CURRENT_LATCHES.N, CURRENT_LATCHES.Z, CURRENT_LATCHES.P);
  fprintf(dumpsim_file, "Registers:\n");
  for (k = 0; k < LC_3b_REGS; k++)
    fprintf(dumpsim_file, "%d: 0x%.4x\n", k, CURRENT_LATCHES.REGS[k]);
  fprintf(dumpsim_file, "\n");
  fflush(dumpsim_file);
}

/***************************************************************/
/*                                                             */
/* Procedure : get_command                                     */
/*                                                             */
/* Purpose   : Read a command from standard input.             */  
/*                                                             */
/***************************************************************/
void get_command(FILE * dumpsim_file) {                         
  char buffer[20];
  int start, stop, cycles;

  printf("LC-3b-SIM> ");

  scanf("%s", buffer);
  printf("\n");

  switch(buffer[0]) {
  case 'G':
  case 'g':
    go();
    break;

  case 'M':
  case 'm':
    scanf("%i %i", &start, &stop);
    mdump(dumpsim_file, start, stop);
    break;

  case '?':
    help();
    break;
  case 'Q':
  case 'q':
    printf("Bye.\n");
    exit(0);

  case 'R':
  case 'r':
    if (buffer[1] == 'd' || buffer[1] == 'D')
	    rdump(dumpsim_file);
    else {
	    scanf("%d", &cycles);
	    run(cycles);
    }
    break;

  default:
    printf("Invalid Command\n");
    break;
  }
}

/***************************************************************/
/*                                                             */
/* Procedure : init_memory                                     */
/*                                                             */
/* Purpose   : Zero out the memory array                       */
/*                                                             */
/***************************************************************/
void init_memory() {                                           
  int i;

  for (i=0; i < WORDS_IN_MEM; i++) {
    MEMORY[i][0] = 0;
    MEMORY[i][1] = 0;
  }
}

/**************************************************************/
/*                                                            */
/* Procedure : load_program                                   */
/*                                                            */
/* Purpose   : Load program and service routines into mem.    */
/*                                                            */
/**************************************************************/
void load_program(char *program_filename) {                   
  FILE * prog;
  int ii, word, program_base;

  /* Open program file. */
  prog = fopen(program_filename, "r");
  if (prog == NULL) {
    printf("Error: Can't open program file %s\n", program_filename);
    exit(-1);
  }

  /* Read in the program. */
  if (fscanf(prog, "%x\n", &word) != EOF)
    program_base = word >> 1;
  else {
    printf("Error: Program file is empty\n");
    exit(-1);
  }

  ii = 0;
  while (fscanf(prog, "%x\n", &word) != EOF) {
    /* Make sure it fits. */
    if (program_base + ii >= WORDS_IN_MEM) {
	    printf("Error: Program file %s is too long to fit in memory. %x\n",
             program_filename, ii);
	    exit(-1);
    }

    /* Write the word to memory array. */
    MEMORY[program_base + ii][0] = word & 0x00FF;
    MEMORY[program_base + ii][1] = (word >> 8) & 0x00FF;
    ii++;
  }

  if (CURRENT_LATCHES.PC == 0) CURRENT_LATCHES.PC = (program_base << 1);

  printf("Read %d words from program into memory.\n\n", ii);
}

/************************************************************/
/*                                                          */
/* Procedure : initialize                                   */
/*                                                          */
/* Purpose   : Load machine language program                */ 
/*             and set up initial state of the machine.     */
/*                                                          */
/************************************************************/
void initialize(char *program_filename, int num_prog_files) { 
  int i;

  init_memory();
  for ( i = 0; i < num_prog_files; i++ ) {
    load_program(program_filename);
    while(*program_filename++ != '\0');
  }
  CURRENT_LATCHES.Z = 1;  
  NEXT_LATCHES = CURRENT_LATCHES;
    
  RUN_BIT = TRUE;
}

/***************************************************************/
/*                                                             */
/* Procedure : main                                            */
/*                                                             */
/***************************************************************/
int main(int argc, char *argv[]) {                              
  FILE * dumpsim_file;

  /* Error Checking */
  if (argc < 2) {
    printf("Error: usage: %s <program_file_1> <program_file_2> ...\n",
           argv[0]);
    exit(1);
  }

  printf("LC-3b Simulator\n\n");

  initialize(argv[1], argc - 1);

  if ( (dumpsim_file = fopen( "dumpsim", "w" )) == NULL ) {
    printf("Error: Can't open dumpsim file\n");
    exit(-1);
  }

  while (1)
    get_command(dumpsim_file);
    
}

/***************************************************************/
/* Do not modify the above code.
   You are allowed to use the following global variables in your
   code. These are defined above.

   MEMORY

   CURRENT_LATCHES
   NEXT_LATCHES

   You may define your own local/global variables and functions.
   You may use the functions to get at the control bits defined
   above.

   Begin your code here 	  			       */

/***************************************************************/

#define LowByte(x)  ((x) & 0xFF)
#define HighByte(x) (((x) >> 8) & 0xFF)

typedef enum {
  OP_BR = 0x0,
  OP_ADD = 0x1,
  OP_LDB = 0x2,
  OP_STB = 0x3,
  OP_JSR = 0x4,
  OP_AND = 0x5,
  OP_LDW = 0x6,
  OP_STW = 0x7,
  OP_XOR = 0x9, 
  OP_JMP = 0xC,  
  OP_SHF = 0xD,  
  OP_LEA = 0xE,
  OP_TRAP = 0xF
} opcodes;

int signextend(int value, int bits){

    assert(bits >= 1 && bits <= 16);
    int mask = (1 << bits) - 1; // Creates a mask of MSB
    value = value & mask;

    int signbit = 1 << (bits - 1);

    // if sign bit is set, that means its negative
    if(value & signbit){
        value = value - (1 << bits); // set value to negative
    }
    return value;
}

void setCC(int result){

    result = Low16bits(result);

    if (result == 0) {
        NEXT_LATCHES.N = 0;
        NEXT_LATCHES.Z = 1;
        NEXT_LATCHES.P = 0;

    } else if (result & 0x8000) { // negative
        NEXT_LATCHES.N = 1;
        NEXT_LATCHES.Z = 0;
        NEXT_LATCHES.P = 0;

    } else { // positive
        NEXT_LATCHES.N = 0;
        NEXT_LATCHES.Z = 0;
        NEXT_LATCHES.P = 1;
    }
}

int readword(int address){
    int index = address >> 1;
    int high = MEMORY[index][1] & 0xFF;
    int low = MEMORY[index][0] & 0xFF;
    return (high << 8 | low);
}

void writeword(int address, int word){
    word = Low16bits(word);
    int lowhalf = word & 0x00FF;
    int highhalf = (word >> 8) & 0xFF;
    int index = address >> 1;
    MEMORY[index][0] = lowhalf; 
    MEMORY[index][1] = highhalf;
    return;
}

int readbyte(int address){
    int index = address >> 1;
    if(address & 1){
        // store in higher byte
        return MEMORY[index][1] & 0xFF;
    
    }
    // store in lower byte
    else{
        return MEMORY[index][0] & 0xFF;
    }
}

void writebyte(int address, int byte){

    int index = address >> 1;
    byte &= 0xFF;
    if(address & 1){
        // store in higher byte
        MEMORY[index][1] = byte;
    }
    // store in lower byte
    else{
        MEMORY[index][0] = byte;
    }
    return;
}
    

void process_instruction(){
  /*  function: process_instruction
   *  
   *    Process one instruction at a time  
   *       -Fetch one instruction
   *       -Decode 
   *       -Execute
   *       -Update NEXT_LATCHES
   */

  int pc = CURRENT_LATCHES.PC;
  int ir = readword(pc);
  int nextPC = Low16bits(pc + 2);

  NEXT_LATCHES.PC = nextPC;

  int OPCODE = (ir >> 12) & 0xF;
  int DR = (ir >> 9) & 0x7;
  int SR1 = (ir >> 6) & 0x7;
  int SR2 = ir & 0x7;
  int BaseR = SR1;
  int SR = SR1;
  int SR_store = (ir >> 9) & 0x7;

  int immflag = (ir >> 5) & 1;
  int shiftmode = (ir >> 4) & 0x3;
  int imm5 = signextend(ir & 0x1F, 5);
  int amt4 = ir & 0xF;

  int off9 = signextend(ir & 0x1FF, 9);
  int off11 = signextend(ir & 0x7FF, 11);
  int boff6 = signextend(ir & 0x3F, 6);
  int woff6 = signextend(ir & 0x3F, 6);
  int trpv8 = ir & 0xFF;
  
  switch (OPCODE){
    case OP_BR: {
        int n = (ir >> 11) & 1;
        int z = (ir >> 10) & 1;
        int p = (ir >> 9) & 1;

        int cc = (CURRENT_LATCHES.N && n) || (z && CURRENT_LATCHES.Z) || (CURRENT_LATCHES.P && p);
        if(cc != 0){
            NEXT_LATCHES.PC = Low16bits(nextPC + (off9 << 1));
        }
        break;
    }
    case OP_ADD:{
        int result = 0;
        if(immflag){
            result = CURRENT_LATCHES.REGS[SR1] + imm5;
        }
        else{
            result = CURRENT_LATCHES.REGS[SR1] + CURRENT_LATCHES.REGS[SR2];
        }
        NEXT_LATCHES.REGS[DR] = Low16bits(result);
        setCC(result);
    }
    break;

    case OP_LDB:{
        int val1 = Low16bits(CURRENT_LATCHES.REGS[BaseR] + boff6);
        int val2 = readbyte(val1);
        int val3 = signextend(val2, 8);
        NEXT_LATCHES.REGS[DR] = Low16bits(val3);
        setCC(NEXT_LATCHES.REGS[DR]);
    }
    break; 

    case OP_STB:{
        int val1 = Low16bits(CURRENT_LATCHES.REGS[BaseR] + boff6);
        int val2 = CURRENT_LATCHES.REGS[SR_store] & 0xFF;
        writebyte(val1, val2);
    }
    break; 

    case OP_JSR:{
        int bit11 = ((ir >> 11) & 1);
        int r7 = nextPC;

        if(bit11){
            int val1 = Low16bits(nextPC + (off11 << 1));
            NEXT_LATCHES.PC = val1;
        }
        else{
            NEXT_LATCHES.PC = Low16bits(CURRENT_LATCHES.REGS[BaseR]);
        }

        NEXT_LATCHES.REGS[7] = r7;
    }
    break;

    case OP_AND:{

        int result = 0;
        if(immflag){
            result = CURRENT_LATCHES.REGS[SR1] & imm5;
        }
        else{
            result = CURRENT_LATCHES.REGS[SR1] & CURRENT_LATCHES.REGS[SR2];
        }
        NEXT_LATCHES.REGS[DR] = Low16bits(result);
        setCC(result);

    }
    break;

    case OP_LDW:{
        int val1 = Low16bits(CURRENT_LATCHES.REGS[BaseR] + (woff6 << 1));
        int val2 = readword(val1);
        NEXT_LATCHES.REGS[DR] = Low16bits(val2);
        setCC(NEXT_LATCHES.REGS[DR]);
    }
    break;

    case OP_STW:{
        int val1 = Low16bits(CURRENT_LATCHES.REGS[BaseR] + (woff6 << 1));
        int val2 = CURRENT_LATCHES.REGS[SR_store];
        writeword(val1, val2);
    }
    break;

    case OP_XOR:{
        int result = 0;
        if(immflag){
            result = CURRENT_LATCHES.REGS[SR1] ^ imm5;
        }
        else{
            result = CURRENT_LATCHES.REGS[SR1] ^ CURRENT_LATCHES.REGS[SR2];
        }
        NEXT_LATCHES.REGS[DR] = Low16bits(result);
        setCC(result);
    }
    break;


    case OP_JMP:{

        NEXT_LATCHES.PC = Low16bits(CURRENT_LATCHES.REGS[BaseR]);
    }
    break;

    case OP_SHF:{

        // use shiftmode
        int val1 = CURRENT_LATCHES.REGS[SR] & 0xFFFF;
        if (shiftmode == 0x0){
            int result = ((unsigned)val1) << amt4;
            NEXT_LATCHES.REGS[DR] = Low16bits(result);
        }
        else if (shiftmode == 0x1){
            int result = ((unsigned) val1) >> amt4;
            NEXT_LATCHES.REGS[DR] = Low16bits(result);
        }
        else if (shiftmode == 0x3){
            int sign = val1 & 0x8000;
            int result = (val1 >> amt4);
            if (sign && amt4){
                int fill = (0xFFFF << (16 - amt4)) & 0xFFFF;
                result |= fill;
            }
            NEXT_LATCHES.REGS[DR] = Low16bits(result);
        }
        else{
            NEXT_LATCHES.REGS[DR] = val1;
        }
        setCC(NEXT_LATCHES.REGS[DR]);

    }
    break;

    case OP_LEA:{

        int value = Low16bits(nextPC + (off9 << 1));
        NEXT_LATCHES.REGS[DR] = value;
    }
    break;

    case OP_TRAP:{
        //set R7
        NEXT_LATCHES.REGS[7] = Low16bits(nextPC);
        int address = Low16bits((trpv8 << 1));
        NEXT_LATCHES.PC = Low16bits(readword(address));
    }
    break;

    default:
    // Unused opcode
    break;
  }

}