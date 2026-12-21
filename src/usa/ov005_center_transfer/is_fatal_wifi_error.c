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
