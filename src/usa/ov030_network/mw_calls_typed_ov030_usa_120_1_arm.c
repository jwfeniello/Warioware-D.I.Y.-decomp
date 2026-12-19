/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_IsError ov030_02215b50_usa_typed
#define gDwcError target_02252840
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern DwcError gDwcError;

int DWCi_IsError()
{
  return gDwcError.error != 0;
}
