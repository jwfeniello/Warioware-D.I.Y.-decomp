/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Realloc ov030_02215c48_usa_typed_bounded
#define DWC_ReallocEx target_02215c5c
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern void * DWC_ReallocEx();

/* DWC_ReallocEx with the usual alignment of 32. */
int DWC_Realloc(int name, void *memory, int oldSize, int newSize)
{
  return (int)DWC_ReallocEx(name, memory, oldSize, newSize, 32);
}
