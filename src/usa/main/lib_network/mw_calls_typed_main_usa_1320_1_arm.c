/* GameSpy GP: creation of the presence client. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpInitialize main_0205d470_usa_typed
#define __GSIACResult target_021ccaf4
#define gpiInitialize target_0205e1f0
/* NAMES END */
#include "wwdiy/gamespy.h"

extern int __GSIACResult;
extern int gpiInitialize(GPIConnection **connection, int productId, int namespaceId,
                         int partnerId);

/* Needs a finished check that the game's services are available. */
int gpInitialize(GPIConnection **connection, int productId, int namespaceId,
                 int partnerId)
{
    if (__GSIACResult != GSIACAvailable)
        return GP_PARAMETER_ERROR;
    if (connection != 0)
        return gpiInitialize(connection, productId, namespaceId, partnerId);
    return GP_PARAMETER_ERROR;
}
