#include <stdio.h>

#include "CircularBuffer.h"

uint8_t readBuffer[65536];
uint8_t writeBuffer[65536];
char displayBuffer[65536];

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
  char *displayBufferPtr;
  CircularBuffer *circlePtr;

  circlePtr = new CircularBuffer(8000,true,true);

  readBufferPtr = readBuffer;
  displayBufferPtr = displayBuffer;

  for (i = 0; i < 8192; i++)
  {
    writeBuffer[i] = i;
  } // for

  circlePtr->writeData(writeBuffer,5);
  circlePtr->readData(&readBufferPtr,64,0);

  circlePtr->displayInternalInformation(&displayBufferPtr);
  printf("%s",displayBuffer);

  while (true)
  {
    i++;
  } // while

  delete circlePtr;

  return (0);
  
} // main

