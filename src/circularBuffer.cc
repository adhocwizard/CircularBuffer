#include <stdio.h>

#include "CircularBuffer.h"

uint8_t readBuffer[65536];
uint8_t writeBuffer[65536];

/*************************************************************************

  Name: circularBuffer
  
  Purpose: The purpose of this program is to compute the position of
  an RF emitter, in 2 space, using the time difference of arrivial (TDOA)
  technique.  The position parameters have units of feet, and
  the time parameters have units of nanoseconds.
  
  Calling Sequence: locator [-f] < inputFile
  
  Inputs:
    
    An optional flag (the -f) which indicates that position parameters are
    in feet, otherwise, they are in units of meters.
       
    A text file with the following format:
      n
      x0 y0 t00
      x1 y1 t01
      x2 y2 t02
        .
	.
      xn-1 yn-1 t0n-1
      	     
      The tuples, [xi yi t0i]:i=0,1,2,...n-1 correspond to the locations
      of receivers, to the differences of time of arrival between the
      reference receiver, located at (x0,y0), and a receiver at location
      (xi,yi). Note that the receiver, located at (x0,y0) is designated
      as the reference receiver for which all time differences are computed.
      The tuple [xe ye] is the initial estimate of the position of the
      emitter.  The value n indicates the number of receivers that were
      used for the collection of measurements      
  
  Outputs:
  
     Printed output of the solution [x1 y1], which locates the RF emitter. 

*************************************************************************/
int main(int argc, char **argv)
{
  uint32_t i;
  uint8_t *readBufferPtr;
  CircularBuffer *circlePtr;

  circlePtr = new CircularBuffer(10);

  readBufferPtr = readBuffer;

  for (i = 0; i < 5; i++)
  {
    writeBuffer[i] = i;
  } // for

  circlePtr->writeData(writeBuffer,5);
  circlePtr->readData(&readBufferPtr,3,64);
  circlePtr->readData(&readBufferPtr,4,64);

  for (i = 0; i < 11; i++)
  {
    printf("%d\n",readBuffer[i]);
  } // for

  delete circlePtr;

  return (0);
  
} // main

