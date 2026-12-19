/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetUnwindAction main_020b4c00_usa_angr
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* The kind of the next action (enum UnwindAction), ACTION_NONE without one. */
u8 GetUnwindAction(UnwindInfo *info) {
    u8 *action = info->action;

    return action ? (*action & 31) : ACTION_NONE;
}
