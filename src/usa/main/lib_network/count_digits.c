/* SSL: big numbers, arrays of 16-bit digits, the lowest first. */
#include "wwdiy/net_stack.h"

/* Number of digits without the zeros at the top. */
int count_digits(u16 *number, int size)
{
  while ( size != 0 && number[size - 1] == 0 )
    --size;
  return size;
}
