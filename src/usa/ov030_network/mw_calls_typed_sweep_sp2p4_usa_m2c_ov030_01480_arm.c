/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_QUElPushBack ov030_022428b0_usa_m2c_sweep_sp2p4_natural
#define DWCi_EFFlCheck ov030_022429bc_usa_m2c_sweep_sp2p4_natural
#define DWCi_FNTlDeleteBgLcd ov030_0224312c_usa_m2c_sweep_sp2p4_natural
#define gDwcUtilFades target_022557e0
#define OS_DisableIrqMask target_0209284c
#define FX_ModS32 target_0208f824
#define OS_Terminate target_02094ec0
#define OS_EnableIrqMask target_0209281c
#define DWCi_FNTlDeleteBg target_022430c8
#define gDwcUtilText target_022557e4
/* NAMES END */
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
