# ----- Requirements -------------------------------------------------------- #
# If it's not being called by the umbrella, we need to
# look for the system-installed libraries.
if (NOT hasParent)
    # Blocks
    find_package(CSPBlock)
endif ()

# ----- Settings ------------------------------------------------------------ #
# The classes of the modules register themselves in the factories from
# static objects, which nothing here names: a shared library is kept by
# what its module asks of the linker, while an archive has to be taken
# whole [see SMSppModule.cmake of SMS++].
smspp_keep_modules()

# ----- cspblock_solver ----------------------------------------------------- #
if (TARGET SMS++::CSPBlock)

    add_executable(cspblock_solver ../common_utils.cpp
                   cspblock_solver.cpp)
    target_include_directories(cspblock_solver PRIVATE ..)
    target_link_libraries(cspblock_solver PRIVATE
            SMS++::CSPBlock)

    # Install
    smspp_install(cspblock_solver)
    smspp_install_data(cspblock_solver
            "solve a constraint satisfaction or optimization problem"
            examples/australia.fzn)

endif ()

# --------------------------------------------------------------------------- #
