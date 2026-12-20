##############################################################################
################################ makefile ####################################
##############################################################################
#                                                                            #
#   makefile of sddp_solver                                                  #
#                                                                            #
#                              Antonio Frangioni                             #
#                          Dipartimento di Informatica                       #
#                              Universita' di Pisa                           #
#                                                                            #
##############################################################################

# basic directory
DIR = .

# module name
NAME = $(DIR)/sddp_solver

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

# note that the SMS++ complete makefile isincluded in makefile_common

# BundleSolver
BNDSLVSDR = ../../BundleSolver
include $(BNDSLVSDR)/makefile-s

# LagrangianDualSolver
LgDSLVSDR = ../../LagrangianDualSolver
include $(LgDSLVSDR)/makefile

# define input macros for SDDPBlock makefile + dependencies, then include it
SDDPBkSDR = ../../SDDPBlock
include $(SDDPBkSDR)/makefile-s

# define input macros for UCBlock makefile, then include it
UCBckDIR = ../../UCBlock
include $(UCBckDIR)/lib/makefile

# main module (linking phase) - - - - - - - - - - - - - - - - - - - - - - - -

# object files, each module before those it depends on, to which its
# library is linked [see SMSppSOlib in lib/makefile-shared of SMS++]
MOBJ =  $(SMS++OBJ) $(SDDPBkOBJ) $(LgDSLVOBJ) $(BNDSLVOBJ) $(UCBckOBJ) \
	$(CMMNUOBJ)

# libraries
MLIB =  $(SMS++LIB) $(SDDPBkLIB) $(BNDSLVLIB) $(LgDSLVLIB) $(UCBckLIB)

# the objects of the modules as their shared libraries, with the classes
# that wrap an external library in their plugins, as the makefile-c of a
# module has them [see SMSppSOlib in lib/makefile-shared of SMS++]
$(eval $(call SMSppSOlib,M))

# the program links the library of the core and those of SDDPBlock,
# StochasticBlock and UCBlock, which it names, the Solvers being asked for by
# name to the factory, which loads their libraries as plugins [see SMSppSOload
# in lib/makefile-shared of SMS++]
$(eval $(call SMSppSOload,M,$(SDDPBkSDR) $(StcBlkSDR) $(UCBckDIR)))

# dependencies: every .o from its .cpp + every recursively included .h- - - -

# include directives
MINC =  $(SMS++INC) $(SDDPBkINC) $(BNDSLVINC) $(LgDSLVINC) $(UCBckINC) \
	-I$(DIR) $(CMMNUINC)

# includes
MH =    $(SMS++H) $(SDDPBkH) $(BNDSLVH) $(LgDSLVH) $(UCBckH) $(CMMNUH) \
	$(DIR)/SDDPBlockSolutionOutput.h $(DIR)/UCBlockSolutionOutput.h

# compile commands

$(DIR)/sddp_solver.o: $(DIR)/sddp_solver.cpp $(MH)
	$(CC) -c $(DIR)/sddp_solver.cpp -o $@ $(MINC) $(SW)

$(DIR)/sddp_solver: $(DIR)/sddp_solver.o $(MOBJ) | $(MPLUGINS)
	$(CC) -o $(DIR)/sddp_solver $^ $(MLIB) -I.. $(SW)

############################ End of makefile #################################
