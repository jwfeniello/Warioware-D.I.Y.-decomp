/* GameSpy common: whether the task core still runs. */
#include "wwdiy/gamespy.h"

GSCore *gsiGetStaticCore(void);

/* Returns a GSCoreState. */
int gsCoreIsShutdown(void)
{
    GSCore *core = gsiGetStaticCore();

    if (core->isShuttingDown != 0)
        return GSCore_SHUTDOWN_PENDING;
    if (core->refCount == 0)
        return GSCore_SHUTDOWN_COMPLETE;
    return GSCore_IN_USE;
}
