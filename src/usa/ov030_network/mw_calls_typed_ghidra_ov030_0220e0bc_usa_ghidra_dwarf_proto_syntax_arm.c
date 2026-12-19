/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_AC_GetStealthChannel ov030_0220e0bc_usa_ghidra_dwarf_proto_syntax
#define DWCi_AC_GetMemPtr target_0220c9b8_a1
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern void *DWCi_AC_GetMemPtr(u32);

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
