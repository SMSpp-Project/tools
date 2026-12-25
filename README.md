# SMS++ Tools

[![Pipeline](https://gitlab.com/smspp/tools/badges/develop/pipeline.svg)](https://gitlab.com/smspp/tools/-/pipelines?ref=develop)
[![Release](https://gitlab.com/smspp/tools/-/badges/release.svg)](https://gitlab.com/smspp/tools/-/releases)
[![Doxygen](https://img.shields.io/badge/docs-Doxygen-blue)](https://smspp.gitlab.io/smspp-project/)
[![Sphinx](https://img.shields.io/badge/docs-Sphinx-blue)](https://smspp.gitlab.io/smspp-project/sphinx/api/tools/index.html)
[![Manual](https://img.shields.io/badge/docs-Manual-blue)](https://smspp.gitlab.io/smspp-project/manual/)
[![C++ Standard](https://img.shields.io/badge/C%2B%2B-20-blue.svg)](https://en.cppreference.com/w/cpp/20)
[![License: LGPL v3](https://img.shields.io/badge/License-LGPL_v3-blue.svg)](https://www.gnu.org/licenses/lgpl-3.0)
[![Platforms](https://img.shields.io/badge/platform-Linux%20%7C%20macOS%20%7C%20Windows-lightgrey)](https://github.com/SMSpp-Project/smspp-project/actions/workflows/platforms.yml)

A set of tools and examples that use SMS++ library and other modules.
At the moment we provide:

- `block_solver`: a generic Block solver, for any Block in a netCDF file

- `ucblock_solver`: a UCBlock solver

- `sddp_solver`: an SDDPBlock solver

- `tssb_solver`: a TwoStageStochasticBlock solver

- `mssb_solver`: a MultiStageStochasticBlock solver

- `investmentblock_solver`: an InvestmentBlock solver

- `svm_solver`: a SVMBlock solver, i.e., a Support Vector Machine trainer,
  together with the model selection that surrounds the training: hold-out and
  k-fold cross-validation, both stratified, and grid search over the
  hyper-parameters

- `mcfblock_solver`, `bkblock_solver`, `cflblock_solver`,
  `mmcfblock_solver`, `sfdcrblock_solver` and `cspblock_solver`: the solvers
  of MCFBlock, BinaryKnapsackBlock, CapacitatedFacilityLocationBlock,
  MMCFBlock, SingleFlowDCRBlock and CSPBlock, which also read the native text
  formats of their Block

- `planningblock_solver`: the solver of PlanningBlock, which reads a
  classical planning task from netCDF or from the `output.sas` of Fast
  Downward, gives it the structure of its BlockConfig and prints the plan,
  or the counts of the operators, of each Solver

- `design_converter`: converts a file whose Block is in design mode (a
  `UCBlock` whose units or lines carry the design Variable of their
  investment, or a stochastic Block holding such `UCBlock`) into one of
  `InvestmentBlock`, each design an asset, which is the form an
  `InvestmentBlock` accepts

- `trace`: solves a SAT instance (DIMACS, into a `SATBlock`) or a MILP (MPS
  or LP, into an `AbstractBlock`) with every Solver of a BlockSolverConfig
  and writes the trace of the search of each as JSON lines: the steps of
  the SAT solver, the nodes of `BranchAndXSolver`, the incumbent and the
  bound of a `MILPSolver`

- `chgcfg`: a small utility to change some parameters in a configuration
  file while leaving all the rest unchanged

- `dual_trace`: solves the Lagrangian dual of a tiny problem with two
  multipliers with every Solver of a BlockSolverConfig (BundleSolver,
  SubGradSolver) and writes, at every iteration, a trace of multipliers,
  value, subgradient, column, serious step and stability centre, which the
  pages of [opt-playground](https://github.com/dmeoli/opt-playground) replay;
  its configuration files and an instance are in `dual_trace/config`

The installed executables carry the name of the project, e.g.
`smspp_ucblock_solver` and `smspp_chgcfg`, so that they are recognisable
among all the others in a directory such as `/usr/bin`. Each of them is also
installed under the name it had before, `ucblock_solver` and `chgcfg`, which
is a link to it.


## Getting started

These instructions will let you build SMS++ Tools on your system.

The tools also come ready-made, one package each: on Ubuntu as `smspp-ucblock`
(and `smspp-project` for them all), in vcpkg as `smspp[core,ucblock,tools]`,
and in the other channels that the [installation
guide](https://gitlab.com/smspp/smspp-project/-/wikis/Installing-SMS++) of
SMS++ lists. A package gives the tool, here `smspp_ucblock_solver`, with its
configuration files, its examples and its man page. A tool finds its
configuration next to its own executable, so it runs with no `-S` or `-B`. What
follows is about building them yourself.

### Requirements

- [SMS++ core library](https://gitlab.com/smspp/smspp)

- [InvestmentBlock](https://gitlab.com/smspp/investmentblock)

- [MILPSolver](https://gitlab.com/smspp/milpsolver)

- [SDDPBlock](https://gitlab.com/smspp/sddpblock) and its
  dependencies

- [TwoStageStochasticBlock](https://gitlab.com/smspp/twostagestochasticblock)

- [MultiStageStochasticBlock](https://gitlab.com/smspp/multistagestochasticblock)

- [SVMBlock](https://gitlab.com/smspp/svmblock)

- [UCBlock](https://gitlab.com/smspp/ucblock)

- [MCFBlock](https://gitlab.com/smspp/mcfblock),
  [BinaryKnapsackBlock](https://gitlab.com/smspp/binaryknapsackblock),
  [CapacitatedFacilityLocationBlock](https://gitlab.com/smspp/capacitatedfacilitylocationblock),
  [MMCFBlock](https://gitlab.com/smspp/mmcfblock) and
  [SingleFlowDCRBlock](https://gitlab.com/smspp/singleflowdcrblock), each for
  its own solver

### Build and install with CMake

Configure and build with:

```sh
mkdir build
cd build
cmake ..
cmake --build .
```

Optionally, install with:

```sh
make install
```

### Build and install with makefile

Every tool has a hand-made makefile in its directory, which includes
`makefile_common` and the makefiles of the modules the tool links (an
include line can be commented out to drop an optional Solver); with the
paths of the external libraries set in `extlib/makefile-paths` of the
umbrella, a tool is built and installed with

```sh
cd <tool>
make
make install
```


## Usage

All the `*_solver` share a large part of the command-line interface:

The Block solver (`block_solver`) and the Unit Commitment solver (`ucblock_solver`)
share the same interface:

```sh
Usage: smspp_<*_solver> [options] <file>
  or:  smspp_<*_solver> -h | --help
  or:  smspp_<*_solver> -V | --version

Options:
  -h, --help                      print this help
  -V, --version                   print the SMS++ tools version and exit
  -a, --save-state <file>         save State of the Solver
  -B, --blockcfg <file>           Block Configuration
  -b, --load-state <file>         load State for the Solver
  -p, --prefix <path>             the prefix for all Block filenames
  -S, --solvercfg <file>          Solver Configuration
  -c, --configdir <path>          the prefix for all Config filenames
  -I, --inputsol <file>           input Solution
  -O, --outputsol <file>          output Solution
  -C, --outsolcfg <file>          output Solution Configuration
  -o, --output-solution           print the solution after each compute
  -n, --nc4problem <file>         write nc4 problem on file
  -D, --dryrun                    skip the compute() call
  -v[N], --verbose[=N]            verbose output (0 = silent, 1 = basic,
                                  2 = debug, with the Solver logs and the
                                  parameters of the Solvers of the Block,
                                  3 = those of the sub-Blocks' Solvers too);
                                  N is attached, as in -v2 or --verbose=2:
                                  -v 2, with the space, gives level 1
```

With `-v2` the tool prints, before solving, the value each parameter of
the Solvers of the Block has actually been given, along with its default;
with `-v3` it does the same for the Solvers of all the sub-Blocks, those
identical to each other printed once with their number. Together with `-D`
this checks a configuration without solving anything. A Solver writes its
log only if its own verbosity asks for one: the HiGHSMILPSolver of the
installed configurations has `intLogVerb 0`, which has to be raised in the
BlockSolverConfig for `-v2` to show its log.

See the [`examples`](ucblock_solver/examples) directory for sample
input files and configurations.

When the `-B` and/or `-S` options are not given on the command line, each
solver falls back to its own conventional default Configuration files, looked
up relative to the `-c` prefix. For `sddp_solver`, `tssb_solver` and
`mssb_solver` the `-c` prefix itself defaults to `config/`, so those need no
`-c` at all when run from the tool directory. The per-tool defaults are:

| tool                     | default `-B`                          | default `-S`   |
|--------------------------|---------------------------------------|----------------|
| `sddp_solver`            | `SDDPBCfg.txt`                        | `SDDPSCfg.txt` |
| `tssb_solver`            | `TSSBCfg.txt`                         | `TSSBSCfg.txt` |
| `mssb_solver`            | `InnerBCfg.txt`                       | `MSSBSCfg.txt` |
| `investmentblock_solver` | `InnerBCfg.txt`                       | `BSPar.txt`    |
| `ucblock_solver`         | `InnerBCfg.txt`                       | `BSCfg.txt`    |
| `block_solver`           | `BCfg.txt`                            | `BSCfg.txt`    |
| `mcfblock_solver` and the other five | `BCfg.txt`                | `BSCfg.txt`    |
| `planningblock_solver`   | `BCfg.txt`                            | `BSCfg.txt`    |
| `svm_solver`             | `SVMCfg.txt`                          | `SVMSCfg.txt`  |

For `sddp_solver` the default `-B` is the "meta" BlockConfig `SDDPBCfg.txt`,
dispatched to the Blocks of the inner Block of each stage, which linearises
the `PolyhedralFunctionBlock` and shapes the network/units; the stages are
solved via `LagrangianDualSolver` with `-B SDDPBCfg-LD.txt -S SDDPSCfg-LD.txt`
(`-S SDDPSCfg-greedy-LD.txt` in simulation). Passing a generic `BCfg.txt` instead is wrong and
makes the MILPSolver throw "Unknown type of Objective Function". The fallback
applies only when the file is actually reachable, so a missing default is
silently ignored, and explicit `-B`/`-S` always take precedence; an empty
name, as in `-B ''`, means no file at all.

The `-c` prefix is applied to *every* Configuration filename, not only the
top-level `-B`/`-S` files but also every filename referenced from inside a
config file: the `*filename` include mechanism, the `strInnerBSC` of
`sddp_solver` and the `str_LagBF_BSCfg` meta-config chains. A run from any working directory therefore
resolves every config relative to `-c`: point `-c` at the directory holding the
`.txt` files and the tool needs no particular current directory (this is what
lets an external driver such as pySMSpp invoke the tool from an arbitrary
location). Consequently, filenames referenced from inside a config file are
written *bare* (e.g. `*PFBCfg.txt`, `strInnerBSC UCBSCfg.txt`), without a
`config/` component, since `-c` supplies the base directory.

Every tool with a `config/` directory installs it, under
`share/SMS++_tools/<tool>/config`, and uses it when `-c` is not given and
none of its Configuration files is found with its own prefix: the whole
configuration then comes from the installed directory, which the tool finds
relative to its executable, so an installed tool runs from anywhere with no
option at all. A file in the current directory, or an explicit `-c`, always
takes precedence; `--help` prints the installed directory, and `-v` which
files are in use. `--help` also lists the exit status: 0 when the run
completes, whatever the status of the Solvers, nonzero on errors. Next to its
configuration each tool installs its example instances, under
`share/SMS++_tools/<tool>/examples`, and a man page generated from its
`--help` when help2man is available.

### Quick start (run the bundled example)

From each tool's own directory, a plain run on the bundled example is:

```sh
cd sddp_solver            && sddp_solver SDDPBlock.nc4 -p examples/
cd tssb_solver            && tssb_solver examples/toy_tssb.nc4
cd mssb_solver            && mssb_solver examples/big_baked_L8.nc4
cd ucblock_solver         && ucblock_solver examples/Bus_Test.nc4 -c config/
cd investmentblock_solver && investmentblock_solver InvestmentBlockBus.nc4 -c config/ -p examples/
```

`block_solver` is generic and has no configuration of its own: the `BCfg.txt`
and `BSCfg.txt` of the table are looked up in the current directory or under
`-c`, and are otherwise given by `-B` and `-S`, matching the Block in the
file, e.g. `block_solver <file>.nc4 -B <BlockConfig> -S <BlockSolverConfig>`.

### Block solver

The input netCDF file can be a problem file or a Block file:

- a problem file already contains a Block configuration and a Solver
  configuration, so if you provide them by command line they will be ignored;

- a Block file is solved with the given Solver configuration (or the default
  `BSCfg.txt`); the Block configuration is optional, the Block being solved as
  deserialized when none is given.

See the [`examples`](ucblock_solver/examples) directory for sample input
files and configurations.

### InvestmentBlock Solver

`investmentblock_solver` adds the following command-line options to the basic
ones:

```sh
  -x, --initial-investment <file> initial investment
```

The input netCDF file can be a problem file or a block file:

- a problem file already contains a Block configuration and a Solver
  configuration for the InvestmentBlock; the `-S` option is ignored, and the
  `-B` one only concerns the inner Block of the InvestmentFunction;

- for a block file, `-S` gives the BlockSolverConfig of the InvestmentBlock
  and `-B` its BlockConfig, by default `BSPar.txt` and `InnerBCfg.txt`.

The log of the Solver of the InvestmentBlock is printed from `-v1` on,
those of the Solvers of the inner Blocks always.

Everything the InvestmentBlock and its InvestmentFunction receive comes from
the configuration files. `-B` is typically a "meta"-BlockConfig, a map from a
Block classname() to its BlockConfig, which the tool dispatches to the
InvestmentBlock and over the inner Block of its InvestmentFunction, the
UCBlock of every stage of an SDDPBlock included. Its `InvestmentBlock` entry
is an OBlockConfig (`IBOCfg.txt`), which gives the InvestmentFunction its
ComputeConfig (`IFCfg.txt`):
the file of the investment candidates and, in the extra Configuration, the
BlockSolverConfig of the inner Block. The ThermalUnitBlock get the
Perspective Cuts (`TUBCfg-PC.txt`), which `BSCfg.txt` separates on the LP
relaxation, so that HiGHS solves an LP also when the units have quadratic
costs, as in `examples/instance-1`. With `-B InnerBCfg-LD.txt` the inner
UCBlock is solved by the LagrangianDualSolver of `BSCfg-LD.txt` instead of
the linear program of `BSCfg.txt`, the BlockSolverConfig of the
InvestmentBlock (`-S`) being the same. `examples/instance-3` holds an
InvestmentBlock over an SDDPBlock, solved with `-B SDDPBCfg-LD.txt`.

The `-c` option specifies the prefix to the paths to all configuration
files. This means that if PATH is the value passed to the `-c` option, then
the name (or path) to each configuration file will be prepended by
PATH. The `-p` option specifies the prefix to the paths to all files
specified by the attribute "filename" in the input netCDF file.

It is possible to provide an initial point (initial solution or initial
investment) through the `-x` option. This option must be followed by a file
containing the initial point. If there are N assets subject to investment,
then this file must contain N numbers, where the i-th number is the initial
value for the investment in the i-th asset. If this option is not used,
then the initial value x_i for the investment in the i-th asset is
determined as follows. If the lower bound l_i on the i-th investment is
finite, then x_i = l_i. Otherwise, if the upper bound u_i on the i-th
investment is finite, then x_i = u_i. Otherwise, if both bounds are not
finite, then x_i = 0.

The `-o` option outputs the investment found and its value.

There are a few ways to specify the initial state for the first stage
subproblem. This can be done by setting the initial state variable of
SDDPBlock or by setting the initial state parameter of SDDPGreedySolver.

### SDDPBlock Solver

`sddp_solver` adds the following command-line options to the basic ones:

```sh
  -d, --output-dir <dir>          directory where solution and cuts files
                                  are written
  -e, --eliminate-redundant-cuts <file>
                                  remove the redundant cuts of the
                                  PolyhedralFunctions, by the Solver of
                                  the BlockSolverConfig in <file>
  -l, --load-cuts <file>          load cuts from a file
  -n, --num-blocks <number>       number of sub-Blocks per stage
  -i, --scenario <index>          the index of the scenario
  -m, --num-simulations <number>  number of simulations to be performed
  -r, --resolve <file>            solve again with the scenarios of the
                                  SDDPBlock in the file (repeatable)
  -s, --simulation                simulation mode
  -t, --stage <stage>             stage from which initial state is taken
```

The input netCDF file can be a problem file or a block file:

- a problem file already contains a Block configuration and a Solver
  configuration; any Block or Solver configuration provided by command line
  will be ignored;

- for a block file, if a Block configuration or a Solver configuration is not
  provided, a default configuration will be used.

The `-c` option specifies the prefix to the paths to all configuration
files. This means that if PATH is the value passed to the `-c` option, then
the name (or path) to each configuration file will be prepended by PATH. The
`-p` option specifies the prefix to the paths to all files specified by the
attribute "filename" in the input netCDF file.

The `-s` option indicates whether a simulation must be performed. If this
option is used, then the SDDPBlock is solved using the
SDDPGreedySolver. Otherwise, the SDDPBlock is solved by the SDDPSolver.
The default `SDDPSCfg.txt` attaches the SDDPSolver, hence a simulation also
needs `-S BSCfg-sim.txt`, or `-S SDDPSCfg-greedy-LD.txt` with the stages
solved by LagrangianDualSolver. `SDDPSCfg-LD.txt` needs CPLEX, whose
CPXMILPSolver `BSPar-LD.txt` attaches to each stage next to the
LagrangianDualSolver. The logs of the SDDPSolver and of the Solvers of the
stages are always printed, whatever `-v`.

In simulation mode (i.e., when the `-s` option is used), the `-i` option
specifies the index of the scenario for which the problem must be solved. The
index must be a number between 0 and n-1, where n is the number of scenarios
in the SDDPBlock. If this index is not provided, then the problem is solved
for the first scenario. Also in simulation mode, the `-m` option indicates
that consecutive simulations must be performed. Consecutive simulations are
simulations which are launched in sequence, one after the other, and which are
linked by the storage levels. The final state of some stage of a simulation is
used as the initial state for the next simulation. See the comments below for
more details. If the value NUMBER provided by this option is greater than 1,
then NUMBER consecutive simulations are performed.

The `-n` option specifies the number of sub-Blocks of SDDPBlock that must be
constructed for each stage. By default, SDDPBlock contains a single sub-Blocks
for each stage. This option must be provided in order to solve multiple
scenarios in parallel. In this case, the number of scenarios that are solved
in parallel is n (assuming n is not larger than the number of scenarios).

The `-B` and `-S` options are only considered if the given netCDF file is a
BlockFile. The `-B` option specifies either a BlockConfig, applied to every
SDDPBlock, or a "meta" BlockConfig, dispatched by classname to the Blocks of
the inner Block of each stage; the `-S` option specifies
the BlockSolverConfig of every SDDPBlock. When they are not given, `SDDPBCfg.txt`
and `SDDPSCfg.txt` are used.

Initial cuts can be provided by using the `-l` option. This option must be
followed by the path to the file containing the initial cuts. This file must
have the following format. The first line contains a header and its content is
ignored. Each of the following lines represent a cut and has the following
format:

```
t, a_0, a_1, ..., a_k, b
```

where `t` is a stage (an integer between 0 and time horizon minus 1), `a_0`,
..., `a_k` are the coefficients of the cut, and `b` is the constant term of
the cut.

As a preprocessing, given redundant cuts can be removed by using the `-e`
option. Notice that all cuts will be subject to being removed, whether they
are provided in a netCDF file or by the `-l` option.

There are a few ways to specify the initial state for the first stage
subproblem. This can be done by setting the initial state variable of
SDDPBlock or by setting the initial state parameter of SDDPSolver or
SDDPGreedySolver. When running multiple simulations (when both the `-s` and
`-m` options are used), there is an additional way to specify the initial
state. The (final) state of some stage from a simulation can be used as the
initial state for the first stage of the next simulation. The stage at which
the state can be taken to serve as the initial state for the next simulation
can be specified by the `-t` option. This option must be followed by an
integer number STAGE. If STAGE is between 0 and T-1, where T is the time
horizon of the problem, then the solution (final state) of the subproblem
associated with stage STAGE of a simulation will serve as the initial state
for the first stage subproblem of the next simulation. If STAGE does not
belong to that interval (that is, if it is negative or greater than or equal
to T) or if the `-t` option is not used, then no changes are made to the way
the initial state is specified.

### Unit Commitment solver

`ucblock_solver` does not add any tool-specific command-line option to the
basic ones, but for `-u` when it is compiled with `-DSAVE_TUB=1`, as the
studies of the experiments do: the `ThermalUnitBlock` of the units of a
`LagrangianDualSolver` are then written every `intEverykIt` iterations, all
of them or only those of `-u <i,j,...>`, which also gives the items of
their components and the centre of the bundle (see the comment at the top
of `ucblock_solver.cpp`). The input netCDF file may be either a Block file or a problem
file, of which only the Block is used, the configuration always coming from
`-B` and `-S`. The default configuration solves the UCBlock with
HiGHSMILPSolver, and its `InnerBCfg.txt` chooses the formulation of the units
and of the network, which is needed, e.g., by the instances whose objective
contains a PolyhedralFunction; `-B ''` keeps the formulation of the file.
The quadratic costs of the thermal units go to their Perspective Cuts
(`TUBCfg-PC.txt`), and the continuous relaxation of `BSCfg.txt` is an LP
with the cuts at the bounds of the power rather than a QP
(`examples/10_0_1_w.nc4`). An instance whose
network is an `ACNetworkBlock` (`examples/wim*.nc4`) has the second-order
cones of its SOCP relaxation of the AC power flow among its rows, i.e., a
QCP, which HiGHS does not solve: it needs CPXMILPSolver or GRBMILPSolver in
`BSCfg.txt` (and in `OUBSCfg.txt` for the network component of the
Lagrangian Dual). `examples/wim2.nc4` is `examples/wim5.nc4` with the
resistances, reactances and susceptances of the lines in per unit on
100 MVA rather than in ohm and siemens, while the voltages are in kV
and `baseMVA` is 1: its lines are 529 times stiffer, and its SOCP
relaxation so ill-conditioned that GRBMILPSolver solves it with status
20 and the Lagrangian Dual ends with status 20 with either back-end,
while `examples/wim5.nc4` has status 10 with both. `-S UCBSCfg-LD.txt`
solves the Lagrangian Dual, the thermal units by their DP, which does not
represent the deviation from a `ReferenceSchedule` and refuses such a
unit (`examples/wim4.nc4`), and `-S UCBSCfg-LD-EASY.txt` the same with
no easy component, each unit by its own Solver.

### MCFBlock, BinaryKnapsackBlock, CapacitatedFacilityLocationBlock, MMCFBlock, SingleFlowDCRBlock and CSPBlock solvers

`mcfblock_solver`, `bkblock_solver`, `cflblock_solver`, `mmcfblock_solver`,
`sfdcrblock_solver` and `cspblock_solver` read their Block either from an
SMS++ netCDF file, a Block file or a problem file of which only the Block is
used, or from a file in a native text format of the Block, that its `load()`
reads: DIMACS for MCFBlock, FlatZinc for CSPBlock, and the formats that `-f`
selects for the other three. The format is told by the file itself, a netCDF
one or not, while

```sh
  -f, --format <c>                native format of the input file, if not
                                  netCDF
```

chooses among the native ones, e.g. `-f P` for the Pisinger benchmarks of
BinaryKnapsackBlock or `-f m` for the Mnetgen instances of MMCFBlock. The
DIMACS format of SingleFlowDCRBlock does not carry the delay data, so
`sfdcrblock_solver` only reads netCDF files. With `-d`, `mmcfblock_solver`
solves the fixed-charge network design problem of the instance instead,
i.e., the MMCFNetworkDesignBlock that holds it, in the formulation that its
BlockConfig (`-B`) chooses, and `-k <K>` does the same allowing at most K
arcs to be opened.

Their default configurations solve the problem with no license needed: the
MCFSimplex of MCFClass for MCFBlock, the core Dynamic Programming for
BinaryKnapsackBlock, HiGHS on the MILP for CapacitatedFacilityLocationBlock
and MMCFBlock, and the Benders Solver of SingleFlowDCRBlock, whose `MILPCfg.txt`
and `PCCfg.txt` solve its P/C formulation with a :MILPSolver instead. That
of CSPBlock is the FlatZincCSPSolver with the CP-SAT of OR-Tools through
MiniZinc, which needs the MiniZinc bundle [see
`tools/install_flatzinc_backends.sh` of CSPBlock]. Its `BSCfg.txt` reads the
ComputeConfig that CSPBlock installs,
`<datadir>/CSPBlock/config/FlatZincCfg.txt`, as
`../../../CSPBlock/config/FlatZincCfg.txt`; like every file named in a
configuration file, this path is relative to the `-c` prefix (by default
the installed `config/` of the tool), not to the file that names it, and
from that `config/` it leads to the file both in the source tree and in the
installed one. A private configuration given by `-c myconfig/` thus needs
its `BSCfg.txt` to name `FlatZincCfg.txt` by a path relative to
`myconfig/` (or an absolute one), or a copy of `FlatZincCfg.txt` at that
place; an override of it in `BSCfg.txt` selects Gecode or Chuffed by
`vstrFlatZincArgs`, or sets a time limit.

### PlanningBlock solver

`planningblock_solver` reads a PlanningBlock either from an SMS++ netCDF
file or from the `output.sas` that the translator of Fast Downward writes
out of a PDDL task (`fast-downward.py --translate domain.pddl
problem.pddl`, or the CI job `translate` of PlanningBlock for a whole
suite of downward-benchmarks). Its BlockConfig gives the PlanningBlock
its structure: `BCfg.txt`, the default, the counts of the operators with
no time index, whose continuous relaxation is the state equation
heuristic; `BCfg-G.txt` the same over the projections on the pairs of
variables that some operator links, a stronger bound; `BCfg-T.txt` the
operators of each step over 10 steps, whose integer solution is an optimal
plan of at most 10 steps. The default BlockSolverConfig is HiGHS on the
abstract representation of the whole tree; after each Solver, the tool
prints its plan, in the format of the plans of the IPC, or the counts of
the operators.

### TwoStageStochasticBlock solver

`tssb_solver` adds `-k` (`--benders`), which solves the Benders form of the
problem of a Block file, i.e., the here-and-now Variable in the master
problem and the scenarios in the subproblems, by the
BendersDecompositionSolver of `-S TSSBSCfg-BDS.txt` (HiGHS in the master
problem and in the subproblems, which are solved as LP, so that the value
is a lower bound when the scenarios have integer Variable); `--mpi-procs N`,
which launches the tool under `mpirun` with N processes unless it is
already under MPI; and `--mpi-worker`, which the processes started by
`mpirun` receive so that they do not launch it again.

### MultiStageStochasticBlock solver

`mssb_solver` does not add any command-line options to the basic ones. It
applies the BlockConfig of `-B` to the MultiStageStochasticBlock also before
de-serializing it, which is when the extra Configuration of its BlockConfig
has the inner Blocks built on that many threads (EXPERIMENTAL):
`-B InnerBCfg-par.txt`, i.e., `InnerBCfg.txt` plus `MSSBBCfg-par.txt` for the
MultiStageStochasticBlock, builds them on 8 threads.

### SVMBlock solver

`svm_solver` trains the model many times over (the folds of the
cross-validation, the points of the grid, the repetitions), which is why
the options that concern one `compute()` of one Solver (`-D`, `-n`, `-o`,
`-I`, `-a` and `-b`) are refused; `--help` lists its own options.
`SVMSCfg-liblinear.txt` and `SVMSCfg-libsvm.txt` train by LIBLINEAR and by
LIBSVM instead of the SMOSolver of `SVMSCfg.txt`.

### The `chgcfg` utility

```sh
Usage: chgcfg in-cfg out-cfg [ par1 val1 [ par2 val2 [ ... ] ] ]
```

`in-cfg` is the input configuration file. The assumptions are:

- `#` is the comment character, and everything from it to the end of the
  line is comment

- each pair < parameter , value > in the file is at the beginning of a
  separate line, possibly with trailing whitespaces and followed by comment

`out-cfg` is the output configuration file; it must be different from
`in-cfg`, and any existing content in the file is deleted.

Then, an arbitrary number of `par-i val-i` pairs is allowed: each `par-i`
is checked against the existing parameters in `in-cfg`, and if it is found
the value `val-i` is put in `out-cfg` following `par-i`, replacing whatever
is there in `in-file`. Anything that does not contain any of the `par-i` is
copied over unchanged (save possibly for the comments, see below). Note that
each `par-i` *is only replaced once*. That is, the first time (scanning the
file from the beginning to the end) that the parameter is found it is put in
the output file with the replaced value, but from then on that `par-i` is
ignored. This allows to replace parameters that occur multiple times in the
original file by specifying them multiple times in the command line: the
first command-line copy modifies the first occurrence in the file and so on.

The module has a compile-time option, commanded by the macro BAREBONES in
`chgcfg.cpp`; if activated, the produced configuration file will be
stripped by all non-necessary comments and comment lines.


## Getting help

If you need support, you want to submit bugs or propose a new feature, you can
[open a new issue](https://gitlab.com/smspp/tools/-/issues/new).


## Contributing

Please read [CONTRIBUTING.md](CONTRIBUTING.md) for details on our code of
conduct, and the process for submitting merge requests to us.


## Authors

### Current Lead Authors

- **Antonio Frangioni**  
  Dipartimento di Informatica  
  Università di Pisa

- **Ali Ghezelsoflu**  
  Dipartimento di Informatica  
  Università di Pisa

- **Niccolò Iardella**  
  Dipartimento di Informatica  
  Università di Pisa

- **Donato Meoli**  
  Dipartimento di Informatica  
  Università di Pisa

### Previous Lead Authors

- **Rafael Durbano Lobato**  
  Dipartimento di Informatica  
  Università di Pisa

### Contributors


## License

This code is provided free of charge under the [GNU Lesser General Public
License version 3.0](https://opensource.org/licenses/lgpl-3.0.html) -
see the [LICENSE](LICENSE) file for details.


## Disclaimer

The code is currently provided free of charge under an open-source license.
As such, it is provided "*as is*", without any explicit or implicit warranty
that it will properly behave or it will suit your needs. The Authors of
the code cannot be considered liable, either directly or indirectly, for
any damage or loss that anybody could suffer for having used it. More
details about the non-warranty attached to this code are available in the
license description file.
