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
