/*--------------------------------------------------------------------------*/
/*------------------------ File par_build_test.cpp -------------------------*/
/*--------------------------------------------------------------------------*/
/** @file
 * Stand-alone micro-benchmark for the *construction* (de-serialization) of a
 * MultiStageStochasticBlock, used to study the parallelization of building the
 * inner Block tree. It only de-serializes the instance (it does NOT solve
 * it), so the timing window is short and isolates the construction.
 *
 * It is executed as
 *
 *   ./par_build_test [-B FILE] [-g N] <instance.nc4>
 *
 * -B gives a BlockConfig file that is applied to the
 * MultiStageStochasticBlock before it is de-serialized, which is what makes
 * it build its inner Blocks on the threads that the extra Configuration of
 * the BlockConfig says (see MSSBBCfg-par.txt); without it they are built
 * serially. -g N > 1 generates the abstract representation of the inner
 * Blocks on N threads, otherwise serially. So:
 *
 *   ./par_build_test examples/big_baked_L8.nc4                      # serial
 *   ./par_build_test -B config/MSSBBCfg-par.txt examples/big_baked_L8.nc4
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

#include <chrono>
#include <cstdlib>
#include <exception>
#include <functional>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "MultiStageStochasticBlock.h"

#include "UCBlock.h"

/*--------------------------------------------------------------------------*/

using namespace SMSpp_di_unipi_it;

/*--------------------------------------------------------------------------*/

int main( int argc , char ** argv )
{
 const std::string usage = std::string( "usage: " ) + argv[ 0 ] +
                           " [-B FILE] [-g N] <instance.nc4>";
 std::string bconf_file;
 int g_thr = 0;
 int a = 1;
 for( ; ( a + 1 < argc ) && ( argv[ a ][ 0 ] == '-' ) ; a += 2 )
  if( std::string( argv[ a ] ) == "-B" )
   bconf_file = argv[ a + 1 ];
  else
   if( std::string( argv[ a ] ) == "-g" )
    g_thr = std::atoi( argv[ a + 1 ] );
   else {
    std::cerr << usage << std::endl;
    return( 1 );
    }
 if( a + 1 != argc ) {
  std::cerr << usage << std::endl;
  return( 1 );
  }

 BlockConfig * bconf = nullptr;
 if( ! bconf_file.empty() ) {
  auto cfg = Configuration::deserialize( bconf_file );
  bconf = dynamic_cast< BlockConfig * >( cfg );
  if( ! bconf ) {
   std::cerr << bconf_file << " is not a BlockConfig" << std::endl;
   delete cfg;
   return( 1 );
   }
  }

 netCDF::NcFile f( argv[ a ] , netCDF::NcFile::read );
 auto group = f.getGroup( "Block_0" );
 if( group.isNull() ) {
  std::cerr << "no 'Block_0' group in " << argv[ a ] << std::endl;
  delete bconf;
  return( 1 );
  }

 // the BlockConfig is applied before the Block is de-serialized
 std::function< void( Block * ) > pre = [ & ]( Block * b ) {
  if( bconf ) {
   bconf->apply( b );
   bconf = nullptr;
   }
  };

 const auto t0 = std::chrono::steady_clock::now();
 Block * block = Block::new_Block( group , nullptr , &pre );
 delete bconf;  // not used if the Block could not be built
 const auto t1 = std::chrono::steady_clock::now();

 auto * mssb = dynamic_cast< MultiStageStochasticBlock * >( block );
 if( ! mssb ) {
  std::cerr << "Error: 'Block_0' is not a MultiStageStochasticBlock"
            << std::endl;
  delete block;
  return( 1 );
  }

 std::cout << "total Block construction = "
           << std::chrono::duration< double >( t1 - t0 ).count() << "s"
           << std::endl;

 // Model-build phase: generate_abstract_variables/constraints on each inner
 // sub-Block. Unlike construction (de-serialization), this is CPU-bound and
 // does NOT touch netCDF, so it is the candidate for a real parallel speedup.
 // -g N > 1 runs the per-sub-Block model build on N threads.
 using Index = Block::Index;
 const Index L = mssb->get_number_sub_blocks();

 auto gen_one = [ & ]( Index l ) {
  Block * s = mssb->get_sub_Block( l );
  s->generate_abstract_variables();
  s->generate_abstract_constraints();
  };

 const auto g0 = std::chrono::steady_clock::now();
 if( g_thr <= 1 )
  for( Index l = 0 ; l < L ; ++l )
   gen_one( l );
 else {
  std::exception_ptr err;
  std::mutex mx;
  std::vector< std::thread > pool;
  for( int t = 0 ; t < g_thr ; ++t )
   pool.emplace_back( [ & , t ]() {
    try {
     for( Index l = static_cast< Index >( t ) ; l < L ;
          l += static_cast< Index >( g_thr ) )
      gen_one( l );
     }
    catch( ... ) {
     std::lock_guard< std::mutex > lk( mx );
     if( ! err ) err = std::current_exception();
     }
    } );
  for( auto & th : pool )
   th.join();
  if( err )
   std::rethrow_exception( err );
  }
 const auto g1 = std::chrono::steady_clock::now();
 std::cout << "[gen_abstract] L=" << L << " threads="
           << ( g_thr > 1 ? g_thr : 1 ) << " time="
           << std::chrono::duration< double >( g1 - g0 ).count() << "s"
           << std::endl;

 delete block;
 return( 0 );
 }

/*--------------------------------------------------------------------------*/
/*-------------------- End File par_build_test.cpp -------------------------*/
/*--------------------------------------------------------------------------*/
