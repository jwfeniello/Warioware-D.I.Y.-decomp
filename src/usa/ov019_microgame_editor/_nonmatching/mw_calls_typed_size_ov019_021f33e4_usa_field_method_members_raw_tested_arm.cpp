/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawWinGroupText ov019_021f33e4_usa_field_method_members_raw
#define CountWinConditions target_0202de9c
#define WriteRuleBits target_0202d610
#define DrawWinConditionGroupText target_021f668c
#define FreeTextStringBuffer target_0200c05c
#define IsWinConditionsLocked target_02206698
#define NNS_G2dTextCanvasInit target_0203734c
#define gSaveManagerHigh target_021cad24
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define CopyClampedBufferRange target_01ff8488
#define InitTextStringBuffer target_0200c034
#define NNS_G2dCharCanvasInitForBG target_0208b098
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

#include "wwdiy/microgame_editor.h"
extern "C" s32 FreeTextStringBuffer(...);
extern "C" s32 CountWinConditions(...);
extern "C" s32 DrawWinConditionGroupText(...);
extern "C" s32 IsWinConditionsLocked(...);
extern "C" u32 * NNS_G2dTextCanvasInit(...);
extern "C" u8 target_021a0a50[];
extern "C" u8 gSaveManagerHigh[];
extern "C" void InitCanvasSurface(...);
extern "C" void FillCanvas(...);
extern "C" void CopyClampedBufferRange(...);
extern "C" void InitTextStringBuffer(...);
extern "C" void WriteRuleBits(...);
extern "C" void NNS_G2dCharCanvasInitForBG(...);

struct Object_0200ea20 {
    void method_0200ea20(s32);
};
#define OFFSET(member) ((int)&((MicrogameEditor *)0)->member)
#define AT(member) ((int)((u8 *)scene) + OFFSET(member))
/* CanvasSurface.data of one of the editor's images. */
#define SURFACE_DATA(image) (*(s32 *)&editor->image[4])
#define CONTROL(member) ((int)&((EditorControl *)0)->member)
#define CONTROL_SIZE 0x170      /* sizeof(EditorControl) */
/* The game being edited. */
#define EDITED_GAME (*(s32 *)(gSaveManagerHigh + 0xb2c))
#define NO_OBJECT 0xf
#define WIN_CONDITIONS 6        /* in a group */

/* The text is drawn on a canvas of 28 tiles (0x380 bytes) a row, images[3].
 * The frame around it is copied from rows of the 32 tiles wide sheet
 * GTCEBParts.NCGR, images[0]: 0 the edges, 39 the first line, 40 a plain
 * line, 23-24 the end of the list, 25-26 and 33-34 the line between two
 * conditions (on the top screen and in the list), 49-50 an empty slot, 44
 * the bottom. */
#define FRAME_ROW(row) ((row) * 0x400)
#define COPY_ROW(row, source) CopyClampedBufferRange((void *)AT(images[3]), (row) * 0x380, SURFACE_DATA(images[0]), source, 0x380)

/* Draws the win conditions of a group as text, three rows a condition
 * ("While the ball switch is ON and ..."), for the top screen or, with
 * `forList`, for the list of the bottom screen, where it also places the
 * ruleItemButtons on the conditions and enables them, with one more button
 * for the first empty slot unless the win conditions are locked. The group
 * comes from the game in the two list views; while a condition is being made
 * (EDITOR_PICK_WIN_CONDITION, EDITOR_WIN_SWITCH_TEST) it is the edited copy
 * with the parts not chosen yet left open. Sets the list scroll to the top
 * and listRows to the rows drawn, at least `rowOffset` + `visibleRows`; both
 * description balloons are hidden first. */
extern "C" void DrawWinGroupText(void *scene, int rowOffset, int visibleRows, int forList)

{
  MicrogameEditor *editor = (MicrogameEditor *)scene;
  int value;
  u32 minRows;
  int height;
  int count;
  int textRow;
  u8 *from;
  u8 *to;
  u32 rows;
  int *rowsUsed;
  int slot;
  int divider;
  int buttonY;
  u8 group [8];
  u32 textCanvas [4];
  u8 charCanvas [24];
  u8 text [76];
  int forListCopy;
  
  count = 6;
  from = (u8 *)AT(editingWinGroup);
  to = group;
  forListCopy = forList;
  do {
    count = count + -1;
    *to = *from;
    from = from + 1;
    to = to + 1;
  } while (count != 0);
  ((Object_0200ea20 *)&editor->control118C8)->method_0200ea20((s32)(0));
  ((Object_0200ea20 *)&editor->control11B10)->method_0200ea20((s32)(0));
  switch(editor->state.current) {
  case EDITOR_WIN_GROUP:
  case EDITOR_WIN_CONDITION:
    count = 6;
    from = group;
    to = (u8 *)(editor->rule * 6 + EDITED_GAME + GAME_WIN_CONDITIONS);
    do {
      count = count + -1;
      *from = *to;
      from = from + 1;
      to = to + 1;
    } while (count != 0);
    break;
  case EDITOR_PICK_WIN_CONDITION:
    /* "When ... switch ...": neither the object nor the test is chosen */
    WriteRuleBits((int)(group + editor->conditionIndex), 0, 4, WIN_UNSET);
    WriteRuleBits((int)(group + editor->conditionIndex), 4, 4, NO_OBJECT);
    break;
  case EDITOR_WIN_SWITCH_TEST:
    WriteRuleBits((int)(group + editor->conditionIndex), 0, 4, WIN_UNSET);
  }
  if (forList != 0) {
    count = 0;
    do {
      value = count * CONTROL_SIZE;
      count = count + 1;
      *(u8 *)((int)((u8 *)scene) + value + OFFSET(ruleItemButtons[0].flags)) = *(u8 *)((int)((u8 *)scene) + value + OFFSET(ruleItemButtons[0].flags)) | CONTROL_BUSY;
    } while (count < 6);
    count = 0;
    do {
      value = (count + 6) * CONTROL_SIZE;
      count = count + 1;
      *(u8 *)((int)((u8 *)scene) + value + OFFSET(ruleItemButtons[0].flags)) = *(u8 *)((int)((u8 *)scene) + value + OFFSET(ruleItemButtons[0].flags)) | CONTROL_BUSY;
    } while (count < 6);
  }
  editor->listScroll = 0;
  editor->listScrollTarget = 0;
  editor->listRows = 0;
  editor->listRowOffset = rowOffset;
  editor->listVisibleRows = visibleRows;
  editor->panel117F0.originY = (short)editor->listScroll * -8;
  editor->panel11A38.originY = (short)editor->listScroll * -8;
  count = CountWinConditions((int)group);
  rows = count * 3 + 4;
  if ((forList != 0) && (value = CountWinConditions((int)group), value < 6)) {
    rows = count * 3 + 8;
  }
  minRows = editor->listRowOffset + editor->listVisibleRows;
  if ((int)rows < (int)minRows) {
    rows = minRows;
  }
  InitCanvasSurface((void *)AT(images[3]), 0x1c, rows);
  FillCanvas((void *)AT(images[3]), 0);
  InitTextStringBuffer(text);
  NNS_G2dCharCanvasInitForBG((int)charCanvas, SURFACE_DATA(images[3]), 0x1c, rows, 4);
  NNS_G2dTextCanvasInit(textCanvas, (int)charCanvas, ((u32)target_021a0a50), 0, 6);
  value = *(int *)AT(listRows);
  *(int *)AT(listRows) = value + 1;
  COPY_ROW(value, FRAME_ROW(0));
  value = *(int *)AT(listRows);
  *(int *)AT(listRows) = value + 1;
  COPY_ROW(value, FRAME_ROW(39));
  buttonY = 0x40;
  value = AT(ruleItemButtons);
  rowsUsed = (int *)AT(listRows);
  slot = 0;
  do {
    textRow = *(int *)AT(listRows);
    height = DrawWinConditionGroupText(scene, 0, group + slot, 0, 0, 0, 0, 0, 0);
    if (1 < height) {
      height = *(int *)AT(listRows);
      *rowsUsed = *rowsUsed + 1;
      COPY_ROW(height, FRAME_ROW(40));
      if (slot == count + -1) {
        height = *(int *)AT(listRows);
        *rowsUsed = *rowsUsed + 1;
        COPY_ROW(height, FRAME_ROW(23));
        height = *(int *)AT(listRows);
        *rowsUsed = *rowsUsed + 1;
        COPY_ROW(height, FRAME_ROW(24));
      }
      else {
        if (forList == 0) {
          divider = 0x19;
        }
        else {
          divider = 0x21;
        }
        height = *(int *)AT(listRows);
        *rowsUsed = *rowsUsed + 1;
        COPY_ROW(height, divider << 10);
        height = *(int *)AT(listRows);
        *rowsUsed = *rowsUsed + 1;
        COPY_ROW(height, FRAME_ROW(divider + 1));
      }
      if (forList != 0) {
        *(u8 *)(value + CONTROL(flags)) = *(u8 *)(value + CONTROL(flags)) & 0x7f /* ~CONTROL_BUSY */;
        *(short *)(value + CONTROL(y)) = (short)buttonY;
        value = value + CONTROL_SIZE;
      }
      buttonY = (buttonY + 0x18) * 0x10000 >> 0x10;
      DrawWinConditionGroupText(scene, 1, group + slot, (int *)textCanvas, 8, (textRow + 1) * 8 + 3, 0,
                          0, 0);
    }
    slot = slot + 1;
  } while (slot < WIN_CONDITIONS);
  if (((forList != 0) && (count = CountWinConditions((int)group), count < 6)) &&
     (count = IsWinConditionsLocked(scene), count == 0)) {
    count = *(int *)AT(listRows);
    *(int *)AT(listRows) = count + 1;
    COPY_ROW(count, FRAME_ROW(40));
    count = *(int *)AT(listRows);
    *(int *)AT(listRows) = count + 1;
    COPY_ROW(count, FRAME_ROW(49));
    count = *(int *)AT(listRows);
    *(int *)AT(listRows) = count + 1;
    COPY_ROW(count, FRAME_ROW(50));
    count = *(int *)AT(listRows);
    *(int *)AT(listRows) = count + 1;
    COPY_ROW(count, FRAME_ROW(40));
    *(u8 *)(value + CONTROL(flags)) = *(u8 *)(value + CONTROL(flags)) & 0x7f /* ~CONTROL_BUSY */;
    *(short *)(value + CONTROL(y)) = (short)buttonY;
  }
  while (count = *(int *)AT(listRows),
        count < editor->listRowOffset + editor->listVisibleRows + -2) {
    COPY_ROW(count, FRAME_ROW(40));
    *(int *)AT(listRows) = *(int *)AT(listRows) + 1;
  }
  *(int *)AT(listRows) = *(int *)AT(listRows) + 1;
  COPY_ROW(count, FRAME_ROW(44));
  count = *(int *)AT(listRows);
  *(int *)AT(listRows) = count + 1;
  COPY_ROW(count, FRAME_ROW(0));
  FreeTextStringBuffer((int)text);
}

