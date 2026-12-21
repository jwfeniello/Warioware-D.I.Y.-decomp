#include "wwdiy/nitro_libs.h"

/* The kind of the next action (enum UnwindAction), ACTION_NONE without one. */
u8 GetUnwindAction(UnwindInfo *info) {
    u8 *action = info->action;

    return action ? (*action & 31) : ACTION_NONE;
}
