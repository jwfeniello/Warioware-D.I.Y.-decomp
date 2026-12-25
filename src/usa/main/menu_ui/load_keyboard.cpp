#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
extern "C" {
extern u8 str_Menu_Misc_020c1bc8[], str_KBO_NCGR[], str_KB_NCER[], str_KB_NANR[], gDmaQueue[];
extern SceneCallback gKeyboardHandlers[8];
int LoadCellBankFile(void *, u8 *, int), LoadAnimationBankFile(void *, u8 *, int);
int GetSpriteTileNumber(void *);
u8 *GetGraphicsTileBase(int);
void ReleaseKeyboardSprites(Keyboard *);
void SetRomDirectory(u8 *);
void LoadObjCharFile(int, u8 *, int, int);
void SetSpriteAnimParams(MenuSprite *, int, int, int);
void SetSpriteAnimationIndex(void *, short);
int AddDisplayChild(void *, MenuSprite *);
void SetSlideOutRightAndPark(MenuSprite *, int), SetSlideOutLeftAndPark(MenuSprite *, int), SetSlideOutDownAndPark(MenuSprite *, int);
void SetControlVisibility(MenuSprite *, int);
void InitCanvasSurface(CanvasSurface *, int, int);
void FlushAndDmaCopy(u8 *, u8 *, void *, int, int);
void DrawKeyboardKeys(Keyboard *);
void LayoutKeyboard(Keyboard *, int, int, int, int);
}
#pragma always_inline on
/* Gives a sprite the keyboard's cells and animations, its tiles from firstTile. */
#define USE_SPRITES(sprite) \
  SetSpriteAnimParams(sprite, keyboard->sprites.cells, keyboard->sprites.animations, firstTile)
static inline void SetAnimation(MenuSprite *sprite, int animation) {
  SetSpriteAnimationIndex(sprite->image, animation);
}
/* Copies the 16 x 16 key background `sprite` shows out of VRAM. */
static inline void CopyKeyFace(CanvasSurface *image, MenuSprite *sprite) {
  int tile = GetSpriteTileNumber(sprite->image);
  InitCanvasSurface(image, 2, 2);
  u8 *tiles = GetGraphicsTileBase(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ) + tile * SCENE_OBJ_TILE_BYTES;
  FlushAndDmaCopy(gDmaQueue, tiles, image->pixels, 128, 1);
}

/* Loads the keyboard's files (character file to main OBJ VRAM at
 * `firstTile`, cells and animations) and sets up all its sprites: place, touch
 * area, id and press handler of the 65 keys, the three page tabs, backspace,
 * OK, cancel and random (hidden), the 36 text cells and the cursor. Copies
 * the two key backgrounds out of VRAM for drawing on them, draws the keys
 * and lays out the text of `length` cells at (x, y) (LayoutKeyboard). */
extern "C" void LoadKeyboard(Keyboard *keyboard, int firstTile, int length, int x, int y) {
  ReleaseKeyboardSprites(keyboard);
  keyboard->page = 0;
  keyboard->confirmed = 0;
  keyboard->cancelled = 0;
  SetRomDirectory(str_Menu_Misc_020c1bc8);
  LoadObjCharFile(16, str_KBO_NCGR, firstTile * 128, 0);
  keyboard->sprites.files[0] = (void *)LoadCellBankFile(&keyboard->sprites.cells, str_KB_NCER, 0);
  keyboard->sprites.files[1] = (void *)LoadAnimationBankFile(&keyboard->sprites.animations, str_KB_NANR, 0);
  for (int i = 0; i < KEYBOARD_KEYS; i++) {
    USE_SPRITES(&keyboard->keys[i]);
    SetAnimation(&keyboard->keys[i], KEYBOARD_ANIM_KEY + i);
    keyboard->keys[i].x = 44 + i % 13 * 16;
    keyboard->keys[i].y = 84 + i / 13 * 16;
    keyboard->keys[i].touchWidth = 8;
    keyboard->keys[i].touchHeight = 8;
    keyboard->keys[i].id = i;
    keyboard->keys[i].receiver = keyboard;
    keyboard->keys[i].press = gKeyboardHandlers[KEYBOARD_HANDLER_KEY];
    AddDisplayChild(keyboard, &keyboard->keys[i]);
  }
  for (int i = 0; i < KEYBOARD_PAGES; i++) {
    USE_SPRITES(&keyboard->pageTabs[i]);
    keyboard->pageTabs[i].x = 21;
    keyboard->pageTabs[i].y = 91 + i * 16;
    keyboard->pageTabs[i].touchWidth = 12;
    keyboard->pageTabs[i].touchHeight = 8;
    keyboard->pageTabs[i].id = i;
    keyboard->pageTabs[i].receiver = keyboard;
    keyboard->pageTabs[i].press = gKeyboardHandlers[KEYBOARD_HANDLER_PAGE];
    AddDisplayChild(keyboard, &keyboard->pageTabs[i]);
  }
  USE_SPRITES(&keyboard->backspaceButton);
  SetSpriteAnimationIndex(keyboard->backspaceButton.image, KEYBOARD_ANIM_BACKSPACE);
  keyboard->backspaceButton.touchWidth = 12;
  keyboard->backspaceButton.touchHeight = 8;
  keyboard->backspaceButton.receiver = keyboard;
  keyboard->backspaceButton.press = gKeyboardHandlers[KEYBOARD_HANDLER_BACKSPACE];
  AddDisplayChild(keyboard, &keyboard->backspaceButton);
  USE_SPRITES(&keyboard->okButton);
  SetSpriteAnimationIndex(keyboard->okButton.image, keyboard->okAnimation);
  keyboard->okButton.x = 234;
  keyboard->okButton.y = 181;
  SetSlideOutRightAndPark(&keyboard->okButton, 48);
  keyboard->okButton.touchWidth = 18;
  keyboard->okButton.touchHeight = 8;
  keyboard->okButton.receiver = keyboard;
  keyboard->okButton.press = gKeyboardHandlers[KEYBOARD_HANDLER_OK];
  AddDisplayChild(keyboard, &keyboard->okButton);
  USE_SPRITES(&keyboard->cancelButton);
  SetSpriteAnimationIndex(keyboard->cancelButton.image, keyboard->cancelAnimation);
  keyboard->cancelButton.x = 22;
  keyboard->cancelButton.y = 181;
  SetSlideOutLeftAndPark(&keyboard->cancelButton, 48);
  keyboard->cancelButton.touchWidth = 18;
  keyboard->cancelButton.touchHeight = 8;
  keyboard->cancelButton.receiver = keyboard;
  keyboard->cancelButton.press = gKeyboardHandlers[KEYBOARD_HANDLER_CANCEL];
  AddDisplayChild(keyboard, &keyboard->cancelButton);
  USE_SPRITES(&keyboard->randomButton);
  SetSpriteAnimationIndex(keyboard->randomButton.image, KEYBOARD_ANIM_RANDOM);
  keyboard->randomButton.x = 128;
  keyboard->randomButton.y = 181;
  SetSlideOutDownAndPark(&keyboard->randomButton, 48);
  keyboard->randomButton.touchWidth = 24;
  keyboard->randomButton.touchHeight = 8;
  keyboard->randomButton.receiver = keyboard;
  keyboard->randomButton.press = gKeyboardHandlers[KEYBOARD_HANDLER_RANDOM];
  SetControlVisibility(&keyboard->randomButton, 0);
  AddDisplayChild(keyboard, &keyboard->randomButton);
  for (int i = 0; i < KEYBOARD_CELLS; i++) {
    USE_SPRITES(&keyboard->cells[i]);
    SetAnimation(&keyboard->cells[i], KEYBOARD_ANIM_CELL + i);
    keyboard->cells[i].touchWidth = 8;
    keyboard->cells[i].touchHeight = 8;
    keyboard->cells[i].receiver = keyboard;
    keyboard->cells[i].press = gKeyboardHandlers[KEYBOARD_HANDLER_CELL];
    keyboard->cells[i].id = i;
    AddDisplayChild(keyboard, &keyboard->cells[i]);
  }
  USE_SPRITES(&keyboard->cursor);
  SetSpriteAnimationIndex(keyboard->cursor.image, KEYBOARD_ANIM_CURSOR);
  keyboard->cursor.x = x + keyboard->cursorIndex * 16;
  keyboard->cursor.y = y;
  AddDisplayChild(keyboard, &keyboard->cursor);
  USE_SPRITES(&keyboard->keyFaceSprite);
  SetSpriteAnimationIndex(keyboard->keyFaceSprite.image, KEYBOARD_ANIM_FACE);
  USE_SPRITES(&keyboard->keyFacePressedSprite);
  SetSpriteAnimationIndex(keyboard->keyFacePressedSprite.image, KEYBOARD_ANIM_FACE_PRESSED);
  CopyKeyFace(&keyboard->keyFace, &keyboard->keyFaceSprite);
  CopyKeyFace(&keyboard->keyFacePressed, &keyboard->keyFacePressedSprite);
  DrawKeyboardKeys(keyboard);
  LayoutKeyboard(keyboard, keyboard->layout, length, x, y);
}
