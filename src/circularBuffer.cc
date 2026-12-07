#include <stdio.h>

#include "CircularBuffer.h"

uint8_t readBuffer[65536];
uint8_t writeBuffer[65536];

/*************************************************************************

  Name: circularBuffer
  
  Purpose: The purpose of this program is to enable unit testing of the
  CircularBuffer class that I created.
  
  Calling Sequence: circularBuffer
  
  Inputs:

    None.    
  
  Outputs:
  
     None.

*************************************************************************/
int main(int argc, char **argv)
{
  uint32_t i;
  uint8_t *readBufferPtr;
  CircularBuffer *circlePtr;

  circlePtr = new CircularBuffer(8000);

  readBufferPtr = readBuffer;

  for (i = 0; i < 8192; i++)
  {
    writeBuffer[i] = i;
  } // for

//  circlePtr->writeData(writeBuffer,5);
//  circlePtr->readData(&readBufferPtr,5,64);

  while (true)
  {
    i++;
  } // while

  delete circlePtr;

  return (0);
  
} // main

