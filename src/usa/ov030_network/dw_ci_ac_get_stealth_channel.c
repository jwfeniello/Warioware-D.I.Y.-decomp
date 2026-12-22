#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/ov030_network.h"


/* The index-th channel (from 0) with a nameless access point, or -1. */
signed char DWCi_AC_GetStealthChannel(unsigned char index)
{
  AcSearchWork *search;
  unsigned int channel;
  unsigned char found;

  search = DWCi_AC_GetMemPtr(AC_MEM_SEARCH);
  if (search->stealthChannels == 0) {
    return -1;
  }
  channel = 0;
  found = '\0';
  do {
    if (((unsigned int)search->stealthChannels & 1 << channel) != 0) {
      if (found == index) {
        return (signed char)channel;
      }
      found = found + '\x01';
    }
    channel = channel + 1 & 0xff;
  } while (channel < 0xd);
  return -1;
}
