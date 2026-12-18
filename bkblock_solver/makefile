##############################################################################
################################ makefile ####################################
##############################################################################
#                                                                            #
#   makefile of bkblock_solver                                               #
#                                                                            #
#                              Antonio Frangioni                             #
#                          Dipartimento di Informatica                       #
#                              Universita' di Pisa                           #
#                                                                            #
##############################################################################

# module name
NAME = bkblock_solver

# basic directory
DIR = .

# common stuff
include ../makefile_common

# define & include the necessary modules- - - - - - - - - - - - - - - - - - -
# if a module is not used in the current configuration, just comment out the
# corresponding include line
# each module outputs some macros to be used here:
# *OBJ is the final object(s) / library
# *LIB is the external libraries + -L< libdirs >
# *H   is the list of all include files
# *INC is the -I< include directories >

# note that the SMS++ complete makefile is included in makefile_common

# BinaryKnapsackBlock
BKBkSDR = ../../BinaryKnapsackBlock
include $(BKBkSDR)/makefile-s

# MILPSolver, the alternative to the DP Solver of the Block (comment out if
# not required)
MILPSSDR = ../../MILPSolver
include $(MILPSSDR)/makefile-s

# main module (linking phase) - - - - - - - - - - - - - - - - - - - - - - - -

# object files
MOBJ =  $(SMS++OBJ) $(BKBkOBJ) $(MILPSOBJ) $(CMMNUOBJ)

# libraries
MLIB =  $(SMS++LIB) $(BKBkLIB) $(MILPSLIB)

# the objects of the modules as their shared libraries, with the classes
# that wrap an external library in their plugins, as the makefile-c of a
# module has them [see SMSppSOlib in lib/makefile-shared of SMS++]
$(eval $(call SMSppSOlib,M))

$(DIR)/$(NAME): $(DIR)/bkblock_solver.o $(MOBJ)
	$(CC) -o $(DIR)/$(NAME) $^ $(MLIB) $(SW)

# dependencies: every .o from its .cpp + every recursively included .h- - - -

# include directives
MINC =  $(SMS++INC) $(BKBkINC) $(MILPSINC) $(CMMNUINC)

# includes
MH =    $(SMS++H) $(BKBkH) $(MILPSH) $(CMMNUH)

# compile command

$(DIR)/bkblock_solver.o: $(DIR)/bkblock_solver.cpp $(MH)
	$(CC) -c $(DIR)/bkblock_solver.cpp -o $@ $(MINC) $(SW)

############################ End of makefile #################################
