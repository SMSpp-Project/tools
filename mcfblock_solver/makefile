##############################################################################
################################ makefile ####################################
##############################################################################
#                                                                            #
#   makefile of mcfblock_solver                                              #
#                                                                            #
#                              Antonio Frangioni                             #
#                          Dipartimento di Informatica                       #
#                              Universita' di Pisa                           #
#                                                                            #
##############################################################################

# module name
NAME = mcfblock_solver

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

# MCFBlock
MCFBkSDR = ../../MCFBlock
include $(MCFBkSDR)/makefile-s

# MCFClass, needed by MCFClassSolver
MCFC_NO_PATHS = 0
libMCFClDIR = ../../MCFClassSolver/MCFClass
include $(libMCFClDIR)/lib/makefile-inc

# MCFClassSolver, assuming all dependencies (SMS++, MCFBlock, MCFClass) are
# there already (comment out if not required)
MCFCSSDR = ../../MCFClassSolver
include $(MCFCSSDR)/makefile

# MCFLemonSolver, assuming all dependencies (MCFBlock) are there already
# (comment out if not required)
MCFLESDR = ../../MCFLemonSolver
include $(MCFLESDR)/makefile

# MILPSolver (comment out if not required)
MILPSSDR = ../../MILPSolver
include $(MILPSSDR)/makefile-s

# main module (linking phase) - - - - - - - - - - - - - - - - - - - - - - - -

# object files
MOBJ =  $(SMS++OBJ) $(MCFBkOBJ) $(MCFCSOBJ) $(libMCFClOBJ) $(MCFLEOBJ) \
	$(MILPSOBJ) $(CMMNUOBJ)

# libraries
MLIB =  $(SMS++LIB) $(MCFBkLIB) $(libMCFClLIB) $(MCFLELIB) $(MILPSLIB)

$(DIR)/$(NAME): $(DIR)/mcfblock_solver.o $(MOBJ)
	$(CC) -o $(DIR)/$(NAME) $^ $(MLIB) $(SW)

# dependencies: every .o from its .cpp + every recursively included .h- - - -

# include directives
MINC =  $(SMS++INC) $(MCFBkINC) $(MCFCSINC) $(libMCFClINC) $(MCFLEINC) \
	$(MILPSINC) $(CMMNUINC)

# includes
MH =    $(SMS++H) $(MCFBkH) $(MCFCSH) $(MCFLEH) $(MILPSH) $(CMMNUH)

# compile command

$(DIR)/mcfblock_solver.o: $(DIR)/mcfblock_solver.cpp $(MH)
	$(CC) -c $(DIR)/mcfblock_solver.cpp -o $@ $(MINC) $(SW)

############################ End of makefile #################################
