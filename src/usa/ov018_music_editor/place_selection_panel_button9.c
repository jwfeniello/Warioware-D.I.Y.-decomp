typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

 PlaceDisplayObject();
 SetSlideOutRight();
extern s16 PlaceSelectionPanelButton9_data_02208998[]; /* layout table; 0x42 and 0x44 hold the x and y used here */

/* Places selection panel button widgets314C[9] at its layout position,
 * offsets it by 32 px in x and clears bit 0 of its motionFlags. */
void PlaceSelectionPanelButton9(NoteEditor *editor) {
    PlaceDisplayObject(&editor->widgets314C[9], PlaceSelectionPanelButton9_data_02208998[0x42 / 2], PlaceSelectionPanelButton9_data_02208998[0x44 / 2]);
    SetSlideOutRight(&editor->widgets314C[9], 0x20);
    editor->widgets314C[9].motionFlags = (u8) (editor->widgets314C[9].motionFlags & ~1);
}
