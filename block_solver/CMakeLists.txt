# ----- Requirements -------------------------------------------------------- #
# If it's not being called by the umbrella, we need to
# look for the system-installed libraries.
if (NOT hasParent)
    # Blocks
    find_package(SMS++)
    find_package(MCFBlock)
    find_package(MMCFBlock)
    find_package(InvestmentBlock)
    find_package(UCBlock)
    find_package(SDDPBlock)
    find_package(TwoStageStochasticBlock)
    # Solvers
    find_package(LagrangianDualSolver)
    find_package(BundleSolver)
    find_package(MILPSolver)
    find_package(MCFClassSolver)
    find_package(MCFLemonSolver)
endif ()

# ----- Settings ------------------------------------------------------------ #
# The classes of the modules register themselves in the factories from
# static objects, which nothing here names: a shared library is kept by
# what its module asks of the linker, while an archive has to be taken
# whole [see SMSppModule.cmake of SMS++].
smspp_keep_modules()

# ----- block_solver -------------------------------------------------------- #
add_executable(block_solver ../common_utils.cpp
                            block_solver.cpp)
target_include_directories(block_solver PRIVATE ..)
target_link_libraries(block_solver PRIVATE SMS++::SMS++)

# block_solver reads the Block and asks for the Solvers by the factory,
# which loads the modules that are plugins: only the static ones are linked
# [see smspp_link_modules() in SMSppModule.cmake of SMS++]
smspp_link_modules(block_solver MCFBlock MMCFBlock InvestmentBlock UCBlock
                   SDDPBlock TwoStageStochasticBlock LagrangianDualSolver
                   BundleSolver MILPSolver MCFClassSolver MCFLemonSolver)

# Install
smspp_install(block_solver)
smspp_install_data(block_solver "solve any SMS++ Block")

# --------------------------------------------------------------------------- #
