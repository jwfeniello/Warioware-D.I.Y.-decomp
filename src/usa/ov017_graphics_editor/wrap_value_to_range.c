typedef unsigned int u32;

/* Brings *value into low..high by adding or subtracting the range length
 * (high - low + 1) until it fits. */
void  WrapValueToRange(int *value, int low, int high)
{
  int length;

  length = high - low + 1;
  while ( *value > high )
    *value -= length;
  while ( *value < low )
    *value += length;
}
