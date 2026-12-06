#include <stdio.h>

#include "CircularBuffer.h"

/*************************************************************************

  Name: CircularBuffer
  
  Purpose: The purpose of this function is to serves as a constructer
  of an CircularBuffer instance.
  
  Calling Sequence: CircularBuffer(bufferSizeInBytes,)
  
  Inputs:

    bufferSizeInBytes - The size of the buffer.

  Outputs:
  
    None.
  
*************************************************************************/
CircularBuffer::CircularBuffer(uint32_t bufferSizeInBytes)
{

  // Force an even number of bytes.
  bufferSizeInBytes = bufferSizeInBytes % 2;

  if (bufferSizeInBytes > MAXIMUM_BUFFER_SIZE_IN_BYTES)
  {
    // keep it sane.
    bufferSizeInBytes = MAXIMUM_BUFFER_SIZE_IN_BYTES;
  } // if

  // Allocate storage.
  bufferPtr = new uint8_t [bufferSizeInBytes];

  // Set to an empty state.
  writerIndex = bufferSizeInBytes - 1;
  readerIndex = bufferSizeInBytes - 1;
  
  pthread_mutex_init(&lock,0);

} // CircularBuffer

/*************************************************************************

  Name: ~CircularBuffer
  
  Purpose: The purpose of this function is to serve as a destructer
  of an CircularBuffer instance.
  
  Calling Sequence: ~CircularBuffer()
  
  Inputs:

    None.
      
  Outputs:
  
    None.
  
*************************************************************************/
CircularBuffer::~CircularBuffer(void)
{

  //_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
  // Free storage for the vectors.
  //_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
  if (bufferPtr != NULL)
  {
    delete [] bufferPtr;
  } // if

  // Destroy lock.
  pthread_mutex_destroy(&lock);

} // ~CircularBuffer

/*************************************************************************

  Name: writeData
  
  Purpose: The purpose of this function is to write the number of
  specified bytes to the circular buffer.
    
  Calling Sequence: count = writeData(bufferPtr,byteCount)
  
  Inputs:

    bufferPtr - A pointer to the input buffer.
    
    byteCount - The number of bytes to write.
      
  Outputs:

    count - The number of bytes written.
  
*************************************************************************/
uint32_t CircularBuffer::writeData(uint8_t *bufferPtr,uint32_t byteCount)
{
  uint32_t count;

  // Acquire the writer lock.
  pthread_mutex_lock(&lock);

  // Release the writer lock.
  pthread_mutex_unlock(&lock);
 
  return (count);
  
} // writeData

/*************************************************************************

  Name: readData
  
  Purpose: The purpose of this function is to tranafer the number of
  specified bytes from the circular buffer.
    
  Calling Sequence: count = readData(bufferPtrPtr,byteCount)
  
  Inputs:

    bufferPtrPtr - A pointer to a pointer to the input buffer.
    
    byteCount - The number of bytes to read.
      
  Outputs:

    count - The number of bytes read.
  
*************************************************************************/
uint32_t CircularBuffer::readData(uint8_t **bufferPtrPtr,uint32_t byteCount)
{
  uint32_t count;
  
  // Acquire the writer lock.
  pthread_mutex_lock(&lock);

  // Release the writer lock.
  pthread_mutex_unlock(&lock);
 
  return (count);
  
} // readData

