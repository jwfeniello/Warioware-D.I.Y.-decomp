/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorGridPanel ov017_021ebca4_usa_OpenEditorGridPanel
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define SetControlPositionAndRefresh target_0200ef44
#define FillTilemapRange target_02008e20
#define DrawEditorPromptBackground target_02038ca0
#define RefreshGraphicsSelectionPreviews target_021f45f0
#define RefreshGraphicsFramePreviews target_021f489c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/graphics_editor.h"

extern "C" {
extern MemberCallbackRecord target_02202600[];
extern u8 target_021a0af8[]; /* a tilemap, cleared here */
void SetControlVisibility(void *, int), SetEntryAnimation(GraphicsWidget *, int, int),
    SetControlPositionAndRefresh(GraphicsWidgetList *, int, int), FillTilemapRange(u8 *, int),
    DrawEditorPromptBackground(GraphicsEditor *, GraphicsSurface *, int), RefreshGraphicsSelectionPreviews(GraphicsEditor *),
    RefreshGraphicsFramePreviews(GraphicsEditor *, int);
}

/* Opens the frame picker at its first stage, picking an animation (called
 * by 021ebf90 and 021ec020, entries 117 and 70 of the callback table): hides the
 * tool, option, colour and page groups, the main buttons, frame panel,
 * object widgets, playerList and the tool panel; shows the picker lists and
 * picker widgets [0]-[32]; makes [33] go on to the frames
 * (ResetGraphicsSelectionPanel, entry 86) and [34] close the picker
 * (StartFadeAndSetCursor_021ec3d4, entry 39); places the two picker lists,
 * clears the tilemap at 021a0af8, shows the control at 0xC84 with message
 * 0xE001B on promptImages[0], refreshes the previews and clears
 * GRAPHICS_SCENE_BUSY. */
extern "C" void OpenEditorGridPanel(GraphicsEditor *editor) {
  SetControlVisibility(&editor->toolGroup, 0);
  SetControlVisibility(&editor->shapeGroup, 0);
  SetControlVisibility(&editor->stampCategoryGroup, 0);
  SetControlVisibility(&editor->textOptionGroup, 0);
  SetControlVisibility(&editor->selectionOptionGroup, 0);
  SetControlVisibility(&editor->tool9OptionGroup, 0);
  SetControlVisibility(&editor->colorGroup, 0);
  SetControlVisibility(&editor->colorMark, 0);
  SetControlVisibility(&editor->pageItemGroup, 0);
  SetControlVisibility(&editor->pageItemMark, 0);
  SetControlVisibility(&editor->buttonList, 0);
  SetControlVisibility(&editor->frameList, 0);
  SetControlVisibility(&editor->toolCursors[0], 0);
  SetControlVisibility(&editor->toolCursors[1], 0);
  SetControlVisibility(&editor->playerList, 0);
  SetControlVisibility(&editor->toolPanel[0], 0);
  SetControlVisibility(&editor->toolPanel[1], 0);
  SetControlVisibility(&editor->toolPanel[2], 0);
  SetControlVisibility(&editor->toolPanel[3], 0);
  SetControlVisibility(&editor->toolPanel[4], 0);
  SetControlVisibility(&editor->toolPanel[5], 0);
  SetControlVisibility(&editor->toolPanel[6], 0);
  SetControlVisibility(&editor->pickerList, 1);
  SetControlVisibility(&editor->pickerAnimationPanel, 1);
  /* [0]-[32], the cursor included: i < 33 compiles differently. */
  for (int i = 0; i <= PICKER_CURSOR; i++)
    SetControlVisibility(&editor->pickerWidgets[i], 1);
  MemberCallbackRecord cb0 = target_02202600[86];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)&editor->pickerWidgets[PICKER_OK_BUTTON].pressCallback = cb0;
  MemberCallbackRecord cb1 = target_02202600[39];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)&editor->pickerWidgets[PICKER_BACK_BUTTON].pressCallback = cb1;
  SetEntryAnimation(&editor->pickerWidgets[PICKER_OK_BUTTON], 0, 0);
  SetControlVisibility(&editor->pickerWidgets[PICKER_OK_BUTTON], 1);
  SetControlVisibility(&editor->pickerWidgets[PICKER_CURSOR], 1);
  SetControlVisibility(&editor->pickerFramePanel, 1);
  SetEntryAnimation(&editor->pickerWidgets[PICKER_BACK_BUTTON], 0, 0);
  SetControlPositionAndRefresh(&editor->pickerAnimationPanel, 0, 0);
  SetControlPositionAndRefresh(&editor->pickerFramePanel, -22, -192);
  FillTilemapRange(target_021a0af8, 0);
  SetControlVisibility(editor->controlC84, 1);
  DrawEditorPromptBackground(editor, &editor->promptImages[0], GetMessageString(gMessageBank, 0xe001b));
  RefreshGraphicsSelectionPreviews(editor);
  RefreshGraphicsFramePreviews(editor, 0);
  editor->controlFlags &= ~GRAPHICS_SCENE_BUSY;
}
