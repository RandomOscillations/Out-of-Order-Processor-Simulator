CC = g++
OPT = -O3
#OPT = -g
#STANDARD = -std=c++11
WARN = -Wall
CFLAGS = $(OPT) $(STANDARD) $(WARN) $(INC) $(LIB)

# List all your .cc/.cpp files here (source files, excluding header files)
SIM_SRC = sim_proc.cc fetch.cpp decode.cpp rename.cpp regread.cpp dispatch.cpp issue.cpp execute.cpp writeback.cpp retire.cpp rob.cpp registers.cpp

# List corresponding compiled object files here (.o files)
SIM_OBJ = sim_proc.o fetch.o decode.o rename.o regread.o dispatch.o issue.o execute.o writeback.o retire.o rob.o registers.o
 
#################################

# default rule

all: sim
	@echo "my work is done here..."


# rule for making sim

sim: $(SIM_OBJ)
	$(CC) -o sim $(CFLAGS) $(SIM_OBJ) -lm
	@echo "-----------DONE WITH sim-----------"


# generic rule for converting any .cpp file to any .o file
 
.cc.o:
	$(CC) $(CFLAGS)  -c $*.cc

.cpp.o:
	$(CC) $(CFLAGS)  -c $*.cpp


# type "make clean" to remove all .o files plus the sim binary

clean:
	-del /Q /F *.o 2>nul
	-del /Q /F sim.exe 2>nul


# type "make clobber" to remove all .o files (leaves sim binary)

clobber:
	-del /Q /F *.o 2>nul


