#include "wwdiy/dwc_move.h"

/* The two task lists, with all their tasks free and nothing to run. */
extern "C" void DWCi_TSKlInit()
{
    gDwcUtilTasks = (UtilTaskPool *)DWCi_HEAPlAllocEx(2 * sizeof(UtilTaskPool), 4);
    for (int i = 0; i < 2; i++) {
        gDwcUtilTasks[i].capacity = gDwcUtilTaskCapacity[i];
        gDwcUtilTasks[i].tasks = (UtilTask *)DWCi_HEAPlAllocEx(gDwcUtilTaskCapacity[i] * sizeof(UtilTask), 4);
        gDwcUtilTasks[i].freeTasks =
            DWCi_QUElFormEx(gDwcUtilTaskCapacity[i], gDwcUtilTasks[i].tasks, sizeof(UtilTask));
        gDwcUtilTasks[i].deleted = DWCi_QUElForm(gDwcUtilTaskCapacity[i]);
        gDwcUtilTasks[i].list = DWCi_LSTlForm();
        gDwcUtilTasks[i].first.priority = 0;
        gDwcUtilTasks[i].last.priority = 255;
        DWCi_LSTlPushFront(gDwcUtilTasks[i].list, &gDwcUtilTasks[i].first);
        DWCi_LSTlPushBack(gDwcUtilTasks[i].list, &gDwcUtilTasks[i].last);
        gDwcUtilTasks[i].active = 1;
    }
}
