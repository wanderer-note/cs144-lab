#include "random.hh"
#include "sender_test_harness.hh"

#include <cstdlib>
#include <exception>
#include <iostream>
#include <string>

using namespace std;

int main()
{
  try {
    auto rd = get_random_engine();

    {
      TCPConfig cfg;
      const Wrap32 isn( rd() );
      cfg.isn = isn;
      cfg.rt_timeout = 1000; // 1 second RTO

      TCPSenderTestHarness test { "Duplicate ACK should NOT reset consecutive retransmissions", cfg };
      
      // Send SYN
      test.execute( Push {} );
      test.execute( ExpectMessage {}.with_syn( true ).with_payload_size( 0 ).with_seqno( isn ) );
      test.execute( ExpectNoSegment {} );
      test.execute( ExpectConsecutiveRetransmissions { 0 } );
      
      // Receive ACK for SYN
      test.execute( AckReceived { Wrap32 { isn + 1 } } );
      test.execute( ExpectConsecutiveRetransmissions { 0 } );
      
      // Send data
      test.execute( Push { "abcd" } );
      test.execute( ExpectMessage {}.with_no_flags().with_data( "abcd" ).with_seqno( isn + 1 ) );
      test.execute( ExpectNoSegment {} );
      
      // restransmission
      test.execute( Tick { 1000 } );
      test.execute( ExpectMessage {}.with_no_flags().with_data( "abcd" ).with_seqno( isn + 1 ) );
      test.execute( ExpectConsecutiveRetransmissions { 1 } );
      
      // receive a duplicate ACK
      test.execute( AckReceived { Wrap32 { isn + 1 } }.without_push() );
      
      // consecutive_retransmissions should still be 1 
      // because the ACK didn't acknowledge any NEW data
      test.execute( ExpectConsecutiveRetransmissions { 1 } );
      
      test.execute( HasError { false } );
    }
    
    {
      TCPConfig cfg;
      const Wrap32 isn( rd() );
      cfg.isn = isn;
      cfg.rt_timeout = 1000;

      TCPSenderTestHarness test { "Old/duplicate ACK should NOT reset RTO back to initial value", cfg };
      
      test.execute( Push {} );
      test.execute( ExpectMessage {}.with_syn( true ).with_payload_size( 0 ).with_seqno( isn ) );
      
      // ACK the SYN
      test.execute( AckReceived { Wrap32 { isn + 1 } } );
      
      // send data
      test.execute( Push { "abcd" } );
      test.execute( ExpectMessage {}.with_no_flags().with_data( "abcd" ).with_seqno( isn + 1 ) );
      
      // timeout and retransmit (RTO doubles to 2000ms, consecutive_retx = 1)
      test.execute( Tick { 1000 } );
      test.execute( ExpectMessage {}.with_no_flags().with_data( "abcd" ) );
      test.execute( ExpectConsecutiveRetransmissions { 1 } );
      
      // send duplicate ACK 
      test.execute( AckReceived { Wrap32 { isn + 1 } }.without_push() );
      test.execute( ExpectConsecutiveRetransmissions { 1 } );
      
      // If RTO was incorrectly reset to initial value (1000ms), we'd get a retransmission at 1000ms
      // but since RTO should still be 2000ms, we shouldn't get one yet
      test.execute( Tick { 1000 } );
      test.execute( ExpectNoSegment {} ); 
      
      // After another 1000ms (total 2000ms), now retransmit
      test.execute( Tick { 1000 } );
      test.execute( ExpectMessage {}.with_no_flags().with_data( "abcd" ) );
      test.execute( ExpectConsecutiveRetransmissions { 2 } );
      
      test.execute( HasError { false } );
    }

  } catch ( const exception& e ) {
    cerr << e.what() << "\n";
    return 1;
  }

  return EXIT_SUCCESS;
}
