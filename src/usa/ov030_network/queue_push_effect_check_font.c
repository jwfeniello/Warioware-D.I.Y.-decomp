#include "wwdiy/dwc_move.h"

/* Puts an item back into its ring; stops the DS when the ring is full. */
void DWCi_QUElPushBack(UtilStack *stack, void *item)
{
    int interrupts;
    int next;

    interrupts = OS_DisableIrqMask(1);
    next = FX_ModS32(stack->tail + 1, stack->capacity);
    if (next == stack->head) {
        OS_Terminate();
    }
    stack->items[stack->tail] = item;
    stack->tail = next;
    OS_EnableIrqMask(interrupts);
}

/* Whether a screen's fade is running (1: the sub screen). */
u8 DWCi_EFFlCheck(int screen)
{
    UtilFade *fade;

    if (screen == 1) {
        fade = gDwcUtilFades;
    } else {
        fade = gDwcUtilFades + 1;
    }
    return fade->active;
}

/* Ends the text drawn into a screen's BG0. */
void DWCi_FNTlDeleteBgLcd(int screen)
{
    DWCi_FNTlDeleteBg(&gDwcUtilText->bgTexts[screen]);
}
