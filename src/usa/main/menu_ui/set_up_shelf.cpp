#include "wwdiy/menu_ui.h"
#include "wwdiy/save.h"
#include "wwdiy/save_access.h"
#include "wwdiy/canvas.h"
#include "wwdiy/scene.h"
#include "wwdiy/widget.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

/* MenuSprite.motionFlags and SpriteImage.attributes as bit fields. */
struct MotionBits {
  u8 running : 1, loop : 1, bits2 : 6;
};
struct SpriteAttributes {
  u16 tile : 10, priority : 2, palette : 4;
};

extern "C" {
void SetRomDirectory(const char *);
void * AllocWithFlags(int size, int flags);
void MIi_CpuCopyFast(const void *, void *, u32 size);
void InitSpriteImage(SpriteImage *);
void InitSpriteImageAnimation(SpriteImage *);
void SetSpriteAnimationIndex(SpriteImage *, int animation);
int GetSpriteTileNumber(SpriteImage *);
void LoadCharacterDataFile(int target, const char *, int vramOffset, int sourceOffset, int size, u8 compressed);
void DestructSpriteImage(SpriteImage *);
short GetShelfSlotEntry(SaveRecord *, int kind, int slot);
int GetItemStatus(SaveRecord *, int kind, int item);
int IsCreationHeaderValid(CreationHeader *);
int IsSameCreation(CreationHeader *, CreationHeader *);
void PlaceDisplayObjectAt(void *, void *);
void SetControlVisibility(void *, int visible);
void ClearMotion(void *motion);
void PushShownMotionKeyframe(void *motion, int time, int animation, int x, int y, int);
void PlaceDisplayObject(void *, short x, short y);
void *OperatorNew(u32);
int LoadCreationHeaderFrom(SaveManager *, CreationHeader *, int kind, int source, int index, SaveRecord *);
short GetShelfSlotY(Shelf *, int slot, int page);
short GetShelfSlotX(Shelf *, int slot, int page);
void SetMotionOffset(void *, short x, short y);
int IsCreationFromThisSave(SaveRecord *, CreationHeader *, int ownOnly);
void SetShelfMediaLook(ShelfMedia *, CreationHeader *, int kind);
void OperatorDelete_02002878(void *);
void ClearGameSlotTables(SaveRecord *, int kind, int slot);
void FillTilemapRange(BgLayer *, int);
void SetTilemapCell(BgLayer *, int x, int y, int value);
void ScrollShelfBackground(Shelf *);
void UpdateShelfPageArrows(Shelf *);
void UpdateShelfPageTabs(Shelf *);
void SetEntryAnimation(void *, int, int);
void MoveShelfSlotCursor(Shelf *, int slot);
void ClearGame(void *);
void InitBlankRecord(void *);
void ClearComic(void *);
extern const char str_Menu_Shop_020c1fbc[], str_ShopO_ShelfG_NCGR[], str_ShopO_ShelfM_NCGR[];
extern SceneCallback gShelfHandlers[], gNoCallback;
extern u8 gSaveWorkBuffer[];
extern CreationHeader gSaveHeaders[];
extern SaveManagerHigh gSaveManagerHigh;
}

/* These helpers have to be inlined for the code to match. */
#pragma always_inline on
static inline void SetPosition(MenuSprite *sprite, short x, short y) {
  sprite->x = x;
  sprite->y = y;
}

/* Whether the creation's parts may be reused (enum ShelfLock). */
static inline int LockOf(Shelf *shelf, CreationHeader *header) {
  return header->importLock == 0                                 ? SHELF_LOCK_NONE
         : IsCreationFromThisSave(shelf->record, header, 1) != 0 ? SHELF_LOCK_OWN
                                                                 : SHELF_LOCK_OTHER;
}

static inline void SetOwned(ShelfMedia *item, int on) {
  item->owned = on;
}
static inline void SetNew(ShelfMedia *item, bool on) {
  item->isNew = on;
}
static inline void SetUnplayed(ShelfMedia *item, int on) {
  item->unplayed = on;
}
static inline void SetTouchLocked(ShelfMedia *item, int on) {
  MENU_CONTROL_BITS(&item->sprite)->locked = on;
}
static inline void SetPriority(ShelfMedia *item, int priority) {
  ((SpriteAttributes *)&item->sprite.attributes)->priority = priority;
}

static inline void SetLock(ShelfMedia *item, u8 lock) {
  item->lock = lock;
}

/* A page is 27 tiles (SHELF_PAGE_WIDTH) by 18; the board's tilemap holds
 * the pages in pieces of 32 columns, one below the other. */
#define PAGE_CELLS (SHELF_PAGE_WIDTH / 8)
#define BOARD_ROWS 18

/* The creations shown (Shelf.source): the player's own, the built-in items
 * (SHELF_SOURCE_ITEMS), or those whose headers are in SaveManager.headers
 * (the partner's catalog in the Distribution Center). */
#define SHELF_SOURCE_OWN 0
#define SHELF_SOURCE_HEADERS 2
#define SHELF_ANIM_PACKAGE 0x95

/* main 0x0203F134: fills the shelf with the creations of shelf->kind from
 * `source`, each with its package, lock and marks, and shows page `page`
 * (-1: the one of `selected`) with slot `selected` chosen.
 *   board        the tilemap of the shelf's pages
 *   noSelection  nothing is selected
 *   selectFirst  the first filled slot is selected
 *   marksOwned   mark the creations the player has already
 * With extraSlotEnabled the creation in SaveManager.writeRecord waits in the
 * extra slot, selected. Works on a copy of the save record. */
extern "C" void SetUpShelf(Shelf *shelf, int source, int selected, int page, BgLayer *board, u8 noSelection,
                           u8 selectFirst, u8 marksOwned) {
  SetRomDirectory(str_Menu_Shop_020c1fbc);
  if (shelf->record == 0)
    shelf->record = (SaveRecord *)AllocWithFlags(SAVE_RECORD_SIZE, 0);
  MIi_CpuCopyFast(&gSaveManager, shelf->record, SAVE_RECORD_SIZE);
  shelf->source = source;
  shelf->selected = selected;
  shelf->board = (int)board;
  shelf->marksOwned = marksOwned;
  /* The shop's shelf boards: one picture for games and records, one for comics. */
  if (shelf->source == SHELF_SOURCE_ITEMS) {
    SpriteImage image;
    InitSpriteImage(&image);
    image.cells = (void *)shelf->cells;
    image.animations = (void *)shelf->animations;
    if (image.animations != 0) {
      InitSpriteImageAnimation(&image);
      SetSpriteAnimationIndex(&image, 0);
    }
    SetSpriteAnimationIndex(&image, SHELF_ANIM_PACKAGE);
    int tile = shelf->firstTile + GetSpriteTileNumber(&image);
    switch (shelf->kind) {
    case SAVE_KIND_GAME:
    case SAVE_KIND_RECORD:
      LoadCharacterDataFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, str_ShopO_ShelfG_NCGR, tile * 128, 0, 0x280, 0);
      break;
    case SAVE_KIND_COMIC:
      LoadCharacterDataFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, str_ShopO_ShelfM_NCGR, tile * 128, 0, 0x280, 0);
      break;
    }
    DestructSpriteImage(&image);
  }
  switch (shelf->source) {
  case SHELF_SOURCE_HEADERS:
    shelf->pageCount = SHELF_PAGE_TABS;
    break;
  case SHELF_SOURCE_OWN:
    shelf->pageCount = SHELF_PAGE_TABS;
    break;
  case SHELF_SOURCE_ITEMS:
    shelf->pageCount = SHELF_PAGE_TABS;
    break;
  }
  /* The shop's games: only the rows unlocked so far. */
  if (shelf->kind == SAVE_KIND_GAME && shelf->source == SHELF_SOURCE_ITEMS) {
    for (int i = 1; i < SHELF_PAGE_TABS; i++) {
      if (gSaveManager.record.stageState[i] == 0) {
        shelf->pageCount = i;
        break;
      }
    }
  }
  shelf->page = page;
  if (noSelection) {
    shelf->selected = SHELF_NO_SLOT;
  } else if (shelf->extraSlotEnabled) {
    shelf->page = 0;
    shelf->selected = SHELF_EXTRA_SLOT(shelf);
  } else if (selectFirst) {
    shelf->selected = SHELF_NO_SLOT;
    for (int i = 0; i < SHELF_EXTRA_SLOT(shelf); i++) {
      switch (shelf->source) {
      case SHELF_SOURCE_OWN:
        if (GetShelfSlotEntry(shelf->record, shelf->kind, i) != 0)
          shelf->selected = i;
        break;
      case SHELF_SOURCE_ITEMS:
        if (GetItemStatus(shelf->record, shelf->kind, i) != ITEM_NONE &&
            GetItemStatus(shelf->record, shelf->kind, i) != ITEM_ARRIVED)
          shelf->selected = i;
        break;
      case SHELF_SOURCE_HEADERS:
        if (IsCreationHeaderValid(&gSaveHeaders[i]) != 0)
          shelf->selected = i;
        break;
      }
      if (shelf->selected != SHELF_NO_SLOT)
        break;
    }
    if (shelf->selected >= 0 && shelf->selected < SHELF_EXTRA_SLOT(shelf))
      shelf->page = shelf->selected / SHELF_PAGE_SLOTS;
  }
  if (shelf->page == -1)
    shelf->page = shelf->selected / SHELF_PAGE_SLOTS;
  shelf->buttonList.step = gShelfHandlers[SHELF_HANDLER_PREVIEW_B];
  PlaceDisplayObjectAt(&shelf->buttons[SHELF_BUTTON_MARKER], &shelf->buttons[shelf->page]);
  shelf->extraEntry = GetShelfSlotEntry(shelf->record, shelf->kind, SHELF_EXTRA_SLOT_ENTRY);
  SetControlVisibility(&shelf->sprite9534, shelf->extraSlotEnabled);
  shelf->sprite9534.x = -SHELF_EXTRA_SLOT_X;
  shelf->sprite9534.y = SHELF_EXTRA_SLOT_Y;
  ClearMotion(shelf->sprite9534.motion);
  PushShownMotionKeyframe(shelf->sprite9534.motion, 0, -1, 0, 0, 1);
  PushShownMotionKeyframe(shelf->sprite9534.motion, 32, -1, 0, 0, 1);
  PushShownMotionKeyframe(shelf->sprite9534.motion, 64, -1, 64, 0, 1);
  shelf->sprite9534.done = gShelfHandlers[SHELF_HANDLER_SWING];
  ((MotionBits *)&shelf->sprite9534.motionFlags)->loop = 0;
  PlaceDisplayObject(&shelf->strip, -shelf->page * SHELF_PAGE_WIDTH, -2);

  /* The headers of the player's own creations, to mark copies of them. */
  CreationHeader *own = 0;
  if (shelf->source == SHELF_SOURCE_HEADERS && shelf->marksOwned) {
    own = (CreationHeader *)OperatorNew(sizeof(CreationHeader) * SHELF_ITEMS);
    for (int i = 0; i < SHELF_ITEMS; i++)
      LoadCreationHeaderFrom(&gSaveManager, &own[i], shelf->kind, 0, i, shelf->record);
  }
  SetControlVisibility(&shelf->slotCursor, 0);
  int i; /* declared here for the code to match */
  for (int slot = 0; slot < SHELF_EXTRA_SLOT_ENTRY; slot++) {
    ShelfMedia *const item = &shelf->media[slot];
    SetControlVisibility(item, 0);
    int itemPage = slot / SHELF_PAGE_SLOTS;
    int column = slot % SHELF_PAGE_SLOTS;
    SetPosition(&shelf->media[slot].sprite, GetShelfSlotX(shelf, column, itemPage),
                GetShelfSlotY(shelf, column, itemPage));
    ClearMotion(item->sprite.motion);
    SetMotionOffset(item, 0, 0);
    shelf->media[slot].sprite.id = slot;
    SetTouchLocked(item, 0);
    shelf->media[slot].sprite.parent = &shelf->strip;
    SetUnplayed(item, 0);
    SetPriority(item, 0);
    if (slot >= SHELF_EXTRA_SLOT(shelf))
      continue;
    if (shelf->source != SHELF_SOURCE_HEADERS) {
      CreationHeader *header = (CreationHeader *)gSaveWorkBuffer;
      if (LoadCreationHeaderFrom(&gSaveManager, header, shelf->kind, shelf->source, slot,
                                 shelf->record) == 0)
        continue;
      if (shelf->selected == slot)
        SetControlVisibility(&shelf->slotCursor, 1);
      SetControlVisibility(&shelf->media[slot], 1);
      SetOwned(&shelf->media[slot], 0);
      shelf->media[slot].sprite.step = gNoCallback;
      if (shelf->source == SHELF_SOURCE_ITEMS) {
        if (GetItemStatus(shelf->record, shelf->kind, slot) != ITEM_ARRIVED) {
          SetNew(&shelf->media[slot], GetItemStatus(shelf->record, shelf->kind, slot) == ITEM_OBTAINED);
          SetLock(&shelf->media[slot], SHELF_LOCK_NONE);
        } else {
          SetNew(&shelf->media[slot], 0);
          SetLock(&shelf->media[slot], SHELF_LOCK_NONE);
          SetUnplayed(&shelf->media[slot], 1);
          SetTouchLocked(&shelf->media[slot], 1);
        }
      } else {
        SetNew(item, 0);
        SetLock(item, LockOf(shelf, header));
      }
      SetShelfMediaLook(item, header, shelf->kind);
      if (shelf->marksOwned) {
        for (i = 0; i < SHELF_ITEMS; i++) {
          if (IsSameCreation(header, &gSaveHeaders[i]) != 0)
            SetOwned(item, 1);
          if (shelf->marksLessons && header->origin == CREATION_LESSON)
            SetOwned(item, 1);
        }
      }
    } else {
      CreationHeader *header = &gSaveHeaders[slot];
      if (IsCreationHeaderValid(header) == 0)
        continue;
      if (shelf->selected == slot)
        SetControlVisibility(&shelf->slotCursor, 1);
      SetControlVisibility(&shelf->media[slot], 1);
      SetOwned(&shelf->media[slot], 0);
      SetShelfMediaLook(&shelf->media[slot], &gSaveHeaders[slot], shelf->kind);
      SetLock(item, LockOf(shelf, header));
      shelf->media[slot].sprite.step = gNoCallback;
      if (shelf->marksOwned) {
        for (int i = 0; i < SHELF_ITEMS; i++) {
          if (IsCreationHeaderValid((CreationHeader *)((u8 *)own + i * SAVE_HEADER_SIZE)) != 0 &&
              IsSameCreation(header, &own[i]) != 0)
            SetOwned(item, 1);
          if (shelf->marksLessons && header->origin == CREATION_LESSON)
            SetOwned(item, 1);
        }
      }
    }
  }
  if (own != 0)
    OperatorDelete_02002878(own);

  /* The extra slot. */
  if (shelf->extraSlotEnabled) {
    ShelfMedia *item = &shelf->media[SHELF_EXTRA_SLOT(shelf)];
    MENU_CONTROL_BITS(&item->sprite)->locked = 1;
    item->sprite.step = gShelfHandlers[SHELF_HANDLER_EXTRA_SLOT_STEP_B];
    item->sprite.id = SHELF_EXTRA_SLOT(shelf);
    SetControlVisibility(item, 0);
    item->sprite.parent = 0;
    item->unplayed = 0;
    CreationHeader *header = gSaveManagerHigh.writeRecord;
    if (header != 0) {
      SetControlVisibility(item, 1);
      MENU_CONTROL_BITS(&item->sprite)->locked = 0;
      SetShelfMediaLook(item, header, shelf->kind);
      SetLock(item, LockOf(shelf, header));
    }
    SetControlVisibility(&shelf->extraSlotButton, 0);
    ClearGameSlotTables(shelf->record, shelf->kind, SHELF_EXTRA_SLOT_ENTRY);
  } else {
    SetControlVisibility(&shelf->media[SHELF_EXTRA_SLOT(shelf)], 0);
    if (!MENU_CONTROL_BITS(&shelf->slotCursor)->visible)
      shelf->selected = SHELF_NO_SLOT;
  }

  /* The board ends after the last unlocked page. */
  FillTilemapRange(&gMainBg2, 0);
  if (shelf->kind == SAVE_KIND_GAME && shelf->source == SHELF_SOURCE_ITEMS && shelf->board != 0) {
    for (u32 y = 0; y < BOARD_ROWS; y++) {
      for (u32 x = shelf->pageCount * PAGE_CELLS + 2; x < shelf->pageCount * PAGE_CELLS + 5; x++)
        SetTilemapCell((BgLayer *)shelf->board, x % 32, x / 32 * BOARD_ROWS + y, 0);
    }
  }
  ScrollShelfBackground(shelf);
  UpdateShelfPageArrows(shelf);
  UpdateShelfPageTabs(shelf);
  SetEntryAnimation(&shelf->buttons[SHELF_BUTTON_MARKER], 0, shelf->markerStyle);
  SetControlVisibility(&shelf->slotCursor, 0);
  MoveShelfSlotCursor(shelf, shelf->selected);
  if (!MENU_CONTROL_BITS(&shelf->slotCursor)->visible) {
    switch (shelf->kind) {
    case SAVE_KIND_GAME:
      ClearGame(gSaveWorkBuffer);
      break;
    case SAVE_KIND_RECORD:
      InitBlankRecord(gSaveWorkBuffer);
      break;
    case SAVE_KIND_COMIC:
      ClearComic(gSaveWorkBuffer);
      break;
    }
  }
}
