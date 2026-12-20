##############################################################################
################################ makefile ####################################
##############################################################################
#                                                                            #
#   makefile of tssb_solver                                                  #
#                                                                            #
#                              Antonio Frangioni                             #
#                          Dipartimento di Informatica                       #
#                              Universita' di Pisa                           #
#                                                                            #
##############################################################################

# module name
NAME = $(DIR)/tssb_solver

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

# note that the SMS++ complete makefile isincluded in makefile_common

# TwoStageStochasticBlock
TSSBkSDR = ../../TwoStageStochasticBlock
include $(TSSBkSDR)/makefile-s

# define input macros for UCBlock makefile, then include it
UCBckDIR = ../../UCBlock
include $(UCBckDIR)/lib/makefile

# BundleSolver
BNDSLVSDR = ../../BundleSolver
include $(BNDSLVSDR)/makefile-s

# LagrangianDualSolver
LgDSLVSDR = ../../LagrangianDualSolver
include $(LgDSLVSDR)/makefile

# main module (linking phase) - - - - - - - - - - - - - - - - - - - - - - - -

# object files, each module before those it depends on, to which its
# library is linked [see SMSppSOlib in lib/makefile-shared of SMS++]
MOBJ =  $(SMS++OBJ) $(TSSBkOBJ) $(LgDSLVOBJ) $(BNDSLVOBJ) $(UCBckOBJ) \
	$(CMMNUOBJ)

# libraries
MLIB =  $(SMS++LIB) $(TSSBkLIB) $(BNDSLVLIB) $(LgDSLVLIB) $(UCBckLIB)

# the objects of the modules as their shared libraries, with the classes
# that wrap an external library in their plugins, as the makefile-c of a
# module has them [see SMSppSOlib in lib/makefile-shared of SMS++]
$(eval $(call SMSppSOlib,M))

# the program links the library of the core and those of
# TwoStageStochasticBlock, which it names, the other Blocks and the Solvers
# being asked for by name to the factory, which loads their libraries as
# plugins [see SMSppSOload in lib/makefile-shared of SMS++]
$(eval $(call SMSppSOload,M,$(TSSBkSDR)))

$(DIR)/tssb_solver: $(DIR)/tssb_solver.o $(MOBJ) | $(MPLUGINS)
	$(CC) -o $(DIR)/tssb_solver $^ $(MLIB) $(SW)

# dependencies: every .o from its .cpp + every recursively included .h- - - -

# include directives
MINC =  $(SMS++INC) $(TSSBkINC) $(BNDSLVINC) $(LgDSLVINC) $(UCBckINC) \
	-I$(DIR) -I../ucblock_solver $(CMMNUINC)

# includes
MH =    $(SMS++H) $(TSSBkH) $(BNDSLVH) $(LgDSLVH) $(UCBckH) $(CMMNUH)

# compile command

$(DIR)/tssb_solver.o: $(DIR)/tssb_solver.cpp \
    $(DIR)/../common_utils.h $(MH)
	$(CC) -c $(DIR)/tssb_solver.cpp -o $@ $(MINC) $(SW)

############################ End of makefile #################################
