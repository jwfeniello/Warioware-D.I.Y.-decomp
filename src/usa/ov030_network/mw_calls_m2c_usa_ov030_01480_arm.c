/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_QUElForm ov030_02242820_usa_m2c
#define effect_taskWait ov030_02242c38_usa_m2c
#define DWCi_EFFlEnd ov030_022429a8_usa_m2c
#define DWCi_HEAPlEnd ov030_02243844_usa_m2c
#define DWCi_HEAPlAlloc ov030_02243868_usa_m2c
#define gDwcUtilHeap target_022557e8
#define DWCi_HEAPlAllocEx target_022438b4
#define DWCi_EFFlWait target_02242be0
#define DWCi_TSKlDelete target_02244c28
#define DWCi_HEAPlFree_ target_022438d8
#define gDwcUtilFades target_022557e0
#define NNS_FndDestroyExpHeap target_02087ebc
#define OS_DisableIrqMask target_0209284c
#define NNS_FndAllocFromExpHeapEx target_02087ec8
#define OS_Terminate target_02094ec0
#define OS_EnableIrqMask target_0209281c
/* NAMES END */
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
