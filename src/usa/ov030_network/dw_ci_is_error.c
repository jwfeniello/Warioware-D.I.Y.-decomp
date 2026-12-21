#include "wwdiy/dwc_core.h"

extern DwcError gDwcError;

int DWCi_IsError()
{
  return gDwcError.error != 0;
}
