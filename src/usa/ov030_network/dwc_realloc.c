#include "wwdiy/dwc_core.h"

extern void * DWC_ReallocEx();

/* DWC_ReallocEx with the usual alignment of 32. */
int DWC_Realloc(int name, void *memory, int oldSize, int newSize)
{
  return (int)DWC_ReallocEx(name, memory, oldSize, newSize, 32);
}
