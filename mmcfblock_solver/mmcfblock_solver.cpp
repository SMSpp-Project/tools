/*-------------------------- File mmcfblock_solver.cpp ---------------------*/
/*--------------------------------------------------------------------------*/
/** @file
 * SMS++ MMCFBlock solver.
 *
 * A tool that loads a MMCFBlock from a file, configures it with a
 * BlockConfig and a BlockSolverConfig and solves it with all the loaded
 * Solvers; see solve_Block_file() in common_utils.h. With -d, or -k, the
 * Block is instead the MMCFNetworkDesignBlock of the instance, i.e., its
 * fixed-charge network design problem, with the budget of -k, if any.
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
#include "MMCFBlock.h"
#include "MMCFNetworkDesignBlock.h"

/*--------------------------------------------------------------------------*/
/*-------------------------------- USING -----------------------------------*/
/*--------------------------------------------------------------------------*/

using namespace SMSpp_di_unipi_it;

/*--------------------------------------------------------------------------*/

namespace {

bool design = false;  ///< the network design problem, not the MMCF one

/// the budget of the network design problem, none by default
Block::Index budget = Inf< Block::Index >();

bool process_specific_arg( int opt )
{
 switch( opt ) {
  case 'd': design = true; return( true );
  case 'k': design = true; budget = std::stoul( optarg ); return( true );
  }
 return( false );
 }

}  // end( unnamed namespace )

/*--------------------------------------------------------------------------*/

int main( int argc , char ** argv )
{
 // override the default terminate handler to print the exception message
 std::set_terminate( smspp_terminate );

 docopt_desc =
  "SMS++ MMCFBlock solver: loads a Multicommodity Min-Cost Flow problem (an\n"
  "MMCFBlock) and solves it with the Solvers of its BlockSolverConfig.\n";
 docopt_args =
  "  <file>    the MMCFBlock, in an SMS++ netCDF file (.nc4, a Block file,\n"
  "            or a problem file of which only the Block is used) or in a\n"
  "            text format of MMCFBlock::load(), see -f\n";
 docopt_examples =
  "  smspp_mmcfblock_solver instance.dat\n"
  "      solve an instance of the Canad set with the default\n"
  "      configuration, i.e., the MILP with HiGHS\n"
  "  smspp_mmcfblock_solver -f m 64-4-1\n"
  "      the same, for the Mnetgen instance in 64-4-1.nod, .arc, .mut\n"
  "      and .sup\n"
  "  smspp_mmcfblock_solver -c myconfig/ instance.dat\n"
  "      use the Configuration files in myconfig/, e.g. a modified copy\n"
  "      of the installed ones\n"
  "  smspp_mmcfblock_solver -k 24 -B NDCfg.txt -S NDSCfg.txt p33.dat\n"
  "      solve the network design problem of the instance, opening at\n"
  "      most 24 arcs, with the formulation of NDCfg.txt\n";
 add_format_option(
  "                                  s = Canad [default], c = PPRN,\n"
  "                                  m = Mnetgen (<file>.nod, .arc, .mut and\n"
  "                                  .sup), p, o, d, u = Jones-Lustig PSP,\n"
  "                                  OSP, ODS and ODS with <file>.od\n"
  );
 // the default one of the formats of the input file
 input_format = 's';

 short_opts += "dk:";
 const std::vector< option > my_opts = {
   { "design" , no_argument       , nullptr , 'd' } ,
   { "budget" , required_argument , nullptr , 'k' } };
 long_opts.insert( std::prev( long_opts.end() ) ,
                   my_opts.begin() , my_opts.end() );
 help += "  -d, --design                    solve the network design problem"
         "\n"
         "                                  of the instance, an\n"
         "                                  MMCFNetworkDesignBlock\n"
         "  -k, --budget <K>                the same, opening at most K "
         "arcs\n";

 process_args( argc , argv , process_specific_arg );

 // the MMCFBlock is preprocessed as its testers do, which also gives a
 // finite value to the mutual capacities that its file leaves infinite;
 // the sub-Blocks of an MMCFBlock are created with its abstract Variable,
 // which is therefore done before any Solver locks it; the
 // MMCFNetworkDesignBlock is given its whole abstract representation, as
 // a LagrangianDualSolver of the separable formulation wants the Objective
 // of the root there
 if( ! design )
  return( solve_Block_file< MMCFBlock >( "MMCFBlock" , true ,
           []( MMCFBlock * b ) {
	    b->PreProcess();
	    b->generate_abstract_variables();
	    } ) );

 return( solve_Block_file< MMCFNetworkDesignBlock >(
	  "MMCFNetworkDesignBlock" , true ,
	  []( MMCFNetworkDesignBlock * b ) {
	   if( budget < Inf< Block::Index >() )
	    b->set_budget( budget );
	   b->generate_abstract_variables();
	   b->generate_abstract_constraints();
	   b->generate_objective();
	   } ) );
 }

/*--------------------------------------------------------------------------*/
/*---------------------- End File mmcfblock_solver.cpp ---------------------*/
/*--------------------------------------------------------------------------*/
