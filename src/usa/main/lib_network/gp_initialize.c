/* GameSpy GP: creation of the presence client. */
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
