# ----- Requirements -------------------------------------------------------- #
# If it's not being called by the umbrella, we need to
# look for the system-installed libraries.
if (NOT hasParent)
    # Blocks
    find_package(UCBlock)
    find_package(TwoStageStochasticBlock)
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

# ----- mssb_solver --------------------------------------------------------- #
if (TARGET SMS++::UCBlock AND
    TARGET SMS++::MultiStageStochasticBlock)

    add_executable(mssb_solver ../common_utils.cpp
                               mssb_solver.cpp)
    target_compile_features(mssb_solver PUBLIC cxx_std_20)
    target_include_directories(mssb_solver PRIVATE .. ../ucblock_solver)
    target_link_libraries(mssb_solver PRIVATE SMS++::MultiStageStochasticBlock)

    # the Blocks of the stages and the Solvers, which the file and a
    # configuration ask for by name: the factory loads those that are plugins,
    # and only the static ones are linked [see smspp_link_modules() in
    # SMSppModule.cmake of SMS++]
    smspp_link_modules(mssb_solver UCBlock TwoStageStochasticBlock
                       LagrangianDualSolver BundleSolver MILPSolver)

    # Install
    smspp_install(mssb_solver)
    smspp_install_data(mssb_solver "solve a multi-stage stochastic problem")

endif ()

# --------------------------------------------------------------------------- #
