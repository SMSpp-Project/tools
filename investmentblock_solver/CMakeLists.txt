# ----- Requirements -------------------------------------------------------- #
# If it's not being called by the umbrella, we need to
# look for the system-installed libraries.
if (NOT hasParent)
    # Blocks: the InvestmentBlock, and the Blocks its inner Block is made
    # of, which it reaches polymorphically, the tool naming the units and the
    # SDDPBlock to configure and simulate them; the multi-stage stochastic
    # Block brings the two-stage one
    find_package(InvestmentBlock)
    find_package(UCBlock)
    find_package(SDDPBlock)
    find_package(MultiStageStochasticBlock)
    # Solvers
    find_package(LagrangianDualSolver)
    find_package(BundleSolver)
    find_package(MILPSolver)
endif ()

# ----- Settings ------------------------------------------------------------ #
# The classes of the modules register themselves in the factories from
# static objects, which nothing here names: a shared library is kept by
# what its module asks of the linker, while an archive has to be taken
# whole [see SMSppModule.cmake of SMS++].
smspp_keep_modules()

# ----- Tests --------------------------------------------------------------- #
if (TARGET SMS++::InvestmentBlock AND TARGET SMS++::UCBlock AND
    TARGET SMS++::SDDPBlock)

    add_executable(investmentblock_solver ../common_utils.cpp
                                          investmentblock_solver.cpp)
    target_include_directories(investmentblock_solver PRIVATE ..)
    target_link_libraries(investmentblock_solver PRIVATE
                          SMS++::InvestmentBlock SMS++::UCBlock
                          SMS++::SDDPBlock)

    # the Solvers and the other Blocks, which a configuration and the file ask
    # for by name: the factory loads those that are plugins, and only the
    # static ones are linked [see smspp_link_modules() in SMSppModule.cmake of
    # SMS++]
    smspp_link_modules(investmentblock_solver TwoStageStochasticBlock
                       MultiStageStochasticBlock LagrangianDualSolver
                       BundleSolver MILPSolver)

    # Install
    smspp_install(investmentblock_solver)
    smspp_install_data(investmentblock_solver "solve an investment problem"
            examples/InvestmentBlockBus.nc4)

endif ()

# --------------------------------------------------------------------------- #
