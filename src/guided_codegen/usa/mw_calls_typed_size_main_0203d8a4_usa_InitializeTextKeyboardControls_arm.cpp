/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LayoutShelf main_0203d8a4_usa_InitializeTextKeyboardControls
#define gShelfHandlers target_020c1bf4
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetSpriteAnimParams target_020118bc
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define gShelfButtonLayouts target_020c1dbc
#define ReleaseShelf target_0203dc58
#define AllocateTileBuffer target_02008d08
#define SetControlPositionAndRefresh target_0200ef44
#define AttachSpriteWidgetToVector target_020114b0
#define UpdateKeyboardPageArrows target_0203fe00
#define MoveShelfSlotCursor target_0203ff2c
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
extern "C" {
extern MenuLayout gShelfButtonLayouts[];      /* the layout table of Shelf.buttons */
extern SceneCallback gShelfHandlers[];   /* the shelf's callback table, enum ShelfHandler */
void ReleaseShelf(Shelf *), AllocateTileBuffer(BgLayer *, int),
    SetControlPositionAndRefresh(void *, int, int), SetSpriteAnimParams(MenuSprite *, int, int, int),
    SetSpriteAnimationIndex(u8 *, int), SetControlVisibility(void *, int),
    AttachChildToVector_02010eb0(void *, void *),
    AttachSpriteWidgetToVector(MenuList *, MenuSprite *, MenuLayout *, int, Shelf *, int, int, int),
    UpdateKeyboardPageArrows(Shelf *), MoveShelfSlotCursor(Shelf *, int);
}

#define SHELF_ANIM_SPRITE_9534 147
#define SHELF_ANIM_ORIGIN_MARK 142
#define SHELF_ANIM_SLOT_CURSOR 141
#define SHELF_ANIM_EXTRA_SLOT_BUTTON 148
#define SHELF_ANIM_SLOT_MARK 0

/* Loads the shelf after its sprite files are set (SetPositionAndUpdate,
 * 0x0203d88c, stores palette, characters and firstTile and jumps here):
 * releases what was loaded, sets up the strip and its step, builds the single sprites and
 * the 91 items (hidden, 16 x 16, each with its press, drop and drag
 * handlers), builds the page buttons from their layout table, attaches the
 * two lists to the shelf, and draws the arrows and the selected slot. */
extern "C" void LayoutShelf(Shelf *shelf) {
  ReleaseShelf(shelf);
  /* gScreens[0] + 0x34: not named in wwdiy/scene.h. */
  *(int *)((u8 *)gScreens + 0x34) = 1;
  AllocateTileBuffer(&gMainBg2, 3);
  SetControlPositionAndRefresh(&shelf->strip, 0, -2);
  shelf->strip.receiver = shelf;
  shelf->strip.step = gShelfHandlers[SHELF_HANDLER_STRIP_STEP];
  SetSpriteAnimParams(&shelf->sprite9534, shelf->palette, shelf->characters,
                  shelf->firstTile);
  SetSpriteAnimationIndex(shelf->sprite9534.image, SHELF_ANIM_SPRITE_9534);
  SetControlVisibility(&shelf->sprite9534, 0);
  shelf->sprite9534.touchWidth = 16;
  shelf->sprite9534.touchHeight = 16;
  shelf->sprite9534.order = 255;
  AttachChildToVector_02010eb0(&shelf->strip, &shelf->sprite9534);
  shelf->sprite9534.parent = 0;
  shelf->sprite9534.receiver = shelf;
  SetSpriteAnimParams(&shelf->originMark, shelf->palette, shelf->characters,
                  shelf->firstTile);
  SetSpriteAnimationIndex(shelf->originMark.image, SHELF_ANIM_ORIGIN_MARK);
  SetControlVisibility(&shelf->originMark, 0);
  shelf->originMark.order = 1;
  AttachChildToVector_02010eb0(&shelf->strip, &shelf->originMark);
  SetSpriteAnimParams(&shelf->slotCursor, shelf->palette, shelf->characters,
                  shelf->firstTile);
  SetSpriteAnimationIndex(shelf->slotCursor.image, SHELF_ANIM_SLOT_CURSOR);
  AttachChildToVector_02010eb0(&shelf->strip, &shelf->slotCursor);
  SetSpriteAnimParams(&shelf->extraSlotButton, shelf->palette, shelf->characters,
                  shelf->firstTile);
  SetSpriteAnimationIndex(shelf->extraSlotButton.image, SHELF_ANIM_EXTRA_SLOT_BUTTON);
  SetControlVisibility(&shelf->extraSlotButton, 0);
  shelf->extraSlotButton.x = SHELF_EXTRA_SLOT_X;
  shelf->extraSlotButton.y = SHELF_EXTRA_SLOT_Y;
  shelf->extraSlotButton.touchWidth = 16;
  shelf->extraSlotButton.touchHeight = 16;
  AttachChildToVector_02010eb0(&shelf->strip, &shelf->extraSlotButton);
  shelf->extraSlotButton.parent = 0;
  SetSpriteAnimParams(&shelf->slotMark, shelf->palette, shelf->characters,
                  shelf->firstTile);
  SetSpriteAnimationIndex(shelf->slotMark.image, SHELF_ANIM_SLOT_MARK);
  SetControlVisibility(&shelf->slotMark, shelf->showSlotMark);
  AttachChildToVector_02010eb0(&shelf->strip, &shelf->slotMark);
  int i;
  /* The items are addressed as the shelf plus i * stride, plus the
   * field's offset in the shelf: indexing shelf->media[i] compiles
   * differently. */
  int stride = sizeof(ShelfMedia);
  for (i = 0; i < SHELF_ITEMS; ++i) {
    ShelfMedia *media = (ShelfMedia *)((u8 *)shelf->media + i * stride);
#define ITEM(field) (((ShelfMedia *)((u8 *)shelf + i * stride + 0xE8))->field)
    SetSpriteAnimParams(&media->sprite, shelf->palette, 0, shelf->firstTile);
    ITEM(sprite.id) = i;
    ITEM(sprite.touchWidth) = 16;
    ITEM(sprite.touchHeight) = 16;
    ITEM(sprite.order) = i + 3;
    SetControlVisibility(media, 0);
    ITEM(sprite.receiver) = shelf;
    ITEM(sprite.press) = gShelfHandlers[SHELF_HANDLER_ITEM_PRESS];
    ITEM(sprite.release) = gShelfHandlers[SHELF_HANDLER_ITEM_DROP];
    ITEM(sprite.hold8C) = gShelfHandlers[SHELF_HANDLER_ITEM_HOLD + 1];
    ITEM(sprite.hold94) = gShelfHandlers[SHELF_HANDLER_ITEM_HOLD];
#undef ITEM
    AttachChildToVector_02010eb0(&shelf->strip, media);
  }
  shelf->strip.unknownD4 = 1;
  AttachSpriteWidgetToVector(&shelf->buttonList, shelf->buttons, gShelfButtonLayouts, SHELF_BUTTONS, shelf,
                  shelf->palette, shelf->characters,
                  shelf->firstTile);
  shelf->buttonList.receiver = shelf;
  shelf->buttonList.step = gShelfHandlers[SHELF_HANDLER_PREVIEW];
  shelf->buttons[SHELF_BUTTON_PREVIOUS].callback9C = gShelfHandlers[SHELF_HANDLER_PREVIOUS_PAGE];
  shelf->buttons[SHELF_BUTTON_NEXT].callback9C = gShelfHandlers[SHELF_HANDLER_NEXT_PAGE];
  AttachChildToVector_02010eb0(shelf, &shelf->strip);
  AttachChildToVector_02010eb0(shelf, &shelf->buttonList);
  UpdateKeyboardPageArrows(shelf);
  MoveShelfSlotCursor(shelf, shelf->selected);
}
