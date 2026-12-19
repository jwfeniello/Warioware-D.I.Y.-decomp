/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlVisibility target_0200ea20
#define HighlightControl target_02201a5c
#define MI_CpuCopy8 target_020956d8
#define SetSpriteAnimationIndex target_0200aa2c
#define gMessageBank target_021a2760
#define HandleTextColorModeTag target_0200b8a0
#define MemClear target_020b68d0
#define GetMessageString target_0200c3cc
#define SetEntryAnimation target_02011960
#define ShowFriendHint target_021f84b0
#define MeasureCanvasText target_021f7e90
#define NNSi_G2dGetTextDirection target_02037360
#define NNSi_G2dTextCanvasDrawTaggedText target_0208b9cc
#define DrawFriendNumber target_021fed60
#define IsInCatalog target_02202ae0
#define QueueCanvasToVram target_01ff87cc
#define HideSelectionMarks target_02202574
#define MarkControl target_022026c4
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef unsigned char u8;
typedef int s32;
typedef short s16;
struct Size {
  s32 w, h;
};
struct Direction {
  u8 a, b;
};
extern "C" {
extern s32 gCenterFriendPage;
extern CenterWork *gCenterWork;
extern s32 gCenterFriendRow;
extern u8 gMessageBank[];
void HandleTextColorModeTag(void);
void MemClear(void *, int);
void HighlightControl(CenterScene *, MenuSprite *, int, int);
void SetControlVisibility(void *, int);
void MI_CpuCopy8(void *, void *, int);
u8 *GetMessageString(void *, int);
void SetEntryAnimation(void *, int, int);
void ShowFriendHint(CenterScene *);
Size MeasureCanvasText(void *, void *);
Direction NNSi_G2dGetTextDirection(const void *);
void NNSi_G2dTextCanvasDrawTaggedText(void *, int x, int y, int color, void *, void (*)(void), int,
                     Direction);
void SetSpriteAnimationIndex(void *, int);
void DrawFriendNumber(CenterScene *, int row, int index, int wide);
int IsInCatalog(CenterScene *, int kind, u8 *header, int);
void QueueCanvasToVram(void *, int, int);
void HideSelectionMarks(CenterScene *);
void MarkControl(CenterScene *, MenuSprite *);
}
#define NAME_BYTES SAVE_NAME_BYTES
#define WORK_BYTES ((u8 *)gCenterWork)
/* crates.slots[friend][kind][slot].filled and crates.headers[...] */
#define CRATE_FILLED(n, kind, slot) (*(s32 *)(WORK_BYTES + (n) * 0xa8 + (kind) * 0x38 + (slot) * 0x1c + 0x1100))
#define CRATE_HEADER(n, kind, slot) (WORK_BYTES + 0x31c8 + (n) * 0x600 + (kind) * 0x200 + (slot) * 0x100)
#define ANIM_FRIEND_MUTUAL 0x9d        /* the green ring */
#define ANIM_FRIEND_WAITING 0x9e       /* "?" */
#define ANIM_CRATE_NEW 0xa1            /* 0xA1-0xA3 game, record, comic */
#define ANIM_CRATE_OWNED 0xa4          /* the same, already in this save */

/* DrawFriendList: draws a page of five friends, for the roster (`roster` set)
 * or for choosing whose Storage Crate to look in. Each row gets its number and
 * name; a mark tells whether the friend has registered this player, too (the
 * ring) or not yet ("?"). In the roster every row can be chosen, empty ones
 * ("NEW") to register a friend. In the Warehouse empty ones show "---------",
 * only friends with the ring can be chosen, and small marks show the products
 * in their crates, differently if this save has them. If no row is selected
 * yet, the first that can be is. */
extern "C" void ov005_021fee74_usa_Function(CenterScene *scene, int roster) {
  int i, kind, slot, index, mark, selectable, warehouse, shown, isNew, xOffset, color, visible, owned;
  MenuSprite *row;
  u8 *markSprite, *icon, *text;
  char name[NAME_BYTES];
  ((const MenuCharCanvasMethods *)scene->text28BD8.charCanvas.methods)->clear(&scene->text28BD8.charCanvas, 0);
  warehouse = roster == 0;
  for (i = 0; i < CENTER_FRIEND_PAGE; i++) {
    row = &scene->friendRows[i];
    MemClear(name, NAME_BYTES);
    shown = 0;
    selectable = 0;
    index = i + gCenterFriendPage * CENTER_FRIEND_PAGE;
    isNew = 0;
    mark = -1;
    HighlightControl(scene, row, 0, 1);
    SetControlVisibility(row, 0);
    MI_CpuCopy8(WORK_BYTES + CENTER_FRIEND_NAMES_OFFSET + index * NAME_BYTES, name, NAME_BYTES);
    name[NAME_BYTES - 1] = 0;
    if (WORK_BYTES[index + 0x69a] == 0) {                          /* friendUsed */
      text = GetMessageString(gMessageBank, roster != 0 ? CENTER_MESSAGE(0xa2) : CENTER_MESSAGE(0x9e));
      if (text != 0) {
        MI_CpuCopy8(text, name, NAME_BYTES);
        name[NAME_BYTES - 1] = 0;
      }
      if (roster != 0)
        isNew = 1;
      if (roster != 0) {
        selectable = 1;
        shown = 1;
      }
    } else if (WORK_BYTES[index + 0x6cc] == 0) {                   /* friendMutual */
      shown = 1;
      mark = ANIM_FRIEND_WAITING;
      if (roster != 0)
        selectable = 1;
    } else {
      selectable = 1;
      shown = 1;
      mark = ANIM_FRIEND_MUTUAL;
    }
    if (shown != 0) {
      SetControlVisibility(row, 1);
      if (selectable == 0)
        SetEntryAnimation(row, 2, 0);
      if (gCenterFriendRow < 0 && selectable != 0) {
        HighlightControl(scene, row, 1, 0);
        gCenterFriendRow = i;
        scene->focused = 0;
        if (roster != 0)
          ShowFriendHint(scene);
      }
    }
    xOffset = -0x1e;
    color = 1;
    if (isNew != 0) {
      Size size = MeasureCanvasText(&scene->text28BD8.textCanvas, name);
      xOffset = -(size.w / 2);
      color = 3;
    }
    {
      int y = row->y - 5;
      int x = row->x;
      NNSi_G2dTextCanvasDrawTaggedText(&scene->text28BD8.textCanvas, x + xOffset, y, color, name,
                      HandleTextColorModeTag, 0, NNSi_G2dGetTextDirection(scene->text28BD8.textCanvas.font));
    }
    markSprite = (u8 *)&scene->friendMarks[i];
    if (mark >= 0)
      SetSpriteAnimationIndex(markSprite + 0xc8, mark);
    SetControlVisibility(markSprite, mark >= 0);
    DrawFriendNumber(scene, i, index, roster);
    for (kind = 0; kind < CENTER_CRATE_KINDS; kind++) {
      for (slot = 0; slot < CENTER_CRATE_SLOTS; slot++) {
        u8 *icon = (u8 *)scene + 0xb804 + i * 0x8a0 + kind * 0x2e0 + slot * 0x170; /* friendCrateIcons[i][kind][slot] */
        visible = 0; if (warehouse && selectable && CRATE_FILLED(index, kind, slot) != 0) visible = 1;
        SetControlVisibility(icon, visible);
        owned = 0;
        if (warehouse) owned = CRATE_FILLED(index, kind, slot) != 0;
        if (owned != 0)
          owned = IsInCatalog(scene, kind, CRATE_HEADER(index, kind, slot), 0);
        SetSpriteAnimationIndex(icon + 0xc8, (s16)((owned != 0 ? ANIM_CRATE_OWNED : ANIM_CRATE_NEW) + kind));
      }
    }
  }
  QueueCanvasToVram(&scene->text28BD8, 0x16, 0x20);
  HideSelectionMarks(scene);
  if (gCenterFriendRow >= 0)
    MarkControl(scene, scene->friendRows + gCenterFriendRow);
}
