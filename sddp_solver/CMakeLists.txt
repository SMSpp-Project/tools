# ----- Requirements -------------------------------------------------------- #
# If it's not being called by the umbrella, we need to
# look for the system-installed libraries.
if (NOT hasParent)
    # Blocks
    find_package(UCBlock)
    find_package(SDDPBlock)
    find_package(PlanningBlock)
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

# ----- sddp_solver --------------------------------------------------------- #
if (TARGET SMS++::UCBlock AND
    TARGET SMS++::SDDPBlock)

    add_executable(sddp_solver ../common_utils.cpp sddp_solver.cpp
                   SDDPBlockSolutionOutput.h UCBlockSolutionOutput.h)
    target_compile_features(sddp_solver PUBLIC cxx_std_20)
    target_include_directories(sddp_solver PRIVATE ..)
    target_link_libraries(sddp_solver PRIVATE SMS++::UCBlock SMS++::SDDPBlock)

    # the Solvers and the Blocks of the stages, which a configuration and the
    # file ask for by name: the factory loads those that are plugins, and only
    # the static ones are linked [see smspp_link_modules() in SMSppModule.cmake
    # of SMS++]
    smspp_link_modules(sddp_solver LagrangianDualSolver BundleSolver
                       MILPSolver PlanningBlock)

    # Install
    smspp_install(sddp_solver)
    smspp_install_data(sddp_solver
            "solve a multi-stage stochastic problem by SDDP"
            examples/SDDPBlock.nc4 examples/Block_0.nc4
            examples/Block_1.nc4 examples/Block_2.nc4)

endif ()

# --------------------------------------------------------------------------- #
