##############################################################################
################################ makefile ####################################
##############################################################################
#                                                                            #
#   makefile of cflblock_solver                                              #
#                                                                            #
#                              Antonio Frangioni                             #
#                          Dipartimento di Informatica                       #
#                              Universita' di Pisa                           #
#                                                                            #
##############################################################################

# module name
NAME = cflblock_solver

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

# CapacitatedFacilityLocationBlock, with MCFBlock and BinaryKnapsackBlock
CFLBkSDR = ../../CapacitatedFacilityLocationBlock
include $(CFLBkSDR)/makefile-s

# BundleSolver, which already includes MILPSolver
BNDSLVSDR = ../../BundleSolver
include $(BNDSLVSDR)/makefile-s

# LagrangianDualSolver; the plain makefile, since SMS++ and MILPSolver are
# already there, brought in by BundleSolver
LgDSLVSDR = ../../LagrangianDualSolver
include $(LgDSLVSDR)/makefile

# BranchAndXSolver (comment out if not required)
BAXSLVSDR = ../../BranchAndXSolver
include $(BAXSLVSDR)/makefile-s

# main module (linking phase) - - - - - - - - - - - - - - - - - - - - - - - -

# object files, each module before those it depends on, to which its
# library is linked [see SMSppSOlib in lib/makefile-shared of SMS++]
MOBJ =  $(SMS++OBJ) $(CFLBkOBJ) $(LgDSLVOBJ) $(BNDSLVOBJ) $(BAXSLVOBJ) \
	$(CMMNUOBJ)

# libraries
MLIB =  $(SMS++LIB) $(CFLBkLIB) $(BNDSLVLIB) $(LgDSLVLIB) $(BAXSLVLIB)

# the objects of the modules as their shared libraries, with the classes
# that wrap an external library in their plugins, as the makefile-c of a
# module has them [see SMSppSOlib in lib/makefile-shared of SMS++]
$(eval $(call SMSppSOlib,M))

# the program links the library of the core and the one of the Block it
# names, the Solvers being asked for by name to the factory, which loads
# their libraries as plugins [see SMSppSOload in lib/makefile-shared of
# SMS++]
$(eval $(call SMSppSOload,M,$(CFLBkSDR)))

$(DIR)/$(NAME): $(DIR)/cflblock_solver.o $(MOBJ) | $(MPLUGINS)
	$(CC) -o $(DIR)/$(NAME) $^ $(MLIB) $(SW)

# dependencies: every .o from its .cpp + every recursively included .h- - - -

# include directives
MINC =  $(SMS++INC) $(CFLBkINC) $(BNDSLVINC) $(LgDSLVINC) $(BAXSLVINC) \
	$(CMMNUINC)

# includes
MH =    $(SMS++H) $(CFLBkH) $(BNDSLVH) $(LgDSLVH) $(BAXSLVH) $(CMMNUH)

# compile command

$(DIR)/cflblock_solver.o: $(DIR)/cflblock_solver.cpp $(MH)
	$(CC) -c $(DIR)/cflblock_solver.cpp -o $@ $(MINC) $(SW)

############################ End of makefile #################################
