##############################################################################
################################ makefile ####################################
##############################################################################
#                                                                            #
#   makefile of planningblock_solver                                         #
#                                                                            #
#                              Antonio Frangioni                             #
#                          Dipartimento di Informatica                       #
#                              Universita' di Pisa                           #
#                                                                            #
##############################################################################

# module name
NAME = planningblock_solver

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

# PlanningBlock, with MCFBlock
PBkSDR = ../../PlanningBlock
include $(PBkSDR)/makefile-s

# MCFClass, needed by MCFClassSolver
# this has to be before BundleSolver because there are two definitions of
# OPTstuff, but the one in MCFClass lacks OPTvect.h that is needed by
# the NDOstuff in BundleSolver
MCFC_NO_PATHS = 0
libMCFClDIR = ../../MCFClassSolver/MCFClass
include $(libMCFClDIR)/lib/makefile-inc

# MCFClassSolver, assuming all dependencies (SMS++, MCFBlock, MCFClass) are
# there already (comment out if not required)
MCFCSSDR = ../../MCFClassSolver
include $(MCFCSSDR)/makefile

# BundleSolver, which already includes MILPSolver
BNDSLVSDR = ../../BundleSolver
include $(BNDSLVSDR)/makefile-s

# LagrangianDualSolver; the plain makefile, since SMS++ and MILPSolver are
# already there, brought in by BundleSolver
LgDSLVSDR = ../../LagrangianDualSolver
include $(LgDSLVSDR)/makefile

# BendersDecompositionSolver (comment out if not required)
BnDSLVSDR = ../../BendersDecompositionSolver
include $(BnDSLVSDR)/makefile

# main module (linking phase) - - - - - - - - - - - - - - - - - - - - - - - -

# object files, each module before those it depends on, to which its
# library is linked [see SMSppSOlib in lib/makefile-shared of SMS++]
MOBJ =  $(MCFCSOBJ) $(libMCFClOBJ) $(LgDSLVOBJ) $(BNDSLVOBJ) \
	$(BnDSLVOBJ) $(PBkOBJ) $(SMS++OBJ) $(CMMNUOBJ)

# libraries
MLIB =  $(SMS++LIB) $(PBkLIB) $(libMCFClLIB) $(BNDSLVLIB) $(LgDSLVLIB)

# the objects of the modules as their shared libraries, with the classes
# that wrap an external library in their plugins, as the makefile-c of a
# module has them [see SMSppSOlib in lib/makefile-shared of SMS++]
$(eval $(call SMSppSOlib,M))

# the program links the library of the core and the one of the Block it
# names, the Solvers being asked for by name to the factory, which loads
# their libraries as plugins [see SMSppSOload in lib/makefile-shared of
# SMS++]
$(eval $(call SMSppSOload,M,$(PBkSDR)))

$(DIR)/$(NAME): $(DIR)/planningblock_solver.o $(MOBJ) | $(MPLUGINS)
	$(CC) -o $(DIR)/$(NAME) $^ $(MLIB) $(SW)

# dependencies: every .o from its .cpp + every recursively included .h- - - -

# include directives
MINC =  $(SMS++INC) $(PBkINC) $(MCFCSINC) $(libMCFClINC) $(BNDSLVINC) \
	$(LgDSLVINC) $(BnDSLVINC) $(CMMNUINC)

# includes
MH =    $(SMS++H) $(PBkH) $(MCFCSH) $(BNDSLVH) $(LgDSLVH) $(BnDSLVH) \
	$(CMMNUH)

# compile command

$(DIR)/planningblock_solver.o: $(DIR)/planningblock_solver.cpp $(MH)
	$(CC) -c $(DIR)/planningblock_solver.cpp -o $@ $(MINC) $(SW)

############################ End of makefile #################################
