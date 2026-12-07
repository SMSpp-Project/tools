##############################################################################
################################ makefile ####################################
##############################################################################
#                                                                            #
#   makefile of cspblock_solver                                              #
#                                                                            #
#                              Antonio Frangioni                             #
#                          Dipartimento di Informatica                       #
#                              Universita' di Pisa                           #
#                                                                            #
##############################################################################

# module name
NAME = cspblock_solver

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

# CSPBlock, whose FlatZincCSPSolver runs MiniZinc at run time
CSPBkSDR = ../../CSPBlock
include $(CSPBkSDR)/makefile-s

# main module (linking phase) - - - - - - - - - - - - - - - - - - - - - - - -

# object files
MOBJ =  $(SMS++OBJ) $(CSPBkOBJ) $(CMMNUOBJ)

# libraries
MLIB =  $(SMS++LIB) $(CSPBkLIB)

$(DIR)/$(NAME): $(DIR)/cspblock_solver.o $(MOBJ)
	$(CC) -o $(DIR)/$(NAME) $^ $(MLIB) $(SW)

# dependencies: every .o from its .cpp + every recursively included .h- - - -

# include directives
MINC =  $(SMS++INC) $(CSPBkINC) $(CMMNUINC)

# includes
MH =    $(SMS++H) $(CSPBkH) $(CMMNUH)

# compile command

$(DIR)/cspblock_solver.o: $(DIR)/cspblock_solver.cpp $(MH)
	$(CC) -c $(DIR)/cspblock_solver.cpp -o $@ $(MINC) $(SW)

############################ End of makefile #################################
