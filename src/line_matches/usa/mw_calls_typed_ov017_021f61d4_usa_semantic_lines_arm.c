/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveOwnPatternsAndStamps ov017_021f61d4_usa_semantic_lines
#define gSaveManager target_021a2d24
#define WriteChecksummedSaveBlock target_0202c45c_a4
#define gGraphicsEditTarget target_021a2c94
#define gSaveManagerHigh target_021cad24
#define gEditLock target_021a2c24
#define CommitSaveWithWorkerSync target_0202c25c_a1
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern s32 CommitSaveWithWorkerSync(s32);
extern s32 gEditLock; /* edit lock */
extern s32 gGraphicsEditTarget; /* enum GraphicsEditTarget */
extern u8 gSaveManager[]; /* the save data */
extern GraphicsAppState gSaveManagerHigh;
extern void WriteChecksummedSaveBlock(s32, s32, u32 *, u32);

#define PATTERN_SET_BYTES 0xE00
#define STAMP_SET_BYTES 0xB000
#define EDIT_LOCK_3 3

/* Save block of a set: patterns 0-3, stamps 4-7, +1 for a record slot and
 * +2 while the edit lock is 3 (as LoadGraphicsEditorBuffers reads them). */

/* Writes the own patterns and stamps back to their save blocks when they
 * changed (patternsChanged, stampsChanged), marks the save as needed and,
 * when it is, commits it. */
void SaveOwnPatternsAndStamps(GraphicsEditor *editor)
{
  if (editor->patternsChanged != 0) {
    if (gEditLock == EDIT_LOCK_3) {
      if (gGraphicsEditTarget == GRAPHICS_EDIT_RECORD_SLOT) {
        WriteChecksummedSaveBlock(((u32)gSaveManager), 3, (u32 *)editor->patternData, PATTERN_SET_BYTES);
      }
      else {
        WriteChecksummedSaveBlock(((u32)gSaveManager), 2, (u32 *)editor->patternData, PATTERN_SET_BYTES);
      }
    }
    else if (gGraphicsEditTarget == GRAPHICS_EDIT_RECORD_SLOT) {
      WriteChecksummedSaveBlock(((u32)gSaveManager), 1, (u32 *)editor->patternData, PATTERN_SET_BYTES);
    }
    else {
      WriteChecksummedSaveBlock(((u32)gSaveManager), 0, (u32 *)editor->patternData, PATTERN_SET_BYTES);
    }
    editor->patternsChanged = 0;
    gSaveManagerHigh.saveNeeded = 1;
  }
  if (editor->stampsChanged != 0) {
    if (gEditLock == EDIT_LOCK_3) {
      if (gGraphicsEditTarget == GRAPHICS_EDIT_RECORD_SLOT) {
        WriteChecksummedSaveBlock(((u32)gSaveManager), 7, (u32 *)editor->stampData, STAMP_SET_BYTES);
      }
      else {
        WriteChecksummedSaveBlock(((u32)gSaveManager), 6, (u32 *)editor->stampData, STAMP_SET_BYTES);
      }
    }
    else if (gGraphicsEditTarget == GRAPHICS_EDIT_RECORD_SLOT) {
      WriteChecksummedSaveBlock(((u32)gSaveManager), 5, (u32 *)editor->stampData, STAMP_SET_BYTES);
    }
    else {
      WriteChecksummedSaveBlock(((u32)gSaveManager), 4, (u32 *)editor->stampData, STAMP_SET_BYTES);
    }
    editor->stampsChanged = 0;
    gSaveManagerHigh.saveNeeded = 1;
  }
  if (gSaveManagerHigh.saveNeeded == 0) {
    return;
  }
  CommitSaveWithWorkerSync(((u32)gSaveManager));
  return;
}
