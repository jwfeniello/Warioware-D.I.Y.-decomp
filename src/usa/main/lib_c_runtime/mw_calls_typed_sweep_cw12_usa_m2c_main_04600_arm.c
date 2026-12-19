/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __FindExceptionTable main_020b6768_usa_m2c_sweep_cw12_natural
#define gExceptionTableEnd target_020b6f98
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern ExceptionTableEntry target_020b6a28[];
extern ExceptionTableEntry gExceptionTableEnd[];

/* The exception table for this address. The main program has the only one. */
BOOL __FindExceptionTable(UnwindInfo *info) {
    info->table = target_020b6a28;
    info->tableEnd = gExceptionTableEnd;
    return TRUE;
}
