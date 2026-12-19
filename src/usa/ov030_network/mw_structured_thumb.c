/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define aoss_aoss_IP_sta ov030_0222394c_usa_body
/* NAMES END */
#include "wwdiy/dwc_core.h"

/* AOSS: the next address in the same network, from 1 on again at its end. */
unsigned int aoss_aoss_IP_sta(int address, int mask)
{
  int network;
  int hostMask;
  unsigned int next;

  network = address & mask;
  hostMask = ~mask;
  next = ((address & hostMask) + 1) | network;
  if ( next >= (hostMask | (unsigned int)network) )
    return network | 1;
  return next;
}
