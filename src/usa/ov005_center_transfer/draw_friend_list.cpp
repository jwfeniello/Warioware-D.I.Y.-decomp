#include "wwdiy/center_exchange.h"
typedef unsigned char u8;

struct Direction {
  signed char x, y;
};
struct TextExtent {
  int width, height;
};
extern "C" {
extern int gCenterFriendPage, gCenterFriendRow;
extern CenterWork *gCenterWork;
extern u8 gMessageBank[], HandleTextColorModeTag[];
void MemClear(void *, int size);
void HighlightControl(CenterScene *, MenuSprite *, int on, int quiet);
void SetControlVisibility(MenuSprite *, int visible);
void MI_CpuCopy8(const void *, void *, int size);
const char *GetMessageString(u8 *, int message);
void SetEntryAnimation(MenuSprite *, int state, int offset);
void ShowFriendHint(CenterScene *);
TextExtent MeasureCanvasText(SceneTextCanvas *, const char *);
Direction NNSi_G2dGetTextDirection(const void *);
void NNSi_G2dTextCanvasDrawTaggedText(SceneTextCanvas *, int x, int y, int color, const char *, u8 *,
                                      void *, Direction);
void SetSpriteAnimationIndex(u8 *image, short animation);
void DrawFriendNumber(CenterScene *, int row, int index, int wide);
int IsInCatalog(CenterScene *, int kind, u8 *header, int);
void QueueCanvasToVram(CanvasSurface *, int, int);
void HideSelectionMarks(CenterScene *);
void MarkControl(CenterScene *, MenuSprite *);
}
#define CANVAS_METHODS(canvas) ((const MenuCharCanvasMethods *)(canvas).methods)
#define ANIM_FRIEND_MUTUAL 0x9d        /* the green ring */
#define ANIM_FRIEND_WAITING 0x9e       /* "?" */
#define ANIM_CRATE_NEW 0xa1            /* 0xA1-0xA3 game, record, comic */
#define ANIM_CRATE_OWNED 0xa4          /* the same, already in this save */
#pragma always_inline on
static inline void SetAnimation(MenuSprite *sprite, short animation) {
  SetSpriteAnimationIndex(sprite->image, animation);
}

/* DrawFriendList: draws a page of five friends, for the roster (`roster` set)
 * or for choosing whose Storage Crate to look in. Each row gets its number and
 * name; a mark tells whether the friend has registered this player, too (the
 * ring) or not yet ("?"). In the roster every row can be chosen, empty ones
 * ("NEW") to register a friend. In the Warehouse empty ones show "---------",
 * only friends with the ring can be chosen, and small marks show the products
 * in their crates, differently if this save has them. If no row is selected
 * yet, the first that can be is. */
extern "C" void ov005_021fee74_usa_Function(CenterScene *scene, int roster) {
  CANVAS_METHODS(scene->text28BD8.charCanvas)->clear(&scene->text28BD8.charCanvas, 0);
  /* These two and `selectable` are declared early; it decides the registers. */
  long index;
  short mark;
  for (int i = 0; i < CENTER_FRIEND_PAGE; i++) {
    bool selectable;
    bool warehouse = !roster;
    char name[SAVE_NAME_BYTES];
    MenuSprite *row = &scene->friendRows[i];
    MemClear(name, SAVE_NAME_BYTES);
    mark = -1;
    bool shown = false;
    selectable = false;
    index = i + gCenterFriendPage * CENTER_FRIEND_PAGE;
    bool isNew = false;
    HighlightControl(scene, row, 0, 1);
    SetControlVisibility(row, 0);
    MI_CpuCopy8(gCenterWork->friendNames[index], name, SAVE_NAME_BYTES);
    name[SAVE_NAME_BYTES - 1] = 0;
    if (!gCenterWork->friendFlag1[index]) {
      const char *text =
          GetMessageString(gMessageBank, roster ? CENTER_MESSAGE(0xa2) : CENTER_MESSAGE(0x9e));
      if (text) {
        MI_CpuCopy8(text, name, SAVE_NAME_BYTES);
        name[SAVE_NAME_BYTES - 1] = 0;
      }
      if (roster)
        isNew = 1;
      if (roster) {
        selectable = 1;
        shown = 1;
      }
    } else if (!gCenterWork->friendMutual[index]) {
      shown = 1;
      mark = ANIM_FRIEND_WAITING;
      if (roster)
        selectable = 1;
    } else {
      selectable = 1;
      shown = 1;
      mark = ANIM_FRIEND_MUTUAL;
    }
    if (shown) {
      SetControlVisibility(row, 1);
      if (!selectable)
        SetEntryAnimation(row, 2, 0);
      if (gCenterFriendRow < 0 && selectable) {
        HighlightControl(scene, row, 1, 0);
        gCenterFriendRow = i;
        scene->focused = 0;
        if (roster)
          ShowFriendHint(scene);
      }
    }
    int offset = -30;
    int color = 1;
    if (isNew) {
      TextExtent size = MeasureCanvasText(&scene->text28BD8.textCanvas, name);
      offset = -(size.width / 2);
      color = 3;
    }
    int y = row->y - 5;
    int x = offset + row->x;
    NNSi_G2dTextCanvasDrawTaggedText(&scene->text28BD8.textCanvas, x, y, color, name,
                                     HandleTextColorModeTag, 0,
                                     NNSi_G2dGetTextDirection(scene->text28BD8.textCanvas.font));
    if (mark >= 0)
      SetAnimation(&scene->friendMarks[i], mark);
    SetControlVisibility(&scene->friendMarks[i], mark >= 0);
    DrawFriendNumber(scene, i, index, roster);
    for (long kind = 0; kind < CENTER_CRATE_KINDS; kind++) {
      for (int slot = 0; slot < CENTER_CRATE_SLOTS; slot++) {
        bool visible =
            warehouse && selectable && gCenterWork->crates.slots[index][kind][slot].filled != 0;
        SetControlVisibility(&scene->friendCrateIcons[i][kind][slot], visible);
        int owned = warehouse;
        if (owned)
          owned = gCenterWork->crates.slots[index][kind][slot].filled != 0;
        if (owned)
          owned = IsInCatalog(scene, kind, gCenterWork->crates.headers[index][kind][slot], 0);
        SetAnimation(&scene->friendCrateIcons[i][kind][slot],
                     (owned ? ANIM_CRATE_OWNED : ANIM_CRATE_NEW) + kind);
      }
    }
  }
  QueueCanvasToVram(&scene->text28BD8.image, 0x16, 0x20);
  HideSelectionMarks(scene);
  if (gCenterFriendRow >= 0)
    MarkControl(scene, &scene->friendRows[gCenterFriendRow]);
}
