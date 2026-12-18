##############################################################################
################################ makefile ####################################
##############################################################################
#                                                                            #
#   makefile of sfdcrblock_solver                                            #
#                                                                            #
#                              Antonio Frangioni                             #
#                          Dipartimento di Informatica                       #
#                              Universita' di Pisa                           #
#                                                                            #
##############################################################################

# module name
NAME = sfdcrblock_solver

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

# SingleFlowDCRBlock
SFDCRBkSDR = ../../SingleFlowDCRBlock
include $(SFDCRBkSDR)/makefile-s

# MILPSolver (comment out if not required)
MILPSSDR = ../../MILPSolver
include $(MILPSSDR)/makefile-s

# main module (linking phase) - - - - - - - - - - - - - - - - - - - - - - - -

# object files
MOBJ =  $(SMS++OBJ) $(SFDCRBkOBJ) $(MILPSOBJ) $(CMMNUOBJ)

# libraries
MLIB =  $(SMS++LIB) $(SFDCRBkLIB) $(MILPSLIB)

# the objects of the modules as their shared libraries, with the classes
# that wrap an external library in their plugins, as the makefile-c of a
# module has them [see SMSppSOlib in lib/makefile-shared of SMS++]
$(eval $(call SMSppSOlib,M))

$(DIR)/$(NAME): $(DIR)/sfdcrblock_solver.o $(MOBJ)
	$(CC) -o $(DIR)/$(NAME) $^ $(MLIB) $(SW)

# dependencies: every .o from its .cpp + every recursively included .h- - - -

# include directives
MINC =  $(SMS++INC) $(SFDCRBkINC) $(MILPSINC) $(CMMNUINC)

# includes
MH =    $(SMS++H) $(SFDCRBkH) $(MILPSH) $(CMMNUH)

# compile command

$(DIR)/sfdcrblock_solver.o: $(DIR)/sfdcrblock_solver.cpp $(MH)
	$(CC) -c $(DIR)/sfdcrblock_solver.cpp -o $@ $(MINC) $(SW)

############################ End of makefile #################################
