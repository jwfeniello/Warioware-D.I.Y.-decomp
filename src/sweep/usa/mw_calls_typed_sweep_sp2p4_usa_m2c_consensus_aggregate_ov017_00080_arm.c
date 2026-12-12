/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorObjectGridPanel_021ebf90 ov017_021ebf90_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SeekControlAnimationToEnd target_0200e360
#define ShowControlWithParams target_02012198
#define OpenEditorGridPanel target_021ebca4
#define DrawEditorObjectNameAndShow target_021ec440
#define WriteCanvasToEditTarget target_021f51f4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#include "wwdiy/graphics_editor.h"

extern GraphicsCallback target_020bfc00; /* the empty callback */
extern M2C_UNK target_020c94f4; /* global whose words at 0x10 and 0x138 are set here; meaning unknown */
u32 SeekControlAnimationToEnd(void *);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void OpenEditorGridPanel(GraphicsEditor *);
void DrawEditorObjectNameAndShow(GraphicsEditor *);
void WriteCanvasToEditTarget(GraphicsEditor *);

/* Opens the frame picker grid: writes the canvas back to the edited data,
 * clears the picked animation, opens the grid panel, shows the animation
 * name, finishes the control at 0xC84, shows gridControl and clears its
 * callback, then sets two words of the global at 020c94f4. */
void OpenEditorObjectGridPanel_021ebf90(GraphicsEditor *editor) {
    WriteCanvasToEditTarget(editor);
    editor->pickerAnimation = -1;
    OpenEditorGridPanel(editor);
    DrawEditorObjectNameAndShow(editor);
    SeekControlAnimationToEnd(editor->controlC84);
    ShowControlWithParams(editor->gridControl, 1, 0x10, 1, 1U);
    editor->gridControlCallback = target_020bfc00;
    M2C_FIELD(&target_020c94f4, s32 *, 0x10) = 0x16;
    M2C_FIELD(&target_020c94f4, s32 *, 0x138) = 0x10;
}
