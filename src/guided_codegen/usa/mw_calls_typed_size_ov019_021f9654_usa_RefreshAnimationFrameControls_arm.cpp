/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshAnimationFrameControls ov019_021f9654_usa_RefreshAnimationFrameControls
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define SetObjectAnimationPreviewParams target_02032f98
#define RefreshArtSpeedButtons target_021fb548
#define GetObjectArtFrameCount target_02031458
#define gSaveManager target_021a2d24
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
void SetControlVisibility(EditorSprite *, int), SetObjectAnimationPreviewParams(EditorSprite *, u8 *game, int object, int art, int),
    SetEntryAnimation(EditorControl *, int, int), RefreshArtSpeedButtons(MicrogameEditor *);
/* Byte 0x16 of the art entry: its frame count. */
int GetObjectArtFrameCount(u8 *game, int object, int art);
}

extern "C" {
/* data_021a2d24 + 0x28B2C is CurrentGame (0x021CB850), the game being
 * edited; the relocation names 021a2d24, so it is addressed from there. */
extern u8 gSaveManager[];
}
#define EDITED_GAME (*(u8 **)(gSaveManager + 0x28b2c))
/* controlsFF00[FRAME_BUTTONS + frame] are the four frame buttons. */
#define FRAME_BUTTONS 6
#define FRAMES_PER_ART 4
#define FRAME_USED 0      /* animations of a frame button */
#define FRAME_EMPTY 8
#define FRAME_FIRST 4     /* set on the first frame button afterwards */

/* Shows sprite10ED0 playing the selected object's chosen art with
 * `option` as its playback and artSpeed as its speed, gives the four frame
 * buttons animation 0 for the art's frames and 8 for the others, sets the
 * first one's animation to 4 and refreshes the frame selection. */
extern "C" void RefreshAnimationFrameControls(MicrogameEditor *editor) {
  SetControlVisibility(&editor->sprite10ED0, 1);
  SetObjectAnimationPreviewParams(&editor->sprite10ED0, EDITED_GAME,
                  editor->object, editor->chosenArt, 0);
  editor->sprite10ED0.playback = editor->option;
  editor->sprite10ED0.speedOverride = editor->artSpeed;
  int frames = GetObjectArtFrameCount(EDITED_GAME, editor->object, editor->chosenArt);
  for (int i = 0; i < FRAMES_PER_ART; ++i)
    SetEntryAnimation(&editor->controlsFF00[i + FRAME_BUTTONS], 0, i < frames ? FRAME_USED : FRAME_EMPTY);
  SetEntryAnimation(&editor->controlsFF00[FRAME_BUTTONS], 0, FRAME_FIRST);
  RefreshArtSpeedButtons(editor);
}
