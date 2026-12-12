/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorArtNames ov019_021f6e88_usa_RefreshEditorObjectNames
#define HasObjectAnimationFrames target_0203099c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define GetObjectArtName target_02031018
#define DrawSpriteText_020376c4 target_020376c4
#define gSaveManager target_021a2d24
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern u8 gMessageBank[];
u8 *GetMessageString(u8 *, int), *GetObjectArtName(u8 *game, int object, int art);
int HasObjectAnimationFrames(u8 *game, int object, int art);
void DrawSpriteText_020376c4(EditorControl *, u8 *, int);
}

extern "C" {
/* data_021a2d24 + 0x28B2C is CurrentGame (0x021CB850), the game being
 * edited; the relocation names 021a2d24, so it is addressed from there. */
extern u8 gSaveManager[];
}
#define EDITED_GAME (*(u8 **)(gSaveManager + 0x28b2c))
#define ARTS_PER_OBJECT 4
/* artButtons[ART_NAME_LABELS + art] show the names of the arts. */
#define ART_NAME_LABELS 28

/* Draws the name of each of the selected object's four arts on
 * artButtons[28 + art] (third argument 14): the art's name when it has
 * frames (HasObjectAnimationFrames), else message 36. */
extern "C" void RefreshEditorArtNames(MicrogameEditor *editor) {
  for (int i = 0; i < ARTS_PER_OBJECT; ++i) {
    u8 *name = GetMessageString(gMessageBank, 36);
    if (HasObjectAnimationFrames(EDITED_GAME, editor->object, i))
      name = GetObjectArtName(EDITED_GAME, editor->object, i);
    DrawSpriteText_020376c4(&editor->artButtons[i + ART_NAME_LABELS], name, 14);
  }
}
