/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsFatalWifiError ov005_02200328_usa_ghidra
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Whether an error of the Wi-Fi worker (enum TransferErrorState) can only be
 * ended by turning the system off. */
int IsFatalWifiError(int errorState)
{
  if (errorState == TRANSFER_ERROR_FATAL) {
    return 1;
  }
  return (unsigned int)(errorState == TRANSFER_ERROR_LOCAL_FATAL);
}
