/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_BTNlGet ov030_02229794_usa
#define DWCi_BTNlSetForce ov030_022297c8_usa
#define DWCi_BTNlEnable ov030_02229808_usa
#define DWCi_BTNlDisable ov030_02229820_usa
#define DWCi_COMMENTlInit ov030_02229ce0_usa
#define DWCi_CMNlMsgDraw ov030_02229f28_usa_call
#define DWCi_FOCUSlInit ov030_0222a070_usa_call
#define DWCi_FOCUSlEnd ov030_0222a090_usa_call
#define DWCi_HLlLoadSet ov030_0222a37c_usa_call
#define DWCi_HLlLoadList ov030_0222a394_usa_call
#define headline_taskLoad ov030_0222a3ac_usa_call
#define DWCi_KBlEnd ov030_0222a8f4_usa_call
#define DWCi_KBlGet ov030_0222a928_usa
#define DWCi_KBlSetErase ov030_0222a93c_usa
#define DWCi_KBlSetInput ov030_0222a950_usa
#define keyboard_taskMain ov030_0222ac5c_usa_call
#define keyboard_pushCaps ov030_0222b144_usa_call
#define keyboard_pushShift ov030_0222b174_usa_call
#define gDwcUtilKeyboard target_022556bc
#define gDwcUtilButton target_02255668
#define DWCi_HLlLoad target_0222a320
#define keyboard_changePage target_0222b8a8
#define DWCi_SETTINGlGet target_0223c5d8
#define DWCi_SNDlPlay target_0223d1e0
#define gDwcUtilCommentShown target_0225566c
#define gDwcUtilFocusCells target_022556b0
#define gDwcUtilHeadline target_022556b4
#define GX_LoadBG1Scr target_02091b44
#define DC_FlushRange target_02093e28
#define DWCi_CMNlFontFlag target_0222a058
#define DWCi_FOCUSlDelete target_0222a254
#define keyboard_touchTriger target_0222ac74
#define keyboard_touchRelease target_0222ae5c
#define keyboard_touch target_0222b1a4
#define keyboard_key target_0222b3fc
#define DWCi_MSGlGet target_0222e01c
#define DWCi_CELLlDelete target_02242388
#define DWCi_FNTlFormBgEx target_02242ec8
#define DWCi_FNTlDrawRect target_022432e8
#define DWCi_FNTlRenewBg target_02243454
#define DWCi_HEAPlAllocEx target_022438b4
#define DWCi_HEAPlFree_ target_022438d8
#define DWCi_TSKlChangeFunc target_02244c20
#define DWCi_TSKlDelete target_02244c28
#define keyboard_taskEnd0 target_0222bf08
#define gDwcUtilMessageFile target_022556f8
/* NAMES END */
#include "wwdiy/dwc_core.h"

typedef struct DwcUtilKeyboard {
    u8 unused_000[0x114];
    void *cell;                /* 0x114 */
    void *task;                /* 0x118 */
    volatile u8 pushed;        /* 0x11C the key */
    u8 page;                   /* 0x11D 0 small letters, 1 shift, 2 caps lock */
    u8 unused_11E[5];
    volatile u8 erase;         /* 0x123 */
    volatile u8 input;         /* 0x124 */
} DwcUtilKeyboard;

typedef struct DwcUtilParam {
    u8 unused_00[0xf4];
    u8 connectionNo;           /* 0xF4 probably which of the three settings is edited */
} DwcUtilParam;

extern int GX_LoadBG1Scr();
extern int DC_FlushRange();
extern int DWCi_CMNlFontFlag();
extern int DWCi_FOCUSlDelete();
extern int DWCi_HLlLoad();
extern int keyboard_touchTriger();
extern int keyboard_touchRelease();
extern int keyboard_touch();
extern int keyboard_key();
extern int keyboard_changePage();
extern int DWCi_MSGlGet();
extern DwcUtilParam *DWCi_SETTINGlGet();
extern int DWCi_SNDlPlay();          /* probably plays a sound */
extern int DWCi_CELLlDelete();
extern int DWCi_FNTlFormBgEx();
extern int DWCi_FNTlDrawRect();
extern int DWCi_FNTlRenewBg();          /* frees a text form */
extern int DWCi_HEAPlAllocEx();          /* allocates */
extern int DWCi_HEAPlFree_();          /* frees, and clears the pointer */
extern int DWCi_TSKlChangeFunc();
extern int DWCi_TSKlDelete();
extern void keyboard_taskEnd0();
extern DwcUtilButton *volatile gDwcUtilButton;
extern volatile u8 gDwcUtilCommentShown;
extern void *gDwcUtilMessageFile;
extern void *gDwcUtilFocusCells;
extern void *gDwcUtilHeadline;
extern DwcUtilKeyboard *volatile gDwcUtilKeyboard;

/* The button pushed, -1 for none. */
s32 DWCi_BTNlGet(void)
{
    DwcUtilButton *button = gDwcUtilButton;
    return *(volatile s8 *)&button->pushed;
}

void DWCi_BTNlSetForce(u32 pushed)
{
    DwcUtilButton *button = gDwcUtilButton;
    *(volatile u8 *)&button->pushed = pushed;
}

u32 DWCi_BTNlEnable(void)
{
    DwcUtilButton *button = gDwcUtilButton;
    *(volatile u8 *)&button->disabled = 0u;
    return (u32)button;
}

u32 DWCi_BTNlDisable(void)
{
    DwcUtilButton *button = gDwcUtilButton;
    *(volatile u8 *)&button->disabled = 1u;
    return (u32)button;
}

u32 DWCi_COMMENTlInit(void)
{
    gDwcUtilCommentShown = 0u;
    return (u32)&gDwcUtilCommentShown;
}

/* Draws a message of the settings screens in the middle of the lower one. */
int  DWCi_CMNlMsgDraw(int messageId)
{
  int form;
  int text;
  int fontFlag;

  form = DWCi_FNTlFormBgEx(0, 0);
  text = DWCi_MSGlGet(gDwcUtilMessageFile, messageId);
  fontFlag = DWCi_CMNlFontFlag();
  DWCi_FNTlDrawRect(form, 13, 40, 230, 112, 2, fontFlag, text);
  return DWCi_FNTlRenewBg(form);
}

/* The frame around the chosen item, probably four corner cells. */
int DWCi_FOCUSlInit(void)
{
  int cells;

  cells = DWCi_HEAPlAllocEx(16, 4);
  gDwcUtilFocusCells = (void *)cells;
  return cells;
}

int DWCi_FOCUSlEnd(void)
{
  DWCi_FOCUSlDelete();
  return DWCi_HEAPlFree_(&gDwcUtilFocusCells);
}

/* The headline for one of the connections, probably by its number: on the
 * settings pages, and on the list of its settings. */
int DWCi_HLlLoadSet(void)
{
  return DWCi_HLlLoad(DWCi_SETTINGlGet()->connectionNo + 5);
}

int DWCi_HLlLoadList(void)
{
  return DWCi_HLlLoad(DWCi_SETTINGlGet()->connectionNo + 2);
}

/* Shows a headline that was loaded, then ends. */
int headline_taskLoad(int task)
{
  DC_FlushRange(gDwcUtilHeadline, 192);
  GX_LoadBG1Scr(gDwcUtilHeadline, 0, 192);
  return DWCi_TSKlDelete(1, task);
}

int DWCi_KBlEnd(void)
{
  DWCi_CELLlDelete(gDwcUtilKeyboard->cell);
  return DWCi_TSKlChangeFunc(gDwcUtilKeyboard->task, keyboard_taskEnd0);
}

/* The key pushed on the on-screen keyboard. */
u32 DWCi_KBlGet(void)
{
    DwcUtilKeyboard *keyboard = gDwcUtilKeyboard;
    u32 pushed = keyboard->pushed;
    return pushed;
}

/* Probably: whether there is something to erase, and room for more text. */
void DWCi_KBlSetErase(u32 enabled)
{
    DwcUtilKeyboard *keyboard = gDwcUtilKeyboard;
    keyboard->erase = enabled;
}

void DWCi_KBlSetInput(u32 enabled)
{
    DwcUtilKeyboard *keyboard = gDwcUtilKeyboard;
    keyboard->input = enabled;
}

int keyboard_taskMain(void)
{
  keyboard_touchTriger();
  keyboard_touchRelease();
  keyboard_touch();
  return keyboard_key();
}

int keyboard_pushCaps(void)
{
  int page;

  if ( gDwcUtilKeyboard->page == 2 )
    page = 0;
  else
    page = 2;
  keyboard_changePage(page);
  return DWCi_SNDlPlay(1);
}

int keyboard_pushShift(void)
{
  keyboard_changePage(gDwcUtilKeyboard->page != 1);
  return DWCi_SNDlPlay(1);
}
