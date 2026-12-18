# ----- Requirements -------------------------------------------------------- #
# If it's not being called by the umbrella, we need to
# look for the system-installed libraries.
if (NOT hasParent)
    # Blocks
    find_package(CapacitatedFacilityLocationBlock)
    # Solvers
    find_package(LagrangianDualSolver)
    find_package(BundleSolver)
    find_package(BranchAndXSolver)
    find_package(MILPSolver)
endif ()

# ----- Settings ------------------------------------------------------------ #
# The classes of the modules register themselves in the factories from
# static objects, which nothing here names: a shared library is kept by
# what its module asks of the linker, while an archive has to be taken
# whole [see SMSppModule.cmake of SMS++].
smspp_keep_modules()

# ----- cflblock_solver ----------------------------------------------------- #
if (TARGET SMS++::CapacitatedFacilityLocationBlock)

    add_executable(cflblock_solver ../common_utils.cpp
                   cflblock_solver.cpp)
    target_include_directories(cflblock_solver PRIVATE ..)
    target_link_libraries(cflblock_solver PRIVATE
            SMS++::CapacitatedFacilityLocationBlock)

    # the Solvers, which a configuration asks for by name (e.g.,
    # LagrangianDualRelaxationSolverML, in the library of its own that only
    # a build with Torch has): the factory loads those that are plugins, and
    # only the static ones are linked [see smspp_link_modules() in
    # SMSppModule.cmake of SMS++]
    smspp_link_modules(cflblock_solver LagrangianDualSolver
                       LagrangianDualSolverML BundleSolver BranchAndXSolver
                       MILPSolver)

    # Install
    smspp_install(cflblock_solver)
    smspp_install_data(cflblock_solver
            "solve a Capacitated Facility Location problem"
            examples/example.txt)

endif ()

# --------------------------------------------------------------------------- #
