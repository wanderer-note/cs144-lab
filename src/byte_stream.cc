#include "byte_stream.hh"
#include "debug.hh"
#include <cstdint>
#include <cstdio>

using namespace std;
/*
cmake --build build --target tidy    # 代码规范检查
cmake --build build --target format  # 自动格式化
*/
ByteStream::ByteStream( uint64_t capacity )
  : capacity_( capacity ), bytes_total( 0 ), bytes_outChan( 0 ), status( false ), _buffer()
{}

// Push data to stream, but only as much as available capacity allows.
void Writer::push( string data )
{
  // Your code here (and in each method below)
   //debug( "Writer::push({}) not yet implemented", data );
   uint64_t avail = available_capacity();
   if (avail == 0) {
       return;
   }

   uint64_t actual = (data.size() <= avail) ? data.size() : avail;
   _buffer.append(data.substr(0, actual));
   bytes_total += actual;  

}

// Signal that the stream has reached its ending. Nothing more will be written.
void Writer::close()
{
  // debug( "Writer::close() not yet implemented" );
  status = true;
}

// Has the stream been closed?
bool Writer::is_closed() const
{
  // debug( "Writer::is_closed() not yet implemented" );
  return status;
}

// How many bytes can be pushed to the stream right now?
uint64_t Writer::available_capacity() const
{
  // debug( "Writer::available_capacity() not yet implemented" );
  return capacity_ - _buffer.size();
}

// Total number of bytes cumulatively pushed to the stream
uint64_t Writer::bytes_pushed() const
{
  // debug( "Writer::bytes_pushed() not yet implemented" );
  return bytes_total;
}

// Peek at the next bytes in the buffer -- ideally as many as possible.
// It's not required to return a string_view of the *whole* buffer, but
// if the peeked string_view is only one byte at a time, it will probably force
// the caller to do a lot of extra work.
string_view Reader::peek() const
{
  // debug( "Reader::peek() not yet implemented" );
  return _buffer;
}

// Remove `len` bytes from the buffer.
void Reader::pop( uint64_t len )
{
  // debug( "Reader::pop({}) not yet implemented", len );
  if ( is_finished() ) {
    return;
  }

  _buffer.erase( 0, len );
  bytes_outChan += len;
}

// Is the stream finished (closed and fully popped)?
bool Reader::is_finished() const
{
  // debug( "Reader::is_finished() not yet implemented" );
  return _buffer.empty() && status;
}

// Number of bytes currently buffered (pushed and not popped)
uint64_t Reader::bytes_buffered() const
{
  // debug( "Reader::bytes_buffered() not yet implemented" );
  return _buffer.size();
}

// Total number of bytes cumulatively popped from stream
uint64_t Reader::bytes_popped() const
{
  // debug( "Reader::bytes_popped() not yet implemented" );
  return bytes_outChan;
}
