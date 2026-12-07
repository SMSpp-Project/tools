##############################################################################
################################ makefile ####################################
##############################################################################
#                                                                            #
#   makefile of trace                                                        #
#                                                                            #
#                              Antonio Frangioni                             #
#                          Dipartimento di Informatica                       #
#                              Universita' di Pisa                           #
#                                                                            #
##############################################################################

# module name
NAME = trace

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

# SATBlock, with the SAT solvers
SATBkSDR = ../../SATBlock
include $(SATBkSDR)/makefile-s

# MILPSolver
MILPSSDR = ../../MILPSolver
include $(MILPSSDR)/makefile-s

# BranchAndXSolver
BAXSLVSDR = ../../BranchAndXSolver
include $(BAXSLVSDR)/makefile-s

# main module (linking phase) - - - - - - - - - - - - - - - - - - - - - - - -

# object files
MOBJ =  $(SMS++OBJ) $(SATBkOBJ) $(MILPSOBJ) $(BAXSLVOBJ) $(CMMNUOBJ)

# libraries
MLIB =  $(SMS++LIB) $(SATBkLIB) $(MILPSLIB) $(BAXSLVLIB)

$(DIR)/$(NAME): $(DIR)/trace.o $(MOBJ)
	$(CC) -o $(DIR)/$(NAME) $^ $(MLIB) $(SW)

# dependencies: every .o from its .cpp + every recursively included .h- - - -

# include directives
MINC =  $(SMS++INC) $(SATBkINC) $(MILPSINC) $(BAXSLVINC) $(CMMNUINC)

# includes
MH =    $(SMS++H) $(SATBkH) $(MILPSH) $(BAXSLVH) $(CMMNUH)

# compile command

$(DIR)/trace.o: $(DIR)/trace.cpp $(MH)
	$(CC) -c $(DIR)/trace.cpp -o $@ $(MINC) $(SW)

############################ End of makefile #################################
