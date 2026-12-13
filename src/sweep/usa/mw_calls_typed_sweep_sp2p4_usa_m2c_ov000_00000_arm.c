/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructTitleScene ov000_021de508_usa_m2c_sweep_sp2p4_byte
#define ConstructArrayElements target_020b5f70
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define DestructWidget_02012898 target_02012898
#define ConstructTitleCaption target_021de4e0
#define ConstructResourceHandle target_0200138c
#define ClearSequenceCounter target_02001c34
#define ConstructWidget_0200dcd0 target_0200dcd0
#define ConstructListControl target_02011f90
#define ConstructSceneBase target_02035084
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define ConstructTilemap target_02008c18
#define DestructTilemap target_02008c44
/* NAMES END */
#include "wwdiy/title_screen.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

/* Declared without prototypes, as in the matched code. */
 ConstructResourceHandle();
 ClearSequenceCounter();
 ConstructWidget_0200dcd0();
 ConstructMenuControlBaseB();
 ConstructListControl();
 ConstructSceneBase();
 ConstructArrayElements();
 ConstructTitleCaption();
extern M2C_UNK ConstructImageBuffer;
extern M2C_UNK DestructImageBuffer;
extern M2C_UNK ConstructTilemap;
extern M2C_UNK DestructTilemap;
extern M2C_UNK ConstructWidgetList_02011758;
extern M2C_UNK DestructWidget_02012898;
/* The vtables: see DestructScene_ov000. */
extern M2C_UNK target_021e2a34;
extern M2C_UNK target_021e3200;
extern M2C_UNK target_021e3260;
extern M2C_UNK target_021e32d0;

/* The title scene's constructor (scene mode 1): builds the scene base and
 * the members, clears the sequence and the file pointers. */
void * ConstructTitleScene(TitleScreen *title) {
    ConstructResourceHandle(&title->virtualBaseVtable);
    ConstructSceneBase(title, &target_021e2a34);
    *(M2C_UNK **)&title->base.vtable = &target_021e3200;
    *(M2C_UNK **)&title->virtualBaseVtable = &target_021e32d0;
    *(M2C_UNK **)&title->base.control.vtable = &target_021e3260;
    ConstructArrayElements(title->images, TITLE_IMAGES, sizeof(CanvasSurface), &ConstructImageBuffer, &DestructImageBuffer);
    ConstructArrayElements(title->tilemaps, TITLE_TILEMAPS, sizeof(TitleTilemap), &ConstructTilemap, &DestructTilemap);
    ConstructMenuControlBaseB(&title->actorList);
    ConstructArrayElements(title->actors, TITLE_ACTORS, sizeof(SceneSprite), &ConstructWidgetList_02011758, &DestructWidget_02012898);
    ConstructMenuControlBaseB(&title->particleList);
    ConstructArrayElements(title->particles, TITLE_PARTICLES, sizeof(SceneSprite), &ConstructWidgetList_02011758, &DestructWidget_02012898);
    ConstructMenuControlBaseB(&title->logoList);
    ConstructArrayElements(title->logo, 1, sizeof(SceneSprite), &ConstructWidgetList_02011758, &DestructWidget_02012898);
    ConstructWidget_0200dcd0(&title->widget);
    ConstructListControl(&title->fade);
    ConstructTitleCaption(&title->captions[0]);
    ConstructTitleCaption(&title->captions[1]);
    ClearSequenceCounter(&title->sequence);
    title->sprites[0].files[0] = 0;
    title->sprites[0].files[1] = 0;
    title->sprites[0].palette = 0;
    title->sprites[0].characters = 0;
    title->sprites[1].files[0] = 0;
    title->sprites[1].files[1] = 0;
    title->sprites[1].palette = 0;
    title->sprites[1].characters = 0;
    title->fontFile = 0;
    return title;
}
