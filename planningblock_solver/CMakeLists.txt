# ----- Requirements -------------------------------------------------------- #
# If it's not being called by the umbrella, we need to
# look for the system-installed libraries.
if (NOT hasParent)
    # Blocks
    find_package(PlanningBlock)
    # Solvers
    find_package(MILPSolver)
    find_package(LagrangianDualSolver)
    find_package(BundleSolver)
    find_package(BendersDecompositionSolver)
    find_package(MCFClassSolver)
endif ()

# ----- Settings ------------------------------------------------------------ #
# The classes of the modules register themselves in the factories from
# static objects, which nothing here names: a shared library is kept by
# what its module asks of the linker, while an archive has to be taken
# whole [see SMSppModule.cmake of SMS++].
smspp_keep_modules()

# ----- planningblock_solver ------------------------------------------------ #
if (TARGET SMS++::PlanningBlock)

    add_executable(planningblock_solver ../common_utils.cpp
                   planningblock_solver.cpp)
    target_include_directories(planningblock_solver PRIVATE ..)
    target_link_libraries(planningblock_solver PRIVATE
            SMS++::PlanningBlock)

    # the Solvers that a configuration may ask for by name, as far as they
    # are built
    foreach (solver MILPSolver LagrangianDualSolver BundleSolver
                    BendersDecompositionSolver MCFClassSolver)
        if (TARGET SMS++::${solver})
            target_link_libraries(planningblock_solver PRIVATE
                    SMS++::${solver})
        endif ()
    endforeach ()

    # Install
    smspp_install(planningblock_solver)
    smspp_install_data(planningblock_solver
            "solve a classical planning task"
            examples/gripper.sas)

endif ()

# --------------------------------------------------------------------------- #
