#include "wwdiy/dwc_move.h"

/* The retail copies of functions of this file: calls have to name them by address. */
#define DWCi_HEAPlFree__ target_022438d8
#define DWCi_LSTlErase_ target_02244208
void DWCi_HEAPlFree__(void *pointer);
void DWCi_LSTlErase_(void *node);

/* Frees the VRAM and the place of a text that is shown as sprites. */
void DWCi_FNTlDelete(UtilText *text)
{
    DWCi_OVRlFree(text->buffer);
    DWCi_QUElPushBack(gDwcUtilText->freeObjTexts, text);
}

/* In the V-blank: uploads a screen's text characters when they were changed.
 * `arg` is the screen's byte of TextWork.dirty. */
void DWCUtilText_UploadTask(UtilTask *task, void *arg)
{
    u8 *dirty = arg;
    TextWork *work;

    if (*dirty == 0)
        return;
    work = gDwcUtilText;
    if (dirty == &gDwcUtilText->dirty[0]) {
        DC_FlushRange(work->bgTexts[0].buffer, 0x6000);
        GX_LoadBG0Char(gDwcUtilText->bgTexts[0].buffer, 0, 0x6000);
    } else {
        DC_FlushRange(work->bgTexts[1].buffer, 0x3000);
        GXS_LoadBG0Char(gDwcUtilText->bgTexts[1].buffer, 0x3000, 0x3000);
    }
    *dirty = 0;
}

/* Ends a screen's BG0 text and clears its characters. */
void DWCi_FNTlDeleteBg(UtilText *text)
{
    DWCi_TSKlDeleteEx(TASKS_VBLANK, text->u.task);
    if (text == &gDwcUtilText->bgTexts[0]) {
        MIi_CpuClear16(0, G2_GetBG0CharPtr(), 0x6000);
    } else {
        MIi_CpuClear16(0, G2_GetBG0CharPtr(), 0x3000);
    }
    DWCi_HEAPlFree__(&text->buffer);
}

void DWCi_FNTlDrawCharEx(UtilText *text, int x, int y, int color, u16 character, int font)
{
    NNS_G2dCharCanvasDrawChar(text, gDwcUtilText->fonts[font], x, y, color, character);
}

/* Shows a text as sprites at x, y, in palette 15. */
void DWCi_FNTlDisp(UtilText *text, int x, int y, UtilCell *cell, int priority)
{
    OamAttr *oam;

    oam = DWCi_CELLlGetObj(cell, 0);
    DWCi_CELLlSetEffect(cell, -1, 0, 0);
    DWCi_CELLlSetPalette(cell, -1, 0, 15);
    DWCi_CELLlSetPriority(cell, -1, priority);
    NNS_G2dArrangeOBJ1D(oam, text->u.obj.width, text->u.obj.height, x, y, 0, text->u.obj.charName, 2);
}

void DWCi_InputCoord(u16 x, u16 y, UtilPoint *point)
{
    *(volatile u16 *)&point->x = x;
    *(volatile u16 *)&point->y = y;
}

void DWCi_InputRect(int left, int top, int right, int bottom, UtilRect *rect)
{
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

void DWCi_Coord2Rect(const UtilPoint *position, const UtilPoint *size, UtilRect *rect)
{
    rect->left = position->x;
    rect->top = position->y;
    rect->right = position->x + size->x;
    rect->bottom = position->y + size->y;
}

/* The utility's heap: the 256 KB its caller gives it. */
void DWCi_HEAPlInit(void *memory)
{
    MI_CpuFill8(memory, 0, 0x40000);
    gDwcUtilHeap = NNS_FndCreateExpHeapEx(memory, 0x40000, 0);
    if (gDwcUtilHeap == 0)
        OS_Terminate();
}

/* Memory for the utility, filled with 0. */
void *DWCi_HEAPlAllocEx(int size, int align)
{
    void *block;

    block = DWCi_HEAPlAlloc(size, align);
    MI_CpuFill8(block, 0, size);
    return block;
}

/* Frees the block that `pointer` points at and clears the pointer. (With no
 * block the V-blank interrupt stays off.) */
void DWCi_HEAPlFree_(void *pointer)
{
    int interrupts;

    interrupts = OS_DisableIrqMask(1);
    if (*(void **)pointer != 0) {
        NNS_FndFreeToExpHeap(gDwcUtilHeap, *(void **)pointer);
        OS_EnableIrqMask(interrupts);
        *(void **)pointer = 0;
    }
}

void DWCi_HEAPlFree2(void *block)
{
    int interrupts;

    interrupts = OS_DisableIrqMask(1);
    if (block != 0) {
        NNS_FndFreeToExpHeap(gDwcUtilHeap, block);
        OS_EnableIrqMask(interrupts);
    }
}

/* Ends the pen's sampling and the utility's input. */
void DWCi_IPTlEnd(void)
{
    do {
        TP_RequestAutoSamplingStopAsync();
        TP_WaitBusy(4);
    } while (TP_CheckError(4) != 0);
    DWCi_HEAPlFree__(&gDwcUtilInputWork);
}

/* Once per frame: the keys, then the pen. */
void DWCi_IPTlRead(void)
{
    input_readKey();
    input_readTouch();
}

/* Takes a node out of its list. */
void DWCi_LSTlErase(void *item)
{
    UtilNode *node = item;
    int interrupts;

    interrupts = OS_DisableIrqMask(1);
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->next = 0;
    node->prev = 0;
    OS_EnableIrqMask(interrupts);
}

/* In the V-blank: uploads both screens' sprites. */
void obj_taskTransfer(UtilTask *task, void *arg)
{
    DC_FlushRange(gDwcUtilOam, 0x800);
    GX_LoadOAM(gDwcUtilOam->oam[0], 0, 0x400);
    GXS_LoadOAM(gDwcUtilOam->oam[1], 0, 0x400);
}

OamAttr *DWCi_OBJlGetOam(int screen, int index)
{
    return &gDwcUtilOam->oam[screen][index];
}

/* The length of a text of at most `size` characters. */
int DWCi_STRlNLen(const u8 *text, int size)
{
    int i;

    for (i = 0; i < size; ++i) {
        if (text[i] == 0)
            break;
    }
    return i;
}

/* Widens a text into `dest`, which has room for `size` characters with the
 * end. Returns its length. */
int DWCi_STRlConvertStringAsciiToUnicode(u16 *dest, const u8 *text, int size)
{
    int i;

    for (i = 0; i < size - 1; i++) {
        if (text[i] == 0)
            break;
        dest[i] = text[i];
    }
    dest[i] = 0;
    return i;
}

/* Clears all video memory: the graphics banks, the palettes and the sprites
 * of both screens. */
void DWCi_ClearVramBanks(void)
{
    GX_SetBankForLCDC(0x1F3);
    MIi_CpuClearFast(0, (void *)0x06800000, 0x40000);
    MIi_CpuClearFast(0, (void *)0x06880000, 0x24000);
    GX_DisableBankForLCDC();
    MIi_CpuClearFast(0x200, (void *)0x07000000, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000000, 0x400);
    MIi_CpuClearFast(0x200, (void *)0x07000400, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000400, 0x400);
}

void DWCi_TSKlChangeFunc(UtilTask *task, UtilTaskFunc func)
{
    task->func = func;
}

/* Takes a task out of its list and back among the free ones. */
void task_deleteTcb(int list, UtilTask *task)
{
    if (task->freeArg != 0)
        DWCi_HEAPlFree__(&task->arg);
    DWCi_LSTlErase_(task);
    DWCi_QUElPushBack(gDwcUtilTasks[list].freeTasks, task);
}

/* Lets a task list run or stand still. */
void DWCi_TSKlOperate(int list, int active)
{
    gDwcUtilTasks[list].active = active;
}

/* Puts `value` into the bits `mask << shift`; returns 0 when it is too big. */
int DWCi_Acc_SetMaskBits(u32 *bits, u32 value, int shift, u32 mask)
{
    if ((value & ~mask) != 0)
        return 0;
    *bits = (*bits & ~(mask << shift)) | (value << shift);
    return 1;
}
