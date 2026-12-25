/*--------------------------------------------------------------------------*/
/*-------------------------- File ucblock_solver.cpp -----------------------*/
/*--------------------------------------------------------------------------*/
/** @file
 * SMS++ unit commitment solver.
 *
 * A tool that loads a UCBlock from an SMS++ nc4 Block file,
 * optionally configures it with a BlockConfig and a BlockSolverConfig,
 * and solves it with all the loaded Solvers.
 *
 * Optionally, it writes back the Block, the BlockConfig and the
 * BlockSolverConfig on an SMS++ nc4 problem file.
 *
 * \author Niccolo' Iardella \n
 *         Dipartimento di Informatica \n
 *         Universita' di Pisa \n
 *
 * \author Donato Meoli \n
 *         Dipartimento di Informatica \n
 *         Universita' di Pisa \n
 *
 * \copyright &copy; by Niccolo' Iardella, Donato Meoli
 */
/*--------------------------------------------------------------------------*/
/*------------------------------ INCLUDES ----------------------------------*/
/*--------------------------------------------------------------------------*/

#include <iostream>
#include <exception>
#include <iomanip>

#include <Block.h>

#include "common_utils.h"
#include "UCBlock.h"

/*--------------------------------------------------------------------------*/
/* SAVE_TUB: if set to nonzero, an event is registered on the
 * LagrangianDualSolver (which forwards it to its inner [Parallel]BundleSolver)
 * that serializes each ThermalUnitBlock (the inner Block of each LagBFunction)
 * to its own SMS++ netCDF Block file "TUB-<unit>-<iteration>.nc4". The dump
 * frequency is the standard Solver::intEverykIt parameter of the inner Solver,
 * to be set in its ComputeConfig (see config/LDCfg.txt): the event fires every
 * k-th Lagrangian iteration, so dumps come naturally strided. Switch off
 * (default) by leaving SAVE_TUB undefined / 0; switch on by compiling with
 * -DSAVE_TUB=1.
 *
 * With -u <list> (a comma-separated list of indices of sub-Block of the
 * UCBlock, i.e., of components of the Lagrangian dual) only those units are
 * dumped, and for each of them the event also writes, in text files:
 *
 * - map-<unit>.txt, once: the index in the point of the BundleSolver [see
 *   BundleSolver::get_current_point()] of each active Variable of the
 *   component, in the order of its linearizations;
 * - items-<unit>.txt, at each event: the names of the linearizations in the
 *   global pool of the component ("it <iteration> pool <n> <names>"), and
 *   each one that is new or whose constant has changed ("item <name>
 *   <constant> <nonzeros> <index>:<coefficient> ...", the index being that
 *   of the active Variable);
 *
 * and, for all of them, centre.txt, the stability centre ("it <iteration>
 * centre <n> <values>", when it changes) and the last trial point ("it
 * <iteration> trial <n> <values>") of the BundleSolver, and iters.txt, one
 * line per event with the iterations of the BundleSolver, the calls to
 * compute() of the Solver of each unit [see get_elapsed_calls()], which
 * match the lines of its log, and the numbers of entries of the trial point
 * and of the centre that differ from the values of their Variable, one of
 * which is 0 when the map is right. The events come after the master
 * problem and before the next trial point, hence an event sees the items,
 * the centre and the costs of the units of the evaluations of the
 * iteration before. */

#ifndef SAVE_TUB
 #define SAVE_TUB 0
#endif

#if SAVE_TUB
 #include <algorithm>
 #include <fstream>
 #include <map>
 #include <memory>
 #include <sstream>

 #include <Solver.h>
 #include <FRealObjective.h>
 #include <C05Function.h>
 #include <LagBFunction.h>

 #include "BundleSolver.h"
 #include "LagrangianDualSolver.h"
 #include "ThermalUnitBlock.h"
#endif

/*--------------------------------------------------------------------------*/
/*-------------------------------- USING -----------------------------------*/
/*--------------------------------------------------------------------------*/

using namespace SMSpp_di_unipi_it;

/*--------------------------------------------------------------------------*/
/*------------------------------- GLOBALS ----------------------------------*/
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
/*------------------------------ FUNCTIONS ---------------------------------*/
/*--------------------------------------------------------------------------*/

#if SAVE_TUB
/// the units of -u, whose items and centre are also dumped; all the units
/// and no item if empty
static std::vector< Block::Index > dump_units;
#endif

static bool process_specific_arg( int opt )
{
#if SAVE_TUB
 if( opt == 'u' ) {
  std::stringstream ss( optarg );
  for( std::string tok ; std::getline( ss , tok , ',' ) ; ) {
   char * end;
   const long u = std::strtol( tok.c_str() , & end , 10 );
   if( tok.empty() || *end || ( u < 0 ) ) {
    std::cerr << exe << ": -u: " << tok << " is not the index of a unit"
	      << std::endl;
    exit( 1 );
    }
   dump_units.push_back( Block::Index( u ) );
   }
  return( true );
  }
#endif
 // ucblock_solver has no other tool-specific options
 return( false );
 }

/*--------------------------------------------------------------------------*/

int main( int argc , char ** argv )
{
 // override the default terminate handler to print the exception message
 std::set_terminate( smspp_terminate );

 // append new options to default ones- - - - - - - - - - - - - - - - - - - -
 // note that the local options are inserted right before the last (nullptr)
 // record in long_opts

 docopt_desc =
  "SMS++ UCBlock solver: loads a Unit Commitment problem (a UCBlock) and\n"
  "solves it with the Solvers of its BlockSolverConfig.\n";
 docopt_args =
  "  <file>    SMS++ netCDF file (.nc4) holding a UCBlock: a Block file,\n"
  "            or a problem file of which only the Block is used;\n"
  "            <file>[i] selects the i-th Block (or problem) of the file\n";
 docopt_examples =
  "  smspp_ucblock_solver instance.nc4\n"
  "      solve with the default configuration\n"
  "  smspp_ucblock_solver -B '' instance.nc4\n"
  "      the same, with the formulation stored in instance.nc4\n"
  "  smspp_ucblock_solver -O sol.nc4 -C OSolCfg.txt instance.nc4\n"
  "      also save the Solution of the units and of the network in sol.nc4\n"
  "  smspp_ucblock_solver -c myconfig/ instance.nc4\n"
  "      use the Configuration files in myconfig/, e.g. a modified copy\n"
  "      of the installed ones\n";
 // the default -B is the "meta" BlockConfig InnerBCfg.txt, which chooses the
 // formulation of the units and of the network and linearizes the
 // PolyhedralFunctionBlock, without which a :MILPSolver cannot handle the
 // objective of the instances that have one
 default_bconf_name = "InnerBCfg.txt";

#if SAVE_TUB
 short_opts += "u:";
 const std::vector< option > my_opts = {
   { "units" , required_argument , nullptr , 'u' } };
 long_opts.insert( std::prev( long_opts.end() ) ,
                   my_opts.begin() , my_opts.end() );
 help += "  -u, --units <i,j,...>           dump only these units, with the\n"
         "                                  items of their components and\n"
         "                                  the centre of the bundle\n";
#endif

 // process command-line arguments- - - - - - - - - - - - - - - - - - - - - -

 process_args( argc , argv , process_specific_arg );

 // deserialize UCBlock - - - - - - - - - - - - - - - - - - - - - - - - - - -
 Block * block = get_Block( filename );

 if( ! dynamic_cast< UCBlock * >( block ) ) {
  std::cerr << exe << ": " << filename << " is not a UCBlock" << std::endl;
  exit( 1 );
  }

 // BlockConfig-ure and BlockSolverConfig-ure the [UC]Block - - - - - - - - -
 // only the BlockSolverConfig (-S) is mandatory; without a BlockConfig (-B,
 // the formulation, InnerBCfg.txt by default) the UCBlock is solved in the
 // formulation it is deserialized with
 require_solver_config( sconf_file );

 auto b_config = get_config( bconf_file );
 auto s_config = get_config( sconf_file );

 config_Block( block , b_config , s_config );

#if SAVE_TUB
 // register the ThermalUnitBlock-dumping event - - - - - - - - - - - - - - -
 // The Solver registered to the (UC)Block must be a LagrangianDualSolver
 // whose inner Solver is a [Parallel]BundleSolver: the latter is what
 // actually iterates on the Lagrangian dual, and the LagrangianDualSolver
 // transparently forwards both set_par() and set_event_handler() to it.
 {
  LagrangianDualSolver * lds = nullptr;
  for( auto * s : block->get_registered_solvers() )
   if( ( lds = dynamic_cast< LagrangianDualSolver * >( s ) ) )
    break;

  if( ! lds )
   std::cerr << exe << ": SAVE_TUB is on but no LagrangianDualSolver is "
                "registered to the Block; no ThermalUnitBlock will be saved"
             << std::endl;
  else if( const int k =
            lds->get_inner_Solver()->get_int_par( Solver::intEverykIt ) ;
           k < 1 )
   // dumping every iteration of every unit can be hundreds of thousands of
   // small files, so no default is silently applied here: the dump frequency
   // must be set explicitly in the inner Solver ComputeConfig
   std::cerr << exe << ": SAVE_TUB is on but intEverykIt is not set in the "
                "inner Solver ComputeConfig; no ThermalUnitBlock will be saved"
             << std::endl;
  else {
   // the state of the handler, captured (by shared_ptr): the event counter
   // (the event first fires at iteration k and then every k iterations, so
   // the true iteration number put in the filename is (event count) * k),
   // the Variable of the point of the BundleSolver, and the constants of
   // the linearizations already written of each unit of -u
   struct DumpState {
    int events = 0;
    bool mapped = false;
    std::vector< ColVariable * > vars;    // of the point of the bundle
    std::map< const Variable * , Block::Index > index;  // its inverse
    std::vector< double > centre;         // the last one written
    std::map< Block::Index , std::map< Block::Index , double > > known;
    };
   auto st = std::make_shared< DumpState >();
   const std::vector< Block::Index > units = dump_units;

   lds->set_event_handler( ThinComputeInterface::eEverykIteration ,
    [ lds , st , k , units ]() -> int {
     const int it = ++( st->events ) * k;

     // the inner BundleSolver is registered to the Lagrangian-dual Block (LB)
     // built by the LagrangianDualSolver: each of its sub-Blocks (LB_i) holds
     // an FRealObjective whose Function is a LagBFunction, whose inner Block
     // is the original unit (B_i) -- here a ThermalUnitBlock
     Block * LB = lds->get_inner_Solver()->get_Block();
     if( ! LB )
      return( ThinComputeInterface::eContinue );

     auto c05_of = []( Block * b ) -> C05Function * {
      if( auto * fro = dynamic_cast< FRealObjective * >( b->get_objective() ) )
       return( dynamic_cast< C05Function * >( fro->get_function() ) );
      return( nullptr );
      };
     auto selected = [ & ]( Block::Index u ) {
      return( units.empty() ||
	      ( std::find( units.begin() , units.end() , u ) != units.end() ) );
      };

     const auto & subs = LB->get_nested_Blocks();
     auto * bs = dynamic_cast< BundleSolver * >( lds->get_inner_Solver() );

     // the Variable of the point of the BundleSolver: the active ones of the
     // 0-th component (the Objective of LB), then those of each component
     // in its order, each once [see BundleSolver::set_Block()]
     if( ( ! units.empty() ) && ( ! st->mapped ) ) {
      auto add = [ & ]( C05Function * f ) {
       if( ! f )
        return;
       for( Block::Index j = 0 ; j < f->get_num_active_var() ; ++j ) {
        auto * v = static_cast< ColVariable * >( f->get_active_var( j ) );
        if( st->index.try_emplace( v , st->vars.size() ).second )
         st->vars.push_back( v );
        }
       };
      add( c05_of( LB ) );
      for( auto * sub : subs )
       add( c05_of( sub ) );
      st->mapped = true;
      for( auto u : units ) {
       if( u >= subs.size() )
        continue;
       auto * f = c05_of( subs[ u ] );
       if( ! f )
        continue;
       std::ofstream m( "map-" + std::to_string( u ) + ".txt" );
       m << f->get_num_active_var() << "\n";
       for( Block::Index j = 0 ; j < f->get_num_active_var() ; ++j )
        m << st->index[ f->get_active_var( j ) ] << "\n";
       }
      }

     Block::Index unit = 0;
     std::vector< long > calls;
     for( auto * sub : subs ) {
      // sub-Block with an FRealObjective containing a C05Function which is a
      // LagBFunction whose inner Block is a ThermalUnitBlock
      if( selected( unit ) )
       if( auto * lbf = dynamic_cast< LagBFunction * >( c05_of( sub ) ) )
        if( auto * tub = dynamic_cast< ThermalUnitBlock * >(
                                            lbf->get_inner_block() ) ) {
         const std::string fname = "TUB-" + std::to_string( unit ) + "-" +
                                   std::to_string( it ) + ".nc4";
         // NB: Block::-qualified to bypass the serialize( NcGroup & )
         // override that would otherwise hide this base overload
         tub->Block::serialize( fname , eBlockFile );

         if( ! units.empty() ) {
          const auto & slvs = tub->get_registered_solvers();
          calls.push_back( slvs.empty() ? -1
                                        : slvs.front()->get_elapsed_calls() );
          // the linearizations in the global pool, those not yet written
          // in full
          const auto nav = lbf->get_num_active_var();
          const auto gp = Block::Index(
                     lbf->get_int_par( C05Function::intGPMaxSz ) );
          std::vector< Block::Index > names;
          for( Block::Index n = 0 ; n < gp ; ++n )
           if( lbf->is_linearization_there( n ) )
            names.push_back( n );
          std::ofstream o( "items-" + std::to_string( unit ) + ".txt" ,
                           std::ios::app );
          o.precision( 17 );
          o << "it " << it << " pool " << names.size();
          for( auto n : names )
           o << " " << n;
          o << "\n";
          auto & kn = st->known[ unit ];
          std::vector< double > g( nav );
          for( auto n : names ) {
           const double c = lbf->get_linearization_constant( n );
           const auto f = kn.find( n );
           if( ( f != kn.end() ) && ( f->second == c ) )
            continue;
           kn[ n ] = c;
           lbf->get_linearization_coefficients( g.data() ,
                                  Block::Range( 0 , nav ) , n );
           Block::Index nz = 0;
           for( auto x : g )
            nz += ( x != 0 );
           o << "item " << n << " " << c << " " << nz;
           for( Block::Index j = 0 ; j < nav ; ++j )
            if( g[ j ] != 0 )
             o << " " << j << ":" << g[ j ];
           o << "\n";
           }
          }
         }
      ++unit;
      }

     // the centre and the trial point, and the check of the map
     if( ( ! units.empty() ) && bs ) {
      const auto & cur = bs->get_current_point();
      const auto & tri = bs->get_tentative_point();
      std::ofstream c( "centre.txt" , std::ios::app );
      c.precision( 17 );
      auto write = [ & ]( const char * what , const auto & x ) {
       c << "it " << it << " " << what << " " << x.size();
       for( auto v : x )
        c << " " << v;
       c << "\n";
       };
      if( ( st->centre.size() != cur.size() ) ||
          ( ! std::equal( cur.begin() , cur.end() , st->centre.begin() ) ) ) {
       st->centre.assign( cur.begin() , cur.end() );
       write( "centre" , cur );
       }
      write( "trial" , tri );

      // the Variable hold the last point evaluated, the trial point or,
      // when the iteration evaluated none, the centre
      auto off = [ & ]( const auto & x ) -> long {
       if( st->vars.size() != x.size() )
        return( -1 );
       long n = 0;
       for( std::size_t i = 0 ; i < x.size() ; ++i )
        n += ( st->vars[ i ]->get_value() != x[ i ] );
       return( n );
       };
      std::ofstream t( "iters.txt" , std::ios::app );
      t << "it " << it << " bundle " << bs->get_elapsed_iterations()
        << " calls";
      for( auto n : calls )
       t << " " << n;
      t << " offmap " << off( tri ) << " " << off( cur ) << "\n";
      }

     return( ThinComputeInterface::eContinue );
     } );

   if( ! units.empty() ) {
    std::cout << exe << ": SAVE_TUB on; dumping the units";
    for( auto u : units )
     std::cout << " " << u;
    std::cout << " with their items and the centre every " << k
              << " iterations" << std::endl;
    }
   else
    std::cout << exe << ": SAVE_TUB on; dumping every ThermalUnitBlock every "
              << k << " iterations to TUB-<unit>-<iteration>.nc4" << std::endl;
   }
  }
#endif

 // write nc4 problem - - - - - - - - - - - - - - - - - - - - - - - - - - - -
 if( writeprob )
  write_nc4problem( block , b_config , s_config );
 delete b_config;

 // solve - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
 std::cout.setf( std::ios::scientific, std::ios::floatfield );
 std::cout << std::setprecision( 8 );

 set_solver_logs( block );

 solve_all( block );

 // cleanup - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
 cleanup_bsc( block , s_config );
 delete s_config;
 delete block;

 return( 0 );

 }  // end( main )

/*--------------------------------------------------------------------------*/
/*---------------------- End File ucblock_solver.cpp -----------------------*/
/*--------------------------------------------------------------------------*/
