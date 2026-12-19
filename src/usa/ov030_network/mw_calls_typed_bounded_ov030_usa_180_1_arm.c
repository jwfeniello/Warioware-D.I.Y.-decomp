/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_TSKlForm ov030_02244b80_usa_typed_bounded
#define task_formTask target_02244b94
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Adds a task that keeps its argument when it ends. */
UtilTask *DWCi_TSKlForm(int list, UtilTaskFunc func, void *arg, int priority)
{
    return task_formTask(list, func, arg, priority, 0);
}
