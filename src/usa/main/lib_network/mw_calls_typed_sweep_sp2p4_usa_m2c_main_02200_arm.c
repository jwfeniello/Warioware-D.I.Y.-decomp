/* GameSpy common: whether the task core still runs. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsCoreIsShutdown main_020519b0_usa_m2c_sweep_sp2p4_natural
#define gsiGetStaticCore target_02051608
/* NAMES END */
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
