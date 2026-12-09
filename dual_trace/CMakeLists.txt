# ----- Requirements -------------------------------------------------------- #
# If it's not being called by the umbrella, we need to
# look for the system-installed libraries.
if (NOT hasParent)
    find_package(BundleSolver)
    find_package(SubGradSolver)
    find_package(MILPSolver)
endif ()

# ----- dual_trace ---------------------------------------------------------- #
# HiGHSMILPSolver solves the master problem of BundleSolver [see
# config/MasterBSCfg.txt]: MILPSolver is linked so that it registers in the
# factory
if (TARGET SMS++::BundleSolver AND TARGET SMS++::SubGradSolver
    AND TARGET SMS++::MILPSolver)

    add_executable(dual_trace ../common_utils.cpp dual_trace.cpp)
    target_compile_features(dual_trace PUBLIC cxx_std_20)
    target_include_directories(dual_trace PRIVATE ..)
    target_link_libraries(dual_trace PRIVATE SMS++::BundleSolver
                                             SMS++::SubGradSolver
                                             SMS++::MILPSolver)

    # the traces of the box, written in the build tree
    add_test(NAME dual_trace_box_test
             COMMAND dual_trace box.txt DualBSCfg.txt
                     ${CMAKE_CURRENT_BINARY_DIR}/box
             WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/config)
    # BundleSolver ends with kOK (10), and the three Solvers write a trace
    set_tests_properties(dual_trace_box_test PROPERTIES
        PASS_REGULAR_EXPRESSION
        "BundleSolver #1: status 10, .*SubGradSolver #3: status [0-9]+, [1-9]")

    smspp_install(dual_trace)
    smspp_install_data(dual_trace
                       "traces of the dual solvers for opt-playground"
                       CONFIG_BY_PATH)

endif ()

# --------------------------------------------------------------------------- #
