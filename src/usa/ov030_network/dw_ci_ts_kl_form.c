#include "wwdiy/dwc_move.h"

/* Adds a task that keeps its argument when it ends. */
UtilTask *DWCi_TSKlForm(int list, UtilTaskFunc func, void *arg, int priority)
{
    return task_formTask(list, func, arg, priority, 0);
}
