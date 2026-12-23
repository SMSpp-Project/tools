/*-------------------------- File cspblock_solver.cpp ----------------------*/
/*--------------------------------------------------------------------------*/
/** @file
 * SMS++ CSPBlock solver.
 *
 * A tool that loads a CSPBlock from a file, configures it with a
 * BlockConfig and a BlockSolverConfig and solves it with all the loaded
 * Solvers; see solve_Block_file() in common_utils.h.
 *
 * \author Donato Meoli \n
 *         Dipartimento di Informatica \n
 *         Universita' di Pisa \n
 *
 * \copyright &copy; by Donato Meoli
 */
/*--------------------------------------------------------------------------*/
/*------------------------------ INCLUDES ----------------------------------*/
/*--------------------------------------------------------------------------*/

#include "common_utils.h"
#include "CSPBlock.h"

/*--------------------------------------------------------------------------*/
/*-------------------------------- USING -----------------------------------*/
/*--------------------------------------------------------------------------*/

using namespace SMSpp_di_unipi_it;

/*--------------------------------------------------------------------------*/

int main( int argc , char ** argv )
{
 // override the default terminate handler to print the exception message
 std::set_terminate( smspp_terminate );

 docopt_desc =
  "SMS++ CSPBlock solver: loads a constraint satisfaction or optimization\n"
  "problem of constraint programming (a CSPBlock) and solves it with the\n"
  "Solvers of its BlockSolverConfig.\n";
 docopt_args =
  "  <file>    the CSPBlock, in an SMS++ netCDF file (.nc4, a Block file,\n"
  "            or a problem file of which only the Block is used) or in the\n"
  "            FlatZinc of CSPBlock::load()\n";
 docopt_examples =
  "  smspp_cspblock_solver instance.fzn\n"
  "      solve with the default configuration, i.e., with the CP-SAT of\n"
  "      OR-Tools through MiniZinc\n"
  "  smspp_cspblock_solver -n instance.nc4 instance.fzn\n"
  "      also write the problem in instance.nc4\n"
  "  smspp_cspblock_solver -c myconfig/ instance.fzn\n"
  "      use the Configuration files in myconfig/, e.g. a modified copy\n"
  "      of the installed ones; a file named inside them is taken\n"
  "      relative to myconfig/, so that BSCfg.txt has to name the\n"
  "      FlatZincCfg.txt of CSPBlock by a path from myconfig/ (or an\n"
  "      absolute one), or myconfig/ hold a copy at that place\n";

 process_args( argc , argv );

 return( solve_Block_file< CSPBlock >( "CSPBlock" ) );
 }

/*--------------------------------------------------------------------------*/
/*---------------------- End File cspblock_solver.cpp ----------------------*/
/*--------------------------------------------------------------------------*/
