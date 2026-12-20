##############################################################################
################################ makefile ####################################
##############################################################################
#                                                                            #
#   makefile of test (for ucblock_solver)                                    #
#                                                                            #
#                              Antonio Frangioni                             #
#                          Dipartimento di Informatica                       #
#                              Universita' di Pisa                           #
#                                                                            #
##############################################################################

# module name
NAME = ucblock_solver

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

# define input macros for UCBlock makefile, then include it
UCBckDIR = ../../UCBlock
include $(UCBckDIR)/lib/makefile

# BundleSolver
BNDSLVSDR = ../../BundleSolver
include $(BNDSLVSDR)/makefile-s

# LagrangianDualSolver; the plain makefile, since SMS++ and MILPSolver are
# already there, brought in by BundleSolver
LgDSLVSDR = ../../LagrangianDualSolver
include $(LgDSLVSDR)/makefile

# main module (linking phase) - - - - - - - - - - - - - - - - - - - - - - - -

# object files, each module before those it depends on, to which its
# library is linked [see SMSppSOlib in lib/makefile-shared of SMS++]
MOBJ =  $(SMS++OBJ) $(LgDSLVOBJ) $(BNDSLVOBJ) $(UCBckOBJ) $(CMMNUOBJ)

# libraries
MLIB =  $(SMS++LIB) $(BNDSLVLIB) $(LgDSLVLIB) $(UCBckLIB)

# the objects of the modules as their shared libraries, with the classes
# that wrap an external library in their plugins, as the makefile-c of a
# module has them [see SMSppSOlib in lib/makefile-shared of SMS++]
$(eval $(call SMSppSOlib,M))

# the program links the library of the core and those of UCBlock and
# LagrangianDualSolver, which it names (the latter with SAVE_TUB), the Solvers
# being asked for by name to the factory, which loads their libraries as
# plugins [see SMSppSOload in lib/makefile-shared of SMS++]
$(eval $(call SMSppSOload,M,$(UCBckDIR) $(LgDSLVSDR)))

$(DIR)/$(NAME): $(DIR)/ucblock_solver.o $(MOBJ) | $(MPLUGINS)
	$(CC) -o $(DIR)/$(NAME) $^ $(MLIB) $(SW)

# dependencies: every .o from its .cpp + every recursively included .h- - - -

# include directives
MINC =  $(SMS++INC) $(BNDSLVINC) $(LgDSLVINC) $(UCBckINC) $(CMMNUINC)

# includes
MH =    $(SMS++H) $(BNDSLVH) $(LgDSLVH) $(UCBckH) $(CMMNUH)

# compile command

$(DIR)/ucblock_solver.o: $(DIR)/ucblock_solver.cpp $(MH)
	$(CC) -c $(DIR)/ucblock_solver.cpp -o $@ $(MINC) $(SW)

############################ End of makefile #################################
