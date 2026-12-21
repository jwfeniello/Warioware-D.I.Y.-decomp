#include "wwdiy/dwc_move.h"

/* A ring for `count` items, empty. */
UtilStack *DWCi_QUElForm(int count)
{
    UtilStack *stack;

    stack = DWCi_HEAPlAllocEx((count + 1) * 4 + 8, 4);
    stack->capacity = count + 1;
    stack->head = 0;
    stack->tail = 0;
    return stack;
}

/* Counts the frames of DWCi_EFFlWait. */
void effect_taskWait(UtilTask *task, void *arg)
{
    UtilFade *fade = arg;

    fade->frame++;
    if (fade->frame < fade->length) {
        return;
    }
    fade->active = 0;
    DWCi_TSKlDelete(TASKS_VBLANK, task);
}

void DWCi_EFFlEnd(void)
{
    DWCi_HEAPlFree_(&gDwcUtilFades);
}

void DWCi_HEAPlEnd(void)
{
    NNS_FndDestroyExpHeap(gDwcUtilHeap);
    gDwcUtilHeap = 0;
}

/* Memory for the utility; stops the DS when there is none left. */
void *DWCi_HEAPlAlloc(int size, int align)
{
    void *block;
    int interrupts;

    interrupts = OS_DisableIrqMask(1);
    block = NNS_FndAllocFromExpHeapEx(gDwcUtilHeap, size, align);
    if (block == 0) {
        OS_Terminate();
    }
    OS_EnableIrqMask(interrupts);
    return block;
}
