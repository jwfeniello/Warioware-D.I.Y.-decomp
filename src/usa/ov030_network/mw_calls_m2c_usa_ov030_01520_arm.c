/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_IPTlCheckRelease ov030_02243d3c_usa_m2c
#define DWCi_IPTlCheckRepeat ov030_02243cfc_usa_m2c
#define DWCi_IPTlCheckTrigger ov030_02243cbc_usa_m2c
#define DWCi_TPlCheckTrigger ov030_02243e04_usa_m2c
#define DWCi_TPlCheck ov030_02243d7c_usa_m2c
#define DWCi_TPlCheckRepeat ov030_02243e8c_usa_m2c
#define DWCi_TPlCheckRelease ov030_02243f14_usa_m2c
#define DWCi_LSTlPushFront ov030_02244280_usa_m2c
#define DWCi_LSTlPushBack ov030_02244270_usa_m2c
#define interrupt_intrVBlank ov030_02244198_usa_m2c
#define DWCi_ClearVram ov030_02244710_usa_m2c
#define DWCi_RepairVram ov030_022447c4_usa_m2c
#define DWCi_ITRlIntr ov030_022440e8_usa_m2c
#define gDwcUtilSavedVramBanks target_02255814
#define gDwcUtilInput target_022557ec
#define DWCi_LSTlInsert target_02244240
#define GX_DisableBankForBG target_02090db0
#define GX_DisableBankForOBJ target_02090dc4
#define GX_DisableBankForSubBG target_02090e84
#define GX_DisableBankForSubOBJ target_02090e98
#define DWCi_ClearVramBanks target_022448b4
#define gDwcUtilSavedInterrupts target_02255804
#define DWCi_TSKlAct target_02244ad0
#define GX_DisableBankForBGExtPltt target_02090dd8
#define GX_DisableBankForOBJExtPltt target_02090dfc
#define GX_DisableBankForTex target_02090e20
#define GX_DisableBankForTexPltt target_02090e34
#define GX_DisableBankForClearImage target_02090e48
#define GX_DisableBankForSubBGExtPltt target_02090eac
#define GX_DisableBankForSubOBJExtPltt target_02090ed4
#define GX_DisableBankForARM7 target_02090e5c
#define GX_DisableBankForLCDC target_02090e70
#define GX_SetBankForARM7 target_0209090c
#define GX_SetBankForBG target_0208ff8c
#define GX_SetBankForOBJ target_0209021c
#define GX_SetBankForBGExtPltt target_0209036c
#define GX_SetBankForOBJExtPltt target_0209046c
#define GX_SetBankForTex target_02090518
#define GX_SetBankForTexPltt target_020906f0
#define GX_SetBankForClearImage target_020907d8
#define GX_SetBankForSubBG target_020909d8
#define GX_SetBankForSubOBJ target_02090a80
#define GX_SetBankForSubBGExtPltt target_02090af0
#define GX_SetBankForSubOBJExtPltt target_02090b70
#define GX_SetBankForLCDC target_020909b8
#define OS_SetIrqMask target_020927f0
#define OS_EnableIrqMask target_0209281c
#define OS_GetIrqFunction target_020926d4
#define OS_SetIrqFunction target_0209264c
#define OS_ResetRequestIrqMask target_0209287c
#define OS_EnableInterrupts target_02094b58
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* The retail copies of functions of this file: calls have to name them by address. */
#define interrupt_intrVBlank_ target_02244198
void interrupt_intrVBlank_(void);

extern s32 target_027e0000; /* OS_IRQTable, the start of the fast data memory */
#define OS_IRQ_CHECK (*(s32 *)((u8 *)&target_027e0000 + 0x3FF8)) /* the interrupts that came */

/* While the DS is closed no key and no touch counts. */
#define LID_IS_CLOSED() (((int)(*(u16 *)0x027FFFA8 & SHARED_KEYS_LID) >> 15) != 0)

/* Whether the pen is inside `rect`, for the checks below. */
#define RETURN_PEN_INSIDE(rect)                                  \
    if ((rect)->left > gDwcUtilInput.input->point.x) {           \
        return 0;                                                \
    }                                                            \
    if ((rect)->right < gDwcUtilInput.input->point.x) {          \
        return 0;                                                \
    }                                                            \
    if ((rect)->top > gDwcUtilInput.input->point.y) {            \
        return 0;                                                \
    }                                                            \
    if ((rect)->bottom >= gDwcUtilInput.input->point.y) {        \
        return 1;                                                \
    }                                                            \
    return 0

/* Whether all of `keys` were released, repeated or pressed in this frame. */
int DWCi_IPTlCheckRelease(int keys)
{
    if (LID_IS_CLOSED()) {
        return 0;
    }
    if (keys == (keys & gDwcUtilInput.input->released)) {
        return 1;
    }
    return 0;
}

int DWCi_IPTlCheckRepeat(int keys)
{
    if (LID_IS_CLOSED()) {
        return 0;
    }
    if (keys == (keys & gDwcUtilInput.input->repeated)) {
        return 1;
    }
    return 0;
}

int DWCi_IPTlCheckTrigger(int keys)
{
    if (LID_IS_CLOSED()) {
        return 0;
    }
    if (keys == (keys & gDwcUtilInput.input->pressed)) {
        return 1;
    }
    return 0;
}

/* Whether the pen touched `rect` in this frame, ... */
int DWCi_TPlCheckTrigger(const UtilRect *rect)
{
    if (LID_IS_CLOSED()) {
        return 0;
    }
    if (gDwcUtilInput.input->touchTrigger == 0) {
        return 0;
    }
    RETURN_PEN_INSIDE(rect);
}

/* ... is on it, ... */
int DWCi_TPlCheck(const UtilRect *rect)
{
    if (LID_IS_CLOSED()) {
        return 0;
    }
    if (gDwcUtilInput.input->touching == 0) {
        return 0;
    }
    RETURN_PEN_INSIDE(rect);
}

/* ... touched it or has been on it for a repetition's time, ... */
int DWCi_TPlCheckRepeat(const UtilRect *rect)
{
    if (LID_IS_CLOSED()) {
        return 0;
    }
    if (gDwcUtilInput.input->touchRepeat == 0) {
        return 0;
    }
    RETURN_PEN_INSIDE(rect);
}

/* ... or was lifted from it. */
int DWCi_TPlCheckRelease(const UtilRect *rect)
{
    if (LID_IS_CLOSED()) {
        return 0;
    }
    if (gDwcUtilInput.input->touchRelease == 0) {
        return 0;
    }
    RETURN_PEN_INSIDE(rect);
}

void DWCi_LSTlPushFront(UtilList *list, void *node)
{
    DWCi_LSTlInsert(list->head.next, node);
}

void DWCi_LSTlPushBack(UtilList *list, void *node)
{
    DWCi_LSTlInsert(&list->tail, node);
}

/* The utility's V-blank interrupt: runs the tasks that draw, and notes the
 * interrupt for those who wait for it. */
void interrupt_intrVBlank(void)
{
    DWCi_TSKlAct(TASKS_VBLANK);
    OS_IRQ_CHECK |= 1;
}

/* Remembers which VRAM banks the game uses for what, and clears them all. */
void DWCi_ClearVram(void)
{
    gDwcUtilSavedVramBanks.bg = GX_DisableBankForBG();
    gDwcUtilSavedVramBanks.obj = GX_DisableBankForOBJ();
    gDwcUtilSavedVramBanks.bgExtPltt = GX_DisableBankForBGExtPltt();
    gDwcUtilSavedVramBanks.objExtPltt = GX_DisableBankForOBJExtPltt();
    gDwcUtilSavedVramBanks.tex = GX_DisableBankForTex();
    gDwcUtilSavedVramBanks.texPltt = GX_DisableBankForTexPltt();
    gDwcUtilSavedVramBanks.clearImage = GX_DisableBankForClearImage();
    gDwcUtilSavedVramBanks.subBg = GX_DisableBankForSubBG();
    gDwcUtilSavedVramBanks.subObj = GX_DisableBankForSubOBJ();
    gDwcUtilSavedVramBanks.subBgExtPltt = GX_DisableBankForSubBGExtPltt();
    gDwcUtilSavedVramBanks.subObjExtPltt = GX_DisableBankForSubOBJExtPltt();
    gDwcUtilSavedVramBanks.arm7 = GX_DisableBankForARM7();
    gDwcUtilSavedVramBanks.lcdc = GX_DisableBankForLCDC();
    GX_SetBankForARM7(gDwcUtilSavedVramBanks.arm7);
    DWCi_ClearVramBanks();
}

/* Gives the VRAM banks back to the game, cleared, with all blending and the
 * backgrounds' positions at 0. */
void DWCi_RepairVram(void)
{
    GX_DisableBankForBG();
    GX_DisableBankForOBJ();
    GX_DisableBankForSubBG();
    GX_DisableBankForSubOBJ();
    DWCi_ClearVramBanks();
    GX_SetBankForBG(gDwcUtilSavedVramBanks.bg);
    GX_SetBankForOBJ(gDwcUtilSavedVramBanks.obj);
    GX_SetBankForBGExtPltt(gDwcUtilSavedVramBanks.bgExtPltt);
    GX_SetBankForOBJExtPltt(gDwcUtilSavedVramBanks.objExtPltt);
    GX_SetBankForTex(gDwcUtilSavedVramBanks.tex);
    GX_SetBankForTexPltt(gDwcUtilSavedVramBanks.texPltt);
    GX_SetBankForClearImage(gDwcUtilSavedVramBanks.clearImage);
    GX_SetBankForSubBG(gDwcUtilSavedVramBanks.subBg);
    GX_SetBankForSubOBJ(gDwcUtilSavedVramBanks.subObj);
    GX_SetBankForSubBGExtPltt(gDwcUtilSavedVramBanks.subBgExtPltt);
    GX_SetBankForSubOBJExtPltt(gDwcUtilSavedVramBanks.subObjExtPltt);
    GX_SetBankForLCDC(gDwcUtilSavedVramBanks.lcdc);
    /* Retail reaches these registers from the blend register. */
#define FROM_BLEND(type, offset) (*(type *)((u8 *)0x04000050 + (offset)))
#define FROM_SUB_SCROLL(offset) (*(s32 *)((u8 *)0x04001014 + (offset)))
    FROM_BLEND(s16, 0) = 0;         /* blending, main screen */
    FROM_BLEND(s16, 0x1000) = 0;    /* and sub screen */
    FROM_BLEND(s32, -0x40) = 0;     /* scroll positions of BG0-BG3 */
    FROM_BLEND(s32, -0x3C) = 0;
    FROM_BLEND(s32, -0x38) = 0;
    FROM_BLEND(s32, -0x34) = 0;
    FROM_BLEND(s32, 0xFC0) = 0;
    FROM_SUB_SCROLL(0) = 0;
    FROM_SUB_SCROLL(4) = 0;
    FROM_SUB_SCROLL(8) = 0;
}

/* Puts the utility's V-blank interrupt in place of the game's; only it, the
 * timers of bit 4 and the FIFO of bit 18 stay on. */
void DWCi_ITRlIntr(void)
{
    u16 masterEnable;

    gDwcUtilSavedInterrupts.enabled = *(s32 *)0x04000210;
    OS_SetIrqMask(0x40018);
    OS_EnableIrqMask(1);
    gDwcUtilSavedInterrupts.vblank = OS_GetIrqFunction(1);
    OS_SetIrqFunction(1, interrupt_intrVBlank_);
    OS_ResetRequestIrqMask(1);
    masterEnable = *(u16 *)0x04000208;
    *(u16 *)0x04000208 = 1;
    OS_EnableInterrupts(1, masterEnable);
}
