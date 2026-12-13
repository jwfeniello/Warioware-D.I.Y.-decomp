/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadOwnPatternsAndStamps ov017_021f605c_usa_LoadGraphicsEditorBuffers
#define gSaveManager target_021a2d24
#define LoadAndVerifyGraphicsBuffer target_0202b510
#define gGraphicsEditTarget target_021a2c94
#define FreeHeapLocked target_0200274c
#define AllocWithFlags target_02002730
#define gEditLock target_021a2c24
/* NAMES END */

typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
void FreeHeapLocked(void *), LoadAndVerifyGraphicsBuffer(u8 *, int, void *, int);
void *AllocWithFlags(int, int);
extern u8 gSaveManager[];
extern int gEditLock; /* edit lock */
extern int gGraphicsEditTarget; /* enum GraphicsEditTarget */
}

#define BLOCK_BYTES 0x10000
#define PATTERN_SET_BYTES 0xE00   /* 28 patterns of 0x80 bytes: two pages of 14 */
#define STAMP_SET_BYTES 0xB000    /* 22 stamps of 0x800 bytes: two pages of 11 */
#define EDIT_LOCK_3 3             /* picks other sets; meaning not known */

/* Allocates patternData and stampData (64 KB each) and fills them with the
 * own patterns (entry 0-3 of gSaveManager) and own stamps (entry 4-7):
 * +1 for a record slot, +2 while the edit lock is 3. */
extern "C" void LoadOwnPatternsAndStamps(GraphicsEditor *editor) {
  if (editor->patternData) {
    FreeHeapLocked(editor->patternData);
    editor->patternData = 0;
  }
  if (editor->stampData) {
    FreeHeapLocked(editor->stampData);
    editor->stampData = 0;
  }
  editor->patternData = AllocWithFlags(BLOCK_BYTES, 1);
  editor->stampData = AllocWithFlags(BLOCK_BYTES, 1);
  if (gEditLock == EDIT_LOCK_3) {
    if (gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL)
      LoadAndVerifyGraphicsBuffer(gSaveManager, 3, editor->patternData, PATTERN_SET_BYTES);
    else
      LoadAndVerifyGraphicsBuffer(gSaveManager, 2, editor->patternData, PATTERN_SET_BYTES);
  } else {
    if (gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL)
      LoadAndVerifyGraphicsBuffer(gSaveManager, 1, editor->patternData, PATTERN_SET_BYTES);
    else
      LoadAndVerifyGraphicsBuffer(gSaveManager, 0, editor->patternData, PATTERN_SET_BYTES);
  }
  if (gEditLock == EDIT_LOCK_3) {
    if (gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL)
      LoadAndVerifyGraphicsBuffer(gSaveManager, 7, editor->stampData, STAMP_SET_BYTES);
    else
      LoadAndVerifyGraphicsBuffer(gSaveManager, 6, editor->stampData, STAMP_SET_BYTES);
  } else {
    if (gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL)
      LoadAndVerifyGraphicsBuffer(gSaveManager, 5, editor->stampData, STAMP_SET_BYTES);
    else
      LoadAndVerifyGraphicsBuffer(gSaveManager, 4, editor->stampData, STAMP_SET_BYTES);
  }
}
