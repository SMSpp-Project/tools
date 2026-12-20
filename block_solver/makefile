##############################################################################
################################ makefile ####################################
##############################################################################
#                                                                            #
#   makefile of test (for block_solver)                                      #
#                                                                            #
#                              Antonio Frangioni                             #
#                          Dipartimento di Informatica                       #
#                              Universita' di Pisa                           #
#                                                                            #
##############################################################################

# module name
NAME = block_solver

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

# MCFBlock
MCFBkSDR = ../../MCFBlock
include $(MCFBkSDR)/makefile-s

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

# BundleSolver
BNDSLVSDR = ../../BundleSolver
include $(BNDSLVSDR)/makefile-s

# LagrangianDualSolver
LgDSLVSDR = ../../LagrangianDualSolver
include $(LgDSLVSDR)/makefile

# not necessary, BundleSolver does that already
# MILPSolver
#MILPSSDR = ../../MILPSolver
#include $(MILPSSDR)/makefile-c

# define input macros for UCBlock makefile, then include it
UCBckDIR = ../../UCBlock
include $(UCBckDIR)/lib/makefile

# SDDPBlock (with StochasticBlock), and the basic makefile of
# TwoStageStochasticBlock, since StochasticBlock comes with SDDPBlock already
SDDPBkSDR = ../../SDDPBlock
include $(SDDPBkSDR)/makefile-s
TSSBkSDR = ../../TwoStageStochasticBlock
include $(TSSBkSDR)/makefile

# MCFLemonSolver, assuming all dependencies (MCFBlock) are there already
# (comment out if not required)
# note: -std=c++20 is required if this is included
MCFLESDR = ../../MCFLemonSolver
include $(MCFLESDR)/makefile

# InvestmentBlock
InvsBkSDR = ../../InvestmentBlock
include $(InvsBkSDR)/makefile-s

# main module (linking phase) - - - - - - - - - - - - - - - - - - - - - - - -

# object files, each module before those it depends on, to which its
# library is linked [see SMSppSOlib in lib/makefile-shared of SMS++]
MOBJ =  $(LgDSLVOBJ) $(BNDSLVOBJ) $(UCBckOBJ) $(SMS++OBJ) $(MCFLEOBJ) \
	$(MCFCSOBJ) $(libMCFClOBJ) $(MCFBkOBJ) $(InvsBkOBJ) \
	$(TSSBkOBJ) $(SDDPBkOBJ) $(CMMNUOBJ)

# libraries
MLIB =  $(SMS++LIB) $(BNDSLVLIB) $(LgDSLVLIB) $(UCBckLIB) $(MCFBkLIB) \
	$(libMCFClLIB) $(MCFLELIB) $(MILPSLIB) $(InvsBkLIB) \
	$(SDDPBkLIB) $(TSSBkLIB)

# the objects of the modules as their shared libraries, with the classes
# that wrap an external library in their plugins, as the makefile-c of a
# module has them [see SMSppSOlib in lib/makefile-shared of SMS++]
$(eval $(call SMSppSOlib,M))

# the program links the library of the core only, the Block and the
# Solvers being asked for by name to the factory, which loads their
# libraries as plugins [see SMSppSOload in lib/makefile-shared of SMS++]
$(eval $(call SMSppSOload,M,))

$(DIR)/$(NAME): $(DIR)/block_solver.o $(MOBJ) | $(MPLUGINS)
	$(CC) -o $(DIR)/$(NAME) $^ $(MLIB) $(SW)

# dependencies: every .o from its .cpp + every recursively included .h- - - -

# include directives
MINC =  $(SMS++INC) $(BNDSLVINC) $(LgDSLVINC) $(UCBckINC) $(MCFBkINC) \
	$(MCFCSINC) $(libMCFClINC) $(MCFLEINC) $(InvsBkINC) \
	$(SDDPBkINC) $(TSSBkINC) $(CMMNUINC)

# includes
MH =    $(SMS++H) $(BNDSLVH) $(LgDSLVH) $(UCBckH) $(MCFBkH) $(MCFCSH) \
	$(MCFLEH) $(InvsBkH) $(SDDPBkH) $(TSSBkH) \
	$(CMMNUH)

# compile command

$(DIR)/block_solver.o: $(DIR)/block_solver.cpp $(MH)
	$(CC) -c $(DIR)/block_solver.cpp -o $@ $(MINC) $(SW)

############################ End of makefile #################################
