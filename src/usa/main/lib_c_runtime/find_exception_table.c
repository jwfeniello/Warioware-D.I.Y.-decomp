#include "wwdiy/nitro_libs.h"

extern ExceptionTableEntry target_020b6a28[];
extern ExceptionTableEntry gExceptionTableEnd[];

/* The exception table for this address. The main program has the only one. */
BOOL __FindExceptionTable(UnwindInfo *info) {
    info->table = target_020b6a28;
    info->tableEnd = gExceptionTableEnd;
    return TRUE;
}
