/*--------------------------------------------------------------------------*/
/*----------------------- File planningblock_solver.cpp --------------------*/
/*--------------------------------------------------------------------------*/
/** @file
 * SMS++ PlanningBlock solver.
 *
 * A tool that loads a PlanningBlock from a file, configures it with a
 * BlockConfig, which gives it its structure, and a BlockSolverConfig, and
 * solves it with all the loaded Solvers [see solve_Block_file() in
 * common_utils.h]; after each Solver it prints the plan of its solution,
 * with the structures over a horizon, or the counts of the operators,
 * with the others.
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
#include "PlanningBlock.h"

/*--------------------------------------------------------------------------*/
/*-------------------------------- USING -----------------------------------*/
/*--------------------------------------------------------------------------*/

using namespace SMSpp_di_unipi_it;

/*--------------------------------------------------------------------------*/
/*------------------------------- FUNCTIONS --------------------------------*/
/*--------------------------------------------------------------------------*/
/// prints what the solution of \p solver is for the PlanningBlock \p pb

static void report( PlanningBlock * pb , Solver * solver )
{
 if( ( pb->get_structure_type() == PlanningBlock::kNoStructure ) ||
     ( ! solver->has_var_solution() ) )
  return;
 solver->get_var_solution();

 const int st = pb->get_structure_type();
 if( ( st == PlanningBlock::kTimeExpanded ) ||
     ( st == PlanningBlock::kStar ) ) {
  // the plan, in the format of the plans of the IPC, if it is one
  const auto plan = pb->get_plan();
  double cost = 0;
  if( ! pb->is_plan( plan , & cost ) ) {
   std::cout << "The solution is not a plan" << std::endl;
   return;
   }
  std::cout << "Plan:" << std::endl;
  for( auto o : plan )
   std::cout << "(" << pb->get_Op( o ).f_name << ")" << std::endl;
  std::cout << "; cost = " << cost << " (" << plan.size() << " steps)"
	    << std::endl;
  return;
  }

 // the counts of the operators that are used
 const auto cnt = pb->get_counts();
 std::cout << "Counts of the operators:" << std::endl;
 for( Block::Index o = 0 ; o < cnt.size() ; ++o )
  if( cnt[ o ] > 1e-9 )
   std::cout << cnt[ o ] << " (" << pb->get_Op( o ).f_name << ")"
	     << std::endl;
 }

/*--------------------------------------------------------------------------*/

int main( int argc , char ** argv )
{
 // override the default terminate handler to print the exception message
 std::set_terminate( smspp_terminate );

 docopt_desc =
  "SMS++ PlanningBlock solver: loads a classical planning task in the\n"
  "finite-domain representation (a PlanningBlock), gives it the structure\n"
  "of its BlockConfig, solves it with the Solvers of its BlockSolverConfig\n"
  "and prints the plan, or the counts of the operators, of each of them.\n";
 docopt_args =
  "  <file>    the PlanningBlock, in an SMS++ netCDF file (.nc4, a Block\n"
  "            file, or a problem file of which only the Block is used) or\n"
  "            in the output.sas of the translator of Fast Downward\n";
 docopt_examples =
  "  smspp_planningblock_solver output.sas\n"
  "      the state equation heuristic, i.e., the continuous relaxation of\n"
  "      the counts of the operators, by HiGHS\n"
  "  smspp_planningblock_solver -B BCfg-T.txt output.sas\n"
  "      an optimal plan of at most 10 steps\n"
  "  smspp_planningblock_solver -B BCfg-G.txt output.sas\n"
  "      the bound over the projections on the pairs of variables\n"
  "  smspp_planningblock_solver -n output.nc4 output.sas\n"
  "      also write the problem in output.nc4\n";

 process_args( argc , argv );

 return( solve_Block_file< PlanningBlock >( "PlanningBlock" , true , {} ,
					      report ) );
 }

/*--------------------------------------------------------------------------*/
/*-------------------- End File planningblock_solver.cpp -------------------*/
/*--------------------------------------------------------------------------*/
