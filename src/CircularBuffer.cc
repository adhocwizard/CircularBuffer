#include <stdio.h>
#include <string.h>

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

  if ((bufferSizeInBytes % 2) != 0)
  {
    // Force an even number of bytes.
    bufferSizeInBytes++;
  } // if

  if (bufferSizeInBytes > MAXIMUM_BUFFER_SIZE_IN_BYTES)
  {
    // keep it sane.
    bufferSizeInBytes = MAXIMUM_BUFFER_SIZE_IN_BYTES;
  } // if

  // Save for later.
  this->bufferSizeInBytes = bufferSizeInBytes;

  // Allocate storage.
  bufferPtr = new uint8_t [bufferSizeInBytes];

  // Set to an empty state.
  writerIndex = 0;
  readerIndex = 0;
  availableSpace = bufferSizeInBytes;
  bytesStored = 0;
 
  // Initial values.
  bytesDiscarded = 0;
  bytesAdded = 0;
 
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
  uint32_t bytesToTop;
  uint32_t remainingBytes;

  // Acquire the lock.
  pthread_mutex_lock(&lock);

  if (availableSpace < byteCount)
  {
    // Indicate this in the statistic.
    bytesDiscarded += (byteCount - availableSpace);

    // Discard some of the data.
    byteCount = availableSpace;
  } // if

  // Compute the amount of space before wraparound.
  bytesToTop = bufferSizeInBytes - readerIndex;

  if (writerIndex <=  readerIndex)
  {
    memcpy(this->bufferPtr+writerIndex,bufferPtr,byteCount);
  } // if
  else
  {
    if (byteCount <= bytesToTop)
    {
      // Everything fits, so just copy the bytes.
      memcpy(this->bufferPtr+writerIndex,bufferPtr,byteCount);
    } // if
    else
    {
      // Compute the bytes that wrap around.
      remainingBytes = bufferSizeInBytes - bytesToTop;

      // Copy the first portion to the end of the buffer..
      memcpy(&bufferPtr,this->bufferPtr+readerIndex,bytesToTop);

      // Copy the remaining portion at the beginning.
      memcpy(&bufferPtr,this->bufferPtr,remainingBytes);
    } // else`
  } // else

  // Update.
  writerIndex = (writerIndex + byteCount) % bufferSizeInBytes;
  availableSpace -= byteCount;
  bytesStored += byteCount;

  // Release the lock.
  pthread_mutex_unlock(&lock);
 
  return (byteCount);
  
} // writeData

/*************************************************************************

  Name: readData
  
  Purpose: The purpose of this function is to tranafer the number of
  specified bytes from the circular buffer.
    
  Calling Sequence: count = readData(bufferPtrPtr,byteCount,fillByte)
  
  Inputs:

    bufferPtrPtr - A pointer to a pointer to the input buffer.
    
    byteCount - The number of bytes to read.

    fillByte - The value to fill the remainender of the supplied caller
    buffer, if the byteCount is greater than the bytes written into the
    circular buffer.
      
  Outputs:

    count - The number of bytes read.
  
*************************************************************************/
uint32_t CircularBuffer::readData(
  uint8_t **bufferPtrPtr,
  uint32_t byteCount,
  uint8_t fillByte)
{
  uint32_t bytesToTop;
  uint32_t remainingBytes;
  uint32_t bytesToAdd;

  // Acquire the lock.
  pthread_mutex_lock(&lock);

  // Clear.
  bytesToAdd = 0;

  if (bytesStored < byteCount)
  {
    // Indicate this in the statistic.
    bytesAdded += (byteCount - bytesStored);

    // This is needed for error handling.
    bytesToAdd = byteCount - bytesStored;

    // Discard some of the data.
    byteCount = bytesStored;
  } // if

  bytesToTop = bufferSizeInBytes - byteCount;

  if (readerIndex < writerIndex)
  {
    // There is no wraparound, so just copy the bytes.
    memcpy(*bufferPtrPtr,this->bufferPtr+readerIndex,byteCount);
  } // if
  else
  {
    if (byteCount <= bytesToTop)
    {
      // Everything fits, so just copy the bytes.
      memcpy(*bufferPtrPtr,this->bufferPtr+readerIndex,byteCount);
    } // if
    else
    {
      // Compute the bytes that wrap around.
      remainingBytes = bufferSizeInBytes - bytesToTop;

      // Copy the first portion to the end of the buffer..
      memcpy(*bufferPtrPtr+writerIndex,this->bufferPtr,bytesToTop);

      // Copy the remaining portion at the beginning.
      memcpy(*bufferPtrPtr,this->bufferPtr,remainingBytes);
    } // else`
  } // else

  if (bytesToAdd > 0)
  {
    // Fill with something sane.
    memset((void *)(*bufferPtrPtr+byteCount),fillByte,bytesToAdd);
  } // if

  // Update.
  readerIndex = (readerIndex + byteCount) % bufferSizeInBytes;
  availableSpace += byteCount;
  bytesStored -= byteCount;

  // Release the lock.
  pthread_mutex_unlock(&lock);
 
  return (byteCount + bytesAdded);
  
} // readData

