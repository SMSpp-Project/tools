# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- `ucblock_solver` compiled with `-DSAVE_TUB=1` takes `-u <i,j,...>`,
  the units whose `ThermalUnitBlock` is written at each event, and for
  them the map from the active Variable of their component to the point
  of the BundleSolver, the linearizations of the global pool of the
  component (each in full once), the centre and the trial point of the
  BundleSolver and, at each event, the calls to `compute()` of the Solver
  of each unit, which match the lines of its log; without `-u` it writes
  all the units, as before

- `investmentblock_solver/config` holds `LDCfg-prox.txt`, the
  LagrangianDualSolver of `LDCfg.txt` with the proximal master solved by
  GUROBI by the dual simplex (`MPBCfg-GRB.txt`), t in the rows of the
  master (`intMPFixQuad 1`) and kept while a component has no item
  (`dbltEmpty -1`); the ComputeConfig of the master solver, which
  `MPBCfg.txt` and `MPBCfg-GRB.txt` share, is in `MILPCfg-MPB.txt`

- `tssb_solver/config` holds `TSSBSCfg-BDS.txt`, with `BDSMCfg.txt` and
  `BDSSCfg.txt`, the BendersDecompositionSolver of `-k` with HiGHS in the
  master problem and in the subproblems, which its `--help` names
- `-o` prints, after each `compute()`, the values of the ColVariable of the
  Block and of its sub-Blocks [see `print_var_solution()`], in every tool
  that solves through `solve_all()`

- the makefiles of `bkblock_solver`, `cflblock_solver`, `cspblock_solver`,
  `dual_trace`, `mcfblock_solver`, `mmcfblock_solver`,
  `planningblock_solver`, `sfdcrblock_solver` and `trace`, which link the
  same modules as their CMakeLists.txt, so that every tool can be built
  with `make` in its directory

- `planningblock_solver`, the solver of PlanningBlock, which reads it from
  an SMS++ netCDF file or from the `output.sas` of Fast Downward, with the
  BlockConfig of the state equation (the default), of the pairs of
  variables and of a horizon of 10 steps, and prints the plan, or the
  counts of the operators, of each Solver, HiGHS by default; `solve_all()`
  and `solve_Block_file()` take a function called after each Solver
- `sddp_solver` and `tssb_solver` link PlanningBlock when the build has it,
  so that they solve an SDDPBlock whose stages are planning tasks and a
  TwoStageStochasticBlock whose scenarios are

- `cspblock_solver`, the solver of CSPBlock, which reads it from an SMS++
  netCDF file or from the FlatZinc of `CSPBlock::load()`, the search of the
  instance included, and solves it by default with the FlatZincCSPSolver of
  CP-SAT through MiniZinc

- `mmcfblock_solver -d` solves the network design problem of the instance,
  an MMCFNetworkDesignBlock, and `-k <K>` the same with the budget of at
  most K open arcs

- `smspp_trace` solves an instance, a DIMACS CNF or WCNF file read into a
  `SATBlock` or an MPS or LP file read into an `AbstractBlock`, with every
  Solver of a BlockSolverConfig in turn, and writes for each the trace of
  its search as JSON lines (the steps of the SAT solver of a `SATSolver`,
  the nodes of `BranchAndXSolver`, the incumbent and the bound of a
  `MILPSolver`, then the result), with the configurations of the colouring
  scene in `trace/config`

- `smspp_dual_trace` solves the Lagrangian dual of a tiny problem with two
  multipliers with every Solver of a BlockSolverConfig and writes, at every
  iteration, the trace that the pages of opt-playground replay

### Changed

- `dual_trace` gives the `BoxSolver` to the `LagBFunction`, which uses only
  the inner `Solver` it registers itself

- the `BSCfg.txt` of `cspblock_solver` reads the ComputeConfig of the
  backend that CSPBlock installs (`<datadir>/CSPBlock/config/FlatZincCfg.txt`,
  by a path relative to its own directory), in place of a copy of it

- the `BundleSolver` configurations of `tssb_solver`, `sddp_solver`,
  `investmentblock_solver` and `ucblock_solver` have `intRstAlg` 10, the new
  default, instead of the old one 2 that they wrote, so that they keep their
  lower bounds through a change known in an interval

- breaking: `design_converter` refuses a unit in design mode whose
  `ConstraintsWeight`, the new name of `VariableWeight`, is not 1

- the `BendersDecompositionSolver` of `tssb_solver/config/TSSBSCfg-BDS.txt`
  solves its master in the convex regime, by the cutting-plane method of
  Kelley of the `BundleSolver` of `BDSMCfg.txt`, whose master problem HiGHS
  solves keeping the integer `Variable` integer (`MPBCfg-IP.txt`), instead
  of the MILP regime

- the configuration of `cspblock_solver` asks for the CP-SAT of OR-Tools
  as `cp-sat`, its name in the bundle of MiniZinc from 2.8.6 on, which
  `FlatZincCSPSolver` passes to an older driver as `com.google.ortools.sat`

- `investmentblock_solver` and `sddp_solver` read the flow of a
  `HydroUnitBlock` with `get_flow_rate_value()`, since an arc may not have
  the flow Variable

- the makefiles of the tools put the objects of the modules in their
  shared libraries by `SMSppSOlib` of the core, as the `makefile-c` of a
  module does, so that the classes that wrap an external library are
  plugins and the tools link none of those libraries [see
  `lib/makefile-shared` of SMS++]

- `block_solver`, `mcfblock_solver`, `planningblock_solver`,
  `cflblock_solver` and `svm_solver` link the modules whose classes they
  ask the factory for by name by `smspp_link_modules()` of the core, i.e.,
  only where they are static: with the shared libraries those modules are
  loaded as plugins, so that `block_solver` links the core alone and none
  of them needs CPLEX, Gurobi, SCIP, HiGHS, StOpt, Torch or LIBSVM to
  start; their makefiles do the same by `SMSppSOload` of the core, which
  links the library of the core and that of the Block the tool names
  (none for `block_solver`), the other libraries of the modules being
  made, with their tables, before the tool and loaded by the factory [see
  `lib/makefile-shared` of SMS++]

- `tssb_solver`, `mssb_solver`, `sddp_solver`, `investmentblock_solver`
  and `ucblock_solver` link, with CMake by `smspp_link_modules()` and with
  the makefiles by `SMSppSOload`, the library of the core and those of the
  modules whose classes they name, the other Blocks and the Solvers being
  loaded as plugins; in their makefiles each module comes before those it
  depends on, whose libraries its own is linked against

- `mssb_solver` applies the BlockConfig of `-B` to the
  MultiStageStochasticBlock also before it is de-serialized, through the
  argument `f` of `Block::new_Block( netCDF::NcGroup )`, so that its extra
  Configuration builds the inner Blocks in parallel:
  `config/InnerBCfg-par.txt`, i.e., `InnerBCfg.txt` plus `MSSBBCfg-par.txt`,
  builds them on 8 threads; `get_all()` of `common_utils` does so when its
  new argument `bc_first` is true, of a "meta" BlockConfig with the entry of
  the classname() of the Block, and applies the BlockConfig after as well,
  so that the other tools, which leave it false, are unchanged

- `par_build_test` of `mssb_solver` takes by `-B` the BlockConfig that the
  MultiStageStochasticBlock gets before it is de-serialized, e.g.,
  `config/MSSBBCfg-par.txt`, which builds its inner Blocks on 8 threads,
  and by `-g N` the threads that generate their abstract representation,
  no longer the environment variables `MSSB_PAR_BUILD` and `MSSB_PAR_GEN`

- with `-v3` the Solvers registered to the sub-Blocks log too, e.g., those
  of the subproblems of a Benders or Lagrangian decomposition, whose log
  nothing showed, as `-v3` already prints their parameters

- the tools keep the modules they link and copy the DLLs as the modules do
  [see `SMSppModule.cmake` of SMS++], with no test on the system or on the
  compiler; CMake 3.24 or later is needed

- the name of a tool without the prefix is a link to it, or a copy where the
  system makes no links, with the suffix of the executables of the system

- the tools find the path of their executable, and from it the
  configuration files installed next to it, by Boost.DLL instead of
  `/proc/self/exe`, `_NSGetExecutablePath()` and `_get_pgmptr()`, with no
  test on the operating system

- the tools set the defaults of the variables of Open MPI and UCX that are
  not set yet by `putenv()`, which POSIX and the C library of Windows both
  have, instead of `setenv()` and `_putenv_s()`; `tssb_solver --mpi-procs`
  runs `mpirun` by `std::system()` on every system, instead of `execvp()`
  where there is one, refuses the arguments that a shell would expand
  within double quotes, and exits with success or failure only

### Fixed

- `investmentblock_solver`: the default `IFCfg.txt` gives the
  `InvestmentFunction` the `"UnitBlockConfig"` of `UnitBCfg.txt`, with the
  Solver of the copy of a unit: without it, an instance with a unit sized
  by copies ended with status 20 or at its lower bound

- `investmentblock_solver`: `IFCfg-LD.txt` gives that `"UnitBlockConfig"`
  too, its extra Configuration replacing the one of `IFCfg.txt`

- `dual_trace` deletes the `Objective` of the inner `Block`, which the
  `AbstractBlock` does not delete

- `svm_solver`: the trainings of a model selection (`-k`, `-x`, `-g`, with
  `-i`, `-u` and `-W` too), which run in parallel, write the status, the
  bounds and the name of the Solver kept for the report under a
  `std::mutex`, and the value of gamma that the SVMBlock derives from the
  data (`scale`, `auto`) is resolved before they start; before, each
  training wrote the four from its own thread, and the first ones computed
  and cached gamma in the same SVMBlock at once, which were both data races

- `investmentblock_solver` and `sddp_solver` (also with `-m`) remove and
  delete the Solver of the BlockSolverConfig (`-S`) at the end of each
  Block: they apply a clone of it, which is then `clear()`-ed and applied
  again, while before a cleared clone made apart, which had registered
  nothing, removed nothing [see `BlockSolverConfig::apply()` of SMS++], and
  the Solver (e.g., a GRBMILPSolver with its licence session) were never
  deleted

- `ucblock_solver` solves `examples/10_0_1_w.nc4`, whose ThermalUnitBlock
  have quadratic costs, with the default configuration: `InnerBCfg.txt`
  gives them the Perspective Cuts (`TUBCfg-PC.txt`), and the continuous
  relaxation of `BSCfg.txt` is an LP, with the cuts at the bounds of the
  power, in place of the QP on which HiGHS ended with status 18; its value
  is 1.93314e6, above the 1.93179e6 of the QP; `BSCfg.txt` says that an
  ACNetworkBlock (`examples/wim*.nc4`) makes it a QCP, which needs CPLEX or
  Gurobi

- `ucblock_solver -S UCBSCfg-LD-EASY.txt` solves the instances with a
  HydroSystemUnitBlock (`examples/Bus_Test.nc4`): `InnerBSCfg.txt` gives
  it the Solver of every other unit (`OUBSCfg.txt`), in place of the empty
  `HSUBSCfg.txt`, which is gone, and with `intDoEasy` 0 the run ended with
  "LagBFunction::compute: no inner Solver"; the head of the file says
  that an instance whose components are all easy is solved by
  `UCBSCfg-LD.txt`, while here it is much slower (`examples/alex.nc`)

- `tssb_solver -S TSSBSCfg-LD2-LD2.txt` ends with status 10 on
  `examples/toy_tssb.nc4`, at the value of `TSSBSCfg-LD1-LD1.txt`: the outer
  LagrangianDualSolver gives no target to its components (`intTrgtMng` 0),
  since the cut of an inner one stopped at its target has a large error
  that the bundle cannot reduce (status 20 with no upper bound, with any
  of the bits), and the inner one of `LPBSCfg-LD2.txt` is as accurate as
  that of `LPBSCfg-LD1.txt`, with which the bounds of the outer one are
  valid

- the `LagrangianDualSolver` of `investmentblock_solver` with `-B
  InnerBCfg-LD.txt` (`LDCfg.txt`), of `sddp_solver` with `-S
  SDDPSCfg-LD.txt` (`BSPar-LD.txt`) and of `ucblock_solver` with `-S
  UCBSCfg-LD.txt` or `UCBSCfg-LD-EASY.txt` (`LDCfg.txt`) stabilizes its
  master by a trust region (`intMPStbl` 4, `dbltInit` 1), as `BSPar.txt`
  does for the InvestmentBlock: HiGHS did not solve the QP of the proximal
  master, and the runs ended with status 18 on instances 1 and 2 of
  `investmentblock_solver` and on `Bus_Test.nc4` and `10_0_1_w.nc4` of
  `ucblock_solver`, and with an error on `SDDPBlock.nc4` of `sddp_solver`

- `investmentblock_solver` solves the inner UCBlock of
  `examples/instance-1`, whose ThermalUnitBlock have quadratic costs, with
  the default configuration: `InnerBCfg.txt` gives them the Perspective
  Cuts (`TUBCfg-PC.txt`), which `BSCfg.txt` separates on the LP relaxation
  (`intRelaxIntVars` 2), and HiGHS solves an LP in place of the convex QP
  on which its active set stopped at its iteration limit (status 18); the
  value is that of the perspective relaxation, above the one of the QP

- `investmentblock_solver -B SDDPBCfg-LD.txt` solves `examples/instance-3`:
  the `SDDPGreedySolver` of `GreedyCfg.txt` registers the Solver of
  `BSPar-LD.txt` to the UCBlock of each stage, since the
  `SDDPSimulationSolver` simulates each scenario on a copy of the
  `SDDPBlock` whose stages have no Solver, and the run ended with status 18
  ("BendersBFunction::compute: no Solver attached to sub-Block")

- the `LagrangianDualSolver` of `investmentblock_solver` (`LDCfg.txt`), of
  `sddp_solver` (`BSPar-LD.txt`, `BSPar-greedy-LD.txt`) and of
  `ucblock_solver` (`LDCfg.txt`, now with `intDoEasy` 7) has
  `int_InnerS_WVarSCfg` 0 and `vstr_LDSl_Cfg` with
  `GetInnerVarSolConfig.txt`, so that its `BundleSolver` writes the duals of
  the easy components: before they were not written, and the
  `InvestmentFunction` found them NaN at its first evaluation and failed,
  while `LagrangianDualSolver` now throws in that case (since SMS++ 0.9.0)

- `ucblock_solver` is configured also in a build without
  LagrangianDualSolver, which it links only when the build has it, since
  the program names it only with `SAVE_TUB`

- `investmentblock_solver` writes in the file of `-O` the solution of the
  Solver, with the inner Blocks solved again at its design, rather than
  the last point the Solver evaluated
- `design_converter` answers `-h`/`--help` and `-V`/`--version`, which
  help2man asks of every tool to write its man page
- the examples of the `--help` of `cspblock_solver` and
  `planningblock_solver` give `-n` its file, and those of
  `mmcfblock_solver` and `trace` name no file that is not distributed
- `-n` writes the problem also in `block_solver`, `tssb_solver`,
  `mssb_solver` and `investmentblock_solver`; `svm_solver` refuses `-D`,
  `-n`, `-o`, `-I`, `-a` and `-b`, which do not apply to a model trained
  many times over, instead of ignoring them
- `trace` says that its second argument is not a BlockSolverConfig, where
  it crashed; the man pages of `trace` and `dual_trace` no longer promise
  a `-c` that the two do not have
- `investmentblock_solver -v0` is silent; its `--help` says that `-B`
  reaches the inner Block of a problem file, the `--help` of `sddp_solver`
  gives `-d` and `-e` their argument, and the README the options of
  `tssb_solver`, the defaults of `planningblock_solver` and `svm_solver`,
  the configurations that a simulation of `sddp_solver` needs and that
  `SDDPSCfg-LD.txt` needs CPLEX
- `ucblock_solver` deletes its BlockConfig

- `sddp_solver` prints, and writes the Solution, the State and the cuts,
  on the first MPI rank only, as `SDDPSolver` does: every rank printed the
  outcome and wrote the same files, and then failed on them; it also prints
  the statuses `kLowPrecision` and `kCurveCross` (backward and forward
  values crossed before the required accuracy) of `SDDPSolver`, and the
  number of any other, where it printed nothing, and it warns when the
  dimension `NumSubBlocksPerStage` of the file overrides `-n`

- a native format made of several files, as Mnetgen (`<file>.nod`, `.arc`,
  `.mut` and `.sup`) for `mmcfblock_solver -f m <file>`, is read although
  `<file>` itself does not exist, and an instance that `load()` cannot read
  ends the tool with its message instead of `std::terminate()`

- `mmcfblock_solver` preprocesses the MMCFBlock as its testers do [see
  `MMCFBlock::PreProcess()`], without which the mutual capacities that a
  Mnetgen file leaves infinite stopped the generation of its constraints

## [0.10.0] - 2026-11-16

### Added

- `smspp_sddp_solver -r <file>`, which can be repeated, solves the SDDPBlock
  again after each solution with the scenarios of the SDDPBlock in the file,
  the SDDPSolver starting from the cuts of the previous solution as its
  `intCutsOnChange` says, and a line `Solve k:` gives, for each solution, the
  iterations, the problems of the stages solved in the forward and backward
  passes, the backward and forward values and the cuts moved and removed

- `smspp_svm_solver` prints the bias of the trained model after the two
  bounds, with all its digits, so that the models of two solvers can be
  compared beyond their scores

### Changed

- the configuration of `investmentblock_solver` no longer mentions
  `intHomogeneousDirection`, which has no effect in `:MILPSolver`

### Fixed

- the tools use `smspp_terminate()` of the core, with which each aborts with
  a message when `std::terminate()` is called with no exception, e.g., by the
  destructor of a `std::thread` that can still be joined, where rethrowing
  the null exception crashed

- the configuration of `investmentblock_solver` stabilizes the master by a
  trust region and solves the inner Block by the simplex of HiGHS: with the
  proximal master, whose QP HiGHS does not solve reliably, and the interior
  point, which stalls when the problem is solved again, runs ended with
  `kError` or with "has not solved a convex QP"

- `smspp_design_converter` links on Windows, where the DLL of netCDF-C++
  does not export the type objects such as `netCDF::ncString`

- the examples of `--help` call each tool by the name it is installed with,
  e.g. `smspp_mcfblock_solver`, rather than by the old one, which is only a
  link

## [0.9.0] - 2026-11-03

### Added

- `design_converter`, which writes a Block in design mode (a `UCBlock`
  whose units or lines carry the design Variable of their investment, or a
  `StochasticBlock`, `TwoStageStochasticBlock` or
  `MultiStageStochasticBlock` holding such `UCBlock`) as an
  `InvestmentBlock`, each design an asset, the form an `InvestmentBlock`
  accepts; an `InvestmentBlock` whose inner Block is in design mode has its
  designs made its assets. The flow limits of a line are read for each
  instant, as `DCNetworkBlock` reads them; a Block with an `ObjectiveWeight`
  other than 1, which its Solver does not apply and the `InvestmentBlock`
  would, an `InvestmentBlock` with the design mode in a `Component_<k>`,
  and a unit in design mode with copies ("Scale", or the "VariableWeight"
  that `serialize()` writes, other than 1) or a kappa other than 1, which
  the investment would overwrite, are refused, and a refused conversion
  leaves no output file

### Changed

- `sddp_solver` and `investmentblock_solver` pass the initial state of the
  units to their setters as spans, the forms taking an iterator being gone

- the README leaves the channels that distribute SMS++ to the
  installation guide of the wiki (Installing-SMS++), keeping the names
  of the packages of the module

- `investmentblock_solver` no longer shifts the initial point and the
  solution by the lower bounds of the design Variable, which InvestmentBlock
  no longer reformulates, and its `IBOCfg*.txt` give no Configuration for
  the static constraints

- `investmentblock_solver`, `design_converter` and `block_solver` link the
  Blocks the inner Block of an InvestmentBlock is made of (UCBlock, and
  SDDPBlock and TwoStageStochasticBlock for the first and the last), which
  InvestmentBlock no longer brings, by CMake and by the makefiles; the
  BlockSolverConfig of the SDDPBlock of `investmentblock_solver`
  (`SDDPBSCfg.txt`, `SDDPBSCfg-LP.txt`) has the `SDDPSimulationSolver` of
  SDDPBlock as its first Solver, which the InvestmentFunction takes

- the "meta"-BlockConfig of `investmentblock_solver` give each component of
  an `InvestmentBlock` that has split its inner Block (an `AbstractBlock`)
  the `OBlockConfig` of the `InvestmentBlock`, which gives the
  `InvestmentFunction` of the component the Solver of its inner Block

- the makefiles that include LagrangianDualSolver no longer include
  BranchAndXSolver, which it no longer needs

- `investmentblock_solver` passes the state of a stage to the next on the
  copy of the `SDDPBlock` that the `InvestmentFunction` simulates, and no
  longer puts back the data of the stages at the end of the simulation, nor
  warns that a `ThermalUnitBlock` keeps its `InitUpDownTime`
- `intDoEasy` in the configurations follows the new bits of BundleSolver
  (15 is now 7)
- `investmentblock_solver` no longer refuses an inner Block that is not a
  `UCBlock`, a `TwoStageStochasticBlock` or an `SDDPBlock`: the
  `InvestmentBlock` refuses at load one its assets cannot be sized on

### Fixed

- `design_converter` copies the one value of a vector given once before
  assigning it to every element: `assign()` was given a reference into the
  vector itself, which it does not allow, and with the libc++ of macOS the
  elements could be other than the value

- on Windows, the executables that copy their DLLs next to themselves
  are linked one at a time (a job pool of Ninja), since two copies of the
  same DLL into one directory collided (e.g., with the clang++ of MSYS2)

- `investmentblock_solver/config/BSCfg.txt` asks HiGHS for a primal
  feasibility tolerance of 1e-7 rather than 1e-9: the tolerance is absolute,
  and HiGHS declared the optimum of an inner Block whose solution it called
  infeasible, so that a run ended with no solution

- `ucblock_solver/config/TUBSCfg-DP.txt`,
  `ucblock_solver/config/NUBSCfg-DP.txt` and
  `tssb_solver/config/TUBSCfg-DP.txt` declared no ComputeConfig and wrote
  one all the same, empty, which SMS++ never read: it is gone, and the
  dynamic programming Solver runs with its defaults as it did

- the tools print the upper and the lower bound with all the digits of a
  double (`max_digits10`), rather than with the 6 of the default precision
  of the stream, which is what whoever reads the objective from the output
  of a tool (as pySMSpp does) was given; some lines are wrapped within 79
  columns

- the makefiles of the tests and of the tools build also with g++: they
  take the option that stops at the first error and the one of the
  debugging information, which clang++ and g++ spell differently
  (`-ferror-limit=1` and `-glldb` against `-fmax-errors=1` and `-ggdb`),
  from `SMSppSWERR` and `SMSppSWDBG` of `lib/makefile-OS` of SMS++

- the makefiles that include the one of LagrangianDualSolver include also
  the one of BranchAndXSolver, whose branching rules LagrangianDualSolver
  uses, and so build again

- `chgcfg/makefile` compiles and links `common_utils` and SMS++, as CMake
  does, and so builds again

- `investmentblock_solver/makefile` includes the basic makefile of
  MultiStageStochasticBlock, whose TwoStageStochasticBlock comes with
  InvestmentBlock already, so that the objects are not linked twice

- in the simulation of `sddp_solver`, a thermal unit that shuts down at the
  last instant of a stage starts the next one off for 1 instant
  (`InitUpDownTime` -1) rather than shut down at its instant 0 (0), which
  kept it off 1 instant more than its `MinDownTime`; a unit that has not
  switched since the first stage also counts the `InitUpDownTime` of it
- the tools that solve one Block of a given class (`cflblock_solver`,
  `bkblock_solver` and the like) give the Solvers of the Block their log
  with `-v2`, as the README says and as `block_solver` does
- the initial Solution given with -I is written before the Solvers are
  registered, once the BlockConfig is in place, as well as before each
  `compute()`: a Solver that reads the Block when it is attached, as
  `LagrangianDualSolver` does with the dual values it takes as its first
  multipliers, found it not written yet
- `SDDPSCfg-LD.txt` and `SDDPSCfg.txt` of `sddp_solver` check the
  convergence of the SDDP at every iteration (`intNStepConv 1`), and the
  former stops at the relative accuracy 1e-6 within 10 iterations: with
  `dblAccuracy 0` and a check every 5 iterations the only early stop was
  the crossing of the backward value over the forward one of iteration 0,
  which a difference of 1e-9 decides
- the help of -v says that its level is attached (-v2, --verbose=2), since
  -v 2, with the space, gives level 1; so do the README and its examples

- `block_solver` links MMCFBlock when the build has it, as it does MCFBlock
  and InvestmentBlock, so that it can read an MMCFBlock from a Block file

## [0.8.0] - 2026-10-09

### Added

- the configurations that attach the dynamic programming Solver of the
  nuclear units inside `ucblock_solver` and inside the timing study
  (`NUBSCfg-DP.txt`), the Lagrangian chain of a unit commitment whose units
  are nuclear being otherwise that of the thermal ones

- `investmentblock_solver`: `InnerBCfg-LD.txt` solves the inner UCBlock of the
  `InvestmentFunction` by the `LagrangianDualSolver` (`IBOCfg-LD.txt`,
  `IFCfg-LD.txt`, `BSCfg-LD.txt`), whose ComputeConfig is in `LDCfg.txt`,
  shared with `BSPar-LD.txt`

- `investmentblock_solver` solves an `InvestmentBlock` made of several
  components, as the one into which `deserialize()` splits a
  `TwoStageStochasticBlock`: every step that took the single
  `InvestmentFunction` of the `InvestmentBlock` goes over all of them [see
  `InvestmentBlock::get_investment_functions()`]

- `investmentblock_solver` solves an `InvestmentBlock` whose inner Block is an
  `SDDPBlock`, from a Block file as from a problem file: the UCBlock of each
  stage, which sits behind a `BendersBFunction` that no BlockConfig crosses,
  gets the `-B` "meta"-BlockConfig, and each `SDDPGreedySolver` passes the
  final state of a stage to the next; the problem file used to leave the
  `SDDPBlock` with no Solver, and the Block file refused it.
  `examples/instance-3` is such an instance, with 3 stages and 5 scenarios,
  solved with `-S BSPar.txt -B SDDPBCfg-LD.txt`; with `config/SDDPBSCfg.txt`
  in `IFCfg-SDDP.txt` the stages are solved via `LagrangianDualSolver`, and
  the components that must be hard and whose primal solution the
  `SDDPSolver` needs are named by class in `BSPar-LD.txt`

- `svm_solver` estimates the leave-p-out error on a sample of the subsets
  (-P), repeats an estimate with one seed per repetition (-r), writes the
  seconds and the score of each point of the grid on each split (--csv), asks
  for the bias regularised with the weights (-R), eliminates the features
  recursively with each round optionally reoptimized (-F), walks the grid
  along C keeping the Solver and reoptimizing from the previous point (-W),
  removes each fold from one model and puts it back, the Solver
  re-optimizing after each change (-u), and prints the wall-clock time of the
  whole selection and the sum of the times of its trainings; it starts no
  more workers than there are trainings to run

- `svm_solver/modelsel`, the computational study on the model selection of
  an SVM: the configuration of the Solvers compared, the download of the data
  sets, the campaign guarded by the load of the machine and the tables

- `tssb_solver/ldld`, the computational study on the nested and the
  recursive Lagrangian dual of a `TwoStageStochasticBlock`: a driver of its
  own (`ldld_bench`, which runs one `Solver` of a `BlockSolverConfig` per
  process and prints its bound, time, iterations and peak memory, with an
  optional primal recovery), the configuration of the six methods, the
  generation of the instances, the campaign guarded by the load of the
  machine and the figures and tables; it depends on nothing else in the
  tools and is built on its own, with CMake against an installation or with
  its makefile

- `-v 2` prints the parameters of the Solver attached to the Block and `-v 3`
  those of the Solver of the sub-Block as well, which is how a run says what
  it was actually asked, rather than what the configuration files seem to say

- `ucblock_solver/lagrangian_timing/rules_cost.py`, which says what the
  operating rules of a nuclear unit cost inside a Lagrangian decomposition:
  it reads the CSV that the timing harness writes over two dump sets of the
  same fleet, the same demand and the same regime, one carrying the whole set
  of the rules and one reduced to the original model, and reports, per
  Solver, the median and the worst solve, how many ended on the time limit
  rather than on the problem, and the factor between the two arms

- `tssb_solver` also solves a MultiStageStochasticBlock when the module is
  built, `-k` giving the Benders form over the leaves of its scenario tree

- `-k, --benders` in `tssb_solver`: the Benders form of the problem is
  assembled around it [see TwoStageStochasticBlock::get_Benders_form()] and
  the BlockSolverConfig of `-S` is applied to its root, which is where a
  BendersDecompositionSolver is attached; the tool links the
  BendersDecompositionSolver when CMake finds it, the makefile does not

### Changed

- `investmentblock_solver` passes to each stage of an `SDDPBlock` the
  `InitUpDownTime` of every thermal unit that the simulation gives, besides
  `InitialPower`, and puts it back at the end of the simulation; a unit whose
  Variable are generated takes only a value that keeps its initial state [see
  `ThermalUnitBlock::set_init_updown_time()`] and otherwise keeps its own,
  which is said once on the standard error

- `cflblock_solver` links `LagrangianDualSolver`, `BundleSolver` and
  `BranchAndXSolver` when they are built, as `ucblock_solver` does, so that
  a `CapacitatedFacilityLocationBlock` can be solved by Lagrangian
  decomposition and by a Branch-and-Bound on it

- a meta BlockSolverConfig is applied father-first, as the meta BlockConfig
  and the other dispatches by classname already were, and the sub-Block of
  a Block are looked up after it has been configured

- the hard components of the Lagrangian Dual in `BSPar-LD.txt` and
  `BSPar-greedy-LD.txt` of `sddp_solver`, and in `BSPar-LD.txt` of
  `investmentblock_solver`, are named with `vstrNoEasy` of the inner
  `BundleSolver`, which replaces `vstr_LDSl_NoEasy` of
  `LagrangianDualSolver`: which components are easy is a concept of
  `BundleSolver`, and the classes listed are the same

- the components whose primal solution the `SDDPSolver` and the
  `SDDPGreedySolver` need are named by class in the Configuration of
  `get_var_solution()` of their extra Configuration (`SDDPSCfg-LD.txt`,
  `SDDPSCfg-greedy-LD.txt` of `sddp_solver`, `SDDPCfg.txt` of
  `investmentblock_solver`), a `SimpleConfiguration< std::map< std::string ,
  Configuration * > >` that `LagrangianDualSolver` reads, rather than with
  `vstr_LDSl_VarSol` in the BlockSolverConfig of the stages, which
  `LagrangianDualSolver` no longer has; the duals of the stages of
  `SDDPSCfg-LD.txt`, which were named with `vstr_LDSl_DualSol`, are those of
  the `HydroSystemUnitBlock` and of the relaxed constraints in the
  Configuration of `get_dual_solution()` of the `SDDPSolver`, which the
  `BendersBFunction` of each stage passes on

- the tools no longer link with `--no-as-needed` when the libraries are
  shared, since every module asks the linker itself to keep it (on ELF and on
  macOS, with MSVC by the symbol that forces it in); only the archives of a
  static build are still taken whole

- `sddp_solver` builds no configuration in code: `-B` is a "meta"
  BlockConfig dispatched to the Blocks of the inner Block of each stage
  (`SDDPBCfg.txt` by default, an ordinary BlockConfig is still applied to
  the `SDDPBlock`), and the stages are solved via `LagrangianDualSolver`
  with `-B SDDPBCfg-LD.txt -S SDDPSCfg-LD.txt`, or `-s -B SDDPBCfg-LD.txt
  -S SDDPSCfg-greedy-LD.txt`: the components that are hard and those whose
  primal and dual solution are needed are listed by class in
  `BSPar-LD.txt` and `BSPar-greedy-LD.txt` (`vstrNoEasy` of the inner
  `BundleSolver`) and in the Configurations of `get_var_solution()` and
  `get_dual_solution()` of `SDDPSCfg-LD.txt` and `SDDPSCfg-greedy-LD.txt`,
  so that they hold for any instance; with no `-S` the tool stops rather
  than building a default one

- everything `investmentblock_solver` gives the `InvestmentBlock` and its
  `InvestmentFunction` comes from the configuration files, the tool only
  reading and applying them: the `OBlockConfig` of the `InvestmentBlock`
  (`config/IBOCfg.txt`, the `InvestmentBlock` entry of the "meta"-BlockConfig
  `InnerBCfg.txt`) reformulates the bounds on the investment and gives the
  `InvestmentFunction` its ComputeConfig (`config/IFCfg.txt`), with the file
  of the investment candidates and, in the extra Configuration, the
  BlockSolverConfig of the inner Block; the BlockSolverConfig of the
  `BundleSolver` no longer carries `strInnerBSC`, a parameter that was not
  one and that the tool took out before applying it, nor does the tool fall
  back to `BSCfg.txt`, set the file of the candidates, reformulate the
  bounds or build a default formulation of the inner Block in code. A Block
  file now needs a BlockConfig (`-B`, by default `InnerBCfg.txt`)

- the makefile asks for `-O3 -DNDEBUG` and nothing else, the macro of the
  patch for `boost::any` on macOS having no reason to be there since there is
  no `boost::any` left in the core

- the set of instances is named `pypsa-data`, as the folder that holds it

- the parameter that the feasibility cut of the Benders decomposition needs
  is in the configuration, commented where the Solver refuses it, so that a
  run that wants that cut is one line away instead of a search through the
  documentation

- the master of the Lagrangian dual asks Gurobi for its least numerical care
  and not for none of it, satisfies its own rows tighter than the oracle
  satisfies its own, and declares the residual zero on the scale of the
  model: the extra care costs at every one of the thousands of solves of a
  run, while what the master needs is to be solved consistently

- the configurations of the tools move to the parameter set of BundleSolver
  2.0, the Solver of the master being configured where the master is and not
  where the bundle is, and `Method` and `NumericFocus` counting among the
  integer parameters of that Solver

- a solve that the license service refuses is waited out and tried again, and
  a sweep that stops part way through says so and leaves no file that looks
  like a measurement: the units of a fleet differ from one another, so the
  fleet is timed whole or not at all

- the timing study reaches the nuclear units, and the MILP it compares
  against separates the Perspective Cuts, so that the two arms are the same
  model solved in two ways

### Removed

- the options `-R` and `-j` of `smspp_tssb_solver`: a feasible solution out
  of a Solver that gives a bound comes from the configuration, as everything
  else a Solver does, i.e., from a PrimalProximalHeur (`strRecoveryBSC`) on
  the extensive form and from a BendersDecompositionSolver
  (`strRecoveryBSC`) on the Benders form, which report it as their upper
  bound

- the options `-l`, `-n`, `-r` and `-s` of `investmentblock_solver`, which had
  no effect: the cuts that `-l` named were never loaded, the number of
  sub-Blocks per stage of `-n` was never set, `-r` only relaxed the default
  formulation built in code, which is gone, and `-s` was read and never used;
  `-n` is again the standard option

- the options `-r` and `-z` of `sddp_solver`: `-r` only said that it no
  longer existed, and the hydro system as an easy component of `-z` is a
  `LagrangianDualSolver` configuration (`vstrNoEasy` without
  `HydroSystemUnitBlock`, `vstr_LDSl_Cfg` and `int_InnerS_WVarSCfg`), as are
  `config/get_var_solution_bundle.txt` and `config/BendersBSCfg.txt`, which
  only the code building the configuration read

### Fixed

- `cleanup_bsc()` also cleans the Block configured by the `"*"` entry of a
  meta BlockSolverConfig, whose Solver were never removed

- `investmentblock_solver` exits with a message when the `InvestmentBlock`
  cannot be built (e.g., without -p), instead of crashing; the data that a
  simulation writes into the stages of an `SDDPBlock` are put back at its end,
  so that the next training starts from those of the stages

- `tssb_solver -k` writes (-O) the Solution of the `TwoStageStochasticBlock`,
  one `ScenarioSolution` per scenario as without -k, rather than that of the
  root of its Benders form, which pypsa2smspp could not read back; and
  `solve_all()` takes the function saying whether this process writes the
  Solution and the State, which `tssb_solver` passes since it can run under
  MPI, so that the tool compiles again

- the `MPBCfg.txt` of `ucblock_solver`, `tssb_solver`, `sddp_solver` and
  `investmentblock_solver`, which every default configuration with a
  BundleSolver names, asked for Gurobi, so that these tools stopped at once
  where only HiGHS is there, e.g., in the conda packages: the master is now
  solved by HiGHS, Gurobi being one uncommented line away as the other
  :MILPSolver are

- `sddp_solver` solves an `SDDPBlock` whose scenarios come from a
  `ScenarioGenerator`, such as `examples/SDDPBlock-new.nc4`, also when the
  stages are solved by a `LagrangianDualSolver`: it set scenario 0 at every
  stage before attaching the Solver, i.e., before the pool of scenarios the
  `SDDPSolver` prepares when it is attached, and stopped with "invalid
  scenario index 0"; that was only there for `OSIMPSolver`, which
  `BundleSolver` no longer has, and it is gone

- `ucblock_solver` takes `LagrangianDualSolver` from its plain makefile, as
  the other tools do, rather than from the one that assumes the library was
  installed

- the duals of the pollutant constraints are read by pollutant and by zone
  again, a single index having mixed the zones of one pollutant with those of
  another in the output of the SDDP tool

- `print_status()` closes its parenthesis and goes to a new line whatever the
  status is, `kLowPrecision` and the ones below it having left the line open
  and run into what came next

- `ucblock_solver` and `svm_solver` set the log of their Solver as the other
  tools do, so that `intLogVerb` of a configuration is heard instead of being
  read and dropped

- the header of each file of the pollutant duals written by
  `smspp_sddp_solver` names the zones rather than repeating `Zone_0`

## [0.7.1] - 2026-09-14

### Fixed

- the link that carries the name a tool had before the prefix is made in the
  directory of the install and not in the one of the configure, so that
  `cmake --install --prefix` puts it next to the tool instead of failing on
  the directory of the machine

## [0.7.0] - 2026-09-13

### Changed

- the installed executables carry the name of the project, e.g.
  `smspp_ucblock_solver` and `smspp_chgcfg`, so that they are recognisable
  among all the others where they are installed; each of them is also
  installed under the name it had before, which is a link to it and which a
  later release will drop, and both names have their shell completions and
  their man page

## [0.6.0] - 2026-09-12

### Added

- `svm_solver`, a SVMBlock solver that trains a Support Vector Machine and
  performs the model selection around it: hold-out and k-fold
  cross-validation, both stratified, and grid search over the
  hyper-parameters

- `ml_utils.{h,cpp}`, the model-agnostic machine learning scaffolding that
  `svm_solver` uses, i.e., the splits, the scores and the grid; it depends on
  nothing but the standard library, so any tool training a model can use it

- every tool installs its configuration, its example instances and a man
  page generated from its --help; without -c, when none of its configuration
  files is found with its own prefix, it uses the installed configuration

- the --help of every tool follows the GNU layout, and describes its input
  file, how the configuration files are looked up, some examples and the
  exit status

- an empty name given to -B or -S, as in -B '', means no file at all

- `chgcfg` has --help, --version and a man page, as every other tool

- `mcfblock_solver`, `bkblock_solver`, `cflblock_solver`, `mmcfblock_solver`
  and `sfdcrblock_solver`, the solvers of MCFBlock, BinaryKnapsackBlock,
  CapacitatedFacilityLocationBlock, MMCFBlock and SingleFlowDCRBlock, which
  read their Block from an SMS++ netCDF file or from a native text format of
  it, chosen by -f

### Changed

- the default configurations of `ucblock_solver`, `tssb_solver` and
  `sddp_solver` solve with HiGHSMILPSolver, which needs no license

- the default -B of `ucblock_solver` is InnerBCfg.txt, which chooses the
  formulation of the units and of the network

- -n writes the problem on the file it is given, and -v takes its level only
  when attached, as in -v2 or --verbose=2, so that -v can precede the input
  file

- `svm_solver` takes the kernel from the command line with -K, one of linear,
  poly, gaussian, laplacian and sigmoid, which overrides the one the instance
  carries while keeping its parameters

- `svm_solver` reports the status and the bounds of the training problem in
  the format every other tool uses, and -O writes the trained model, i.e.,
  the `SVMBlockSolution`

- `svm_solver` trains the models of a model selection in parallel, the grid
  and the folds being a cartesian product of independent problems; -j says
  how many at a time

- the splits of `ml_utils` are specified down to the bit, rather than being
  left to the implementation-defined shuffle of the standard library, so that
  a seed gives the same splits everywhere and an experiment can be reproduced
  in any other language

- the PPH configuration of ucblock_solver solves the Lagrangian Dual of
  every proximal iteration to convergence, and follows the parameters of
  PrimalProximalHeur being now named after the algorithm they belong to

- the version of the module is the git tag of its repository, or the
  VERSION.txt of a release tarball, and the shared library carries it: its
  SONAME is major.minor while the major is 0, and it is installed with an
  RPATH relative to itself, so that an installed tree keeps working wherever
  it is moved

### Fixed

- `svm_solver` reads a netCDF SVMBlock again, and looks for the input file at
  the -p prefix whatever its format

- the tools report a missing input file and an unknown option on the
  standard error

- the shell completions of the tools name their tool, instead of nothing

## [0.5.4] - 2025-12-12

### Added

- support fir set\_solver\_log() in all solvers

- std::set_terminate() support in all solvers

- MPI support to the computation of InvestmentFunction

- support for  reading initial State and writing the final one

- support for dry runs

- support for reading initial Solution and writing the final one

### Changed

- all things that can be changed, and the common definitions, are
  now in makefile\_common to reduce code duplication within makefiles
  and to make adapting to one's environment quicker

- all *\_solver executables share the same basic set of command-line
  options, then can add upon it

- updated block solver handling in CutProcessing

### Fixed

- consider UnitBlock scaling when outputting the solution

- get\_installed\_quantity in investment\_solver

## [0.5.3] - 2024-02-29

### Changed

- adapted to new CMake / makefile organisation

### Removed

- the -r option from sddp_solver

## [0.5.2] - 2023-05-17

### Added

- investment_solver keeps track of the best solution found.

- If the State file is not found, investment_solver shows a warning and
  proceeds.

- Save the best solution and the two most recent SolverState in
  investment_solver.

- Implement linear constraints in InvestmentFunction.

- InvestmentFunctionState.

### Changed

- Disable the computation of linearizations in InvestmentFunction in
  simulation mode.

### Fixed

- The initial up and downtimes of thermal units are only updated in
  investment_solver when a single scenario is being simulated.

- Linearization of InvestmentFunction.

## [0.5.1] - 2022-07-01

### Added

- The investment_solver tool to solve an InvestmentBlock.

- The chgcfg tool to change configuration files.

- Consecutive simulations to sddp_solver.

## [0.5.0] - 2021-12-08

### Added

- Multiple parameters to sddp_solver.

- MPI support to sddp_solver.

- Configuration of LagrangianDualSolver in sddp_solver.

### Fixed

- Output of UCBlock solution.

- Initial conditions for simulation in sddp_solver.

## [0.4.0] - 2021-02-05

### Added

- sddp_solver tool.

### Changed

- Block/ucblock/thermalunit solvers have now the same interface.

- Major review of project tree.

## [0.3.1] - 2020-09-28

### Fixed

- A bug in ucblock_solver that prevented configuration loading.

## [0.3.0] - 2020-09-16

### Added

- Support for new configuration framework.

## [0.2.0] - 2020-03-06

### Added

- Changelog.

### Fixed

- Minor fixes.

## [0.1.0] - 2020-01-06

### Added

- First test release.

[Unreleased]: https://gitlab.com/smspp/tools/-/compare/0.10.0...develop
[0.10.0]: https://gitlab.com/smspp/tools/-/compare/0.9.0...0.10.0
[0.9.0]: https://gitlab.com/smspp/tools/-/compare/0.8.0...0.9.0
[0.8.0]: https://gitlab.com/smspp/tools/-/compare/0.7.1...0.8.0
[0.7.1]: https://gitlab.com/smspp/tools/-/compare/0.7.0...0.7.1
[0.7.0]: https://gitlab.com/smspp/tools/-/compare/0.6.0...0.7.0
[0.6.0]: https://gitlab.com/smspp/tools/-/compare/0.5.4...0.6.0
[0.5.4]: https://gitlab.com/smspp/tools/-/compare/0.5.3...0.5.4
[0.5.3]: https://gitlab.com/smspp/tools/-/compare/0.5.2...0.5.3
[0.5.2]: https://gitlab.com/smspp/tools/-/compare/0.5.1...0.5.2
[0.5.1]: https://gitlab.com/smspp/tools/-/compare/0.5.0...0.5.1
[0.5.0]: https://gitlab.com/smspp/tools/-/compare/0.4.0...0.5.0
[0.4.0]: https://gitlab.com/smspp/tools/-/compare/0.3.1...0.4.0
[0.3.1]: https://gitlab.com/smspp/tools/-/compare/0.3.0...0.3.1
[0.3.0]: https://gitlab.com/smspp/tools/-/compare/0.2.0...0.3.0
[0.2.0]: https://gitlab.com/smspp/tools/-/compare/0.1.0...0.2.0
[0.1.0]: https://gitlab.com/smspp/tools/-/tags/0.1.0
