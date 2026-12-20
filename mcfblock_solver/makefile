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

# object files, each module before those it depends on, to which its
# library is linked [see SMSppSOlib in lib/makefile-shared of SMS++]
MOBJ =  $(MCFCSOBJ) $(libMCFClOBJ) $(MCFLEOBJ) $(MILPSOBJ) $(MCFBkOBJ) \
	$(SMS++OBJ) $(CMMNUOBJ)

# libraries
MLIB =  $(SMS++LIB) $(MCFBkLIB) $(libMCFClLIB) $(MCFLELIB) $(MILPSLIB)

# the objects of the modules as their shared libraries, with the classes
# that wrap an external library in their plugins, as the makefile-c of a
# module has them [see SMSppSOlib in lib/makefile-shared of SMS++]
$(eval $(call SMSppSOlib,M))

# the program links the library of the core and the one of the Block it
# names, the Solvers being asked for by name to the factory, which loads
# their libraries as plugins [see SMSppSOload in lib/makefile-shared of
# SMS++]
$(eval $(call SMSppSOload,M,$(MCFBkSDR)))

$(DIR)/$(NAME): $(DIR)/mcfblock_solver.o $(MOBJ) | $(MPLUGINS)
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
