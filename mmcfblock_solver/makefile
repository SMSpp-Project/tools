##############################################################################
################################ makefile ####################################
##############################################################################
#                                                                            #
#   makefile of mmcfblock_solver                                             #
#                                                                            #
#                              Antonio Frangioni                             #
#                          Dipartimento di Informatica                       #
#                              Universita' di Pisa                           #
#                                                                            #
##############################################################################

# module name
NAME = mmcfblock_solver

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

# MMCFBlock, with MCFBlock and BinaryKnapsackBlock
MMCFSDR = ../../MMCFBlock
include $(MMCFSDR)/makefile-s

# BundleSolver, which already includes MILPSolver
BNDSLVSDR = ../../BundleSolver
include $(BNDSLVSDR)/makefile-s

# LagrangianDualSolver; the plain makefile, since SMS++ and MILPSolver are
# already there, brought in by BundleSolver
LgDSLVSDR = ../../LagrangianDualSolver
include $(LgDSLVSDR)/makefile

# main module (linking phase) - - - - - - - - - - - - - - - - - - - - - - - -

# object files
MOBJ =  $(SMS++OBJ) $(MMCFOBJ) $(BNDSLVOBJ) $(LgDSLVOBJ) $(CMMNUOBJ)

# libraries
MLIB =  $(SMS++LIB) $(MMCFLIB) $(BNDSLVLIB) $(LgDSLVLIB)

# the objects of the modules as their shared libraries, with the classes
# that wrap an external library in their plugins, as the makefile-c of a
# module has them [see SMSppSOlib in lib/makefile-shared of SMS++]
$(eval $(call SMSppSOlib,M))

$(DIR)/$(NAME): $(DIR)/mmcfblock_solver.o $(MOBJ)
	$(CC) -o $(DIR)/$(NAME) $^ $(MLIB) $(SW)

# dependencies: every .o from its .cpp + every recursively included .h- - - -

# include directives
MINC =  $(SMS++INC) $(MMCFINC) $(BNDSLVINC) $(LgDSLVINC) $(CMMNUINC)

# includes
MH =    $(SMS++H) $(MMCFH) $(BNDSLVH) $(LgDSLVH) $(CMMNUH)

# compile command

$(DIR)/mmcfblock_solver.o: $(DIR)/mmcfblock_solver.cpp $(MH)
	$(CC) -c $(DIR)/mmcfblock_solver.cpp -o $@ $(MINC) $(SW)

############################ End of makefile #################################
