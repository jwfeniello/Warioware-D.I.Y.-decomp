/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructDiyData ov010_021de4e0_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructDiyData ov010_021de654_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteDiyData ov010_021de780_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define DestroyArray target_020b6020
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define ConstructArrayElements target_020b5f70
#define ReleaseDiyDataResources target_021df424
#define ConstructSceneBase target_02035084
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructTilemap target_02008c44
#define DestructSceneBase target_0203553c
#define ConstructListControl target_02011f90
#define ConstructResourceHandle target_0200138c
#define OperatorDelete_02002878 target_02002878
#define ConstructTilemap target_02008c18
/* NAMES END */
#include "wwdiy/diy_data.h"

void * DestructWidgetList_02012908(void *);
/* The vtables: the scene's base-class table (passed to ConstructSceneBase),
 * then the scene's own three: at the start, at the virtual base and at the
 * control (base.control, scene + 0x38). */
extern int target_021e1d14;
extern int target_021e1fa4;
extern int target_021e2004;
extern int target_021e2074;
int DestroySoundHandle(void *);
int DestroyMemberAt20(void *);
int DestructWidget_02012898(void *);
void * DestructTilemap(void *);
void * ConstructMenuControlBaseB(void *);
void * ConstructWidgetList_02011758(void *);
void * ConstructListControl(void *);
void * ConstructSceneBase(void *, void *);
void * DestructSceneBase(void *, void *);
void ConstructResourceHandle(void *);
void OperatorDelete_02002878(void *);
void ConstructTilemap(void *);
void ConstructArrayElements(void *, int, int, void *, void *);
void DestroyArray(void *, int, int, void *);
void ReleaseDiyDataResources(DiyData *);

/* The D.I.Y. Data screen's constructor (scene mode 31): builds the scene
 * base, the prompt frame's tilemap, the sprite lists and the fade, and
 * clears the sprite file handles. */
DiyData * ConstructDiyData(DiyData *data) {
    ConstructResourceHandle(&data->virtualBaseVtable);
    ConstructSceneBase(data, &target_021e1d14);
    data->base.vtable = &target_021e1fa4;
    data->virtualBaseVtable = &target_021e2074;
    data->base.control.vtable = &target_021e2004;
    ConstructTilemap(data->windowTilemap);
    ConstructMenuControlBaseB(&data->buttonList);
    ConstructArrayElements(data->buttons, 2, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&data->statList);
    ConstructArrayElements(data->statDigits, DIY_DATA_STAT_DIGITS, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&data->detailList);
    ConstructArrayElements(data->detail, DIY_DATA_DETAIL_SPRITES, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&data->gridList);
    ConstructArrayElements(data->gridSprites, 3 * DIY_DATA_MEDALS + 1, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&data->pageList);
    ConstructArrayElements(data->pageSprites, 3, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructListControl(&data->fade);
    data->sprites.files[0] = 0;
    data->sprites.files[1] = 0;
    data->sprites.palette = 0;
    data->sprites.characters = 0;
    return data;
}

/* The destructor: frees the screen's files and message bank
 * (ReleaseDiyDataResources), then destroys the members in the reverse order
 * of the constructor and the scene base. */
DiyData * DestructDiyData(DiyData *data) {
    data->base.vtable = &target_021e1fa4;
    data->virtualBaseVtable = &target_021e2074;
    data->base.control.vtable = &target_021e2004;
    ReleaseDiyDataResources(data);
    DestroySoundHandle(data->fade.sound);
    DestroyMemberAt20(data->fade.motion);
    DestroyArray(data->pageSprites, 3, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&data->pageList);
    DestroyArray(data->gridSprites, 3 * DIY_DATA_MEDALS + 1, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&data->gridList);
    DestroyArray(data->detail, DIY_DATA_DETAIL_SPRITES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&data->detailList);
    DestroyArray(data->statDigits, DIY_DATA_STAT_DIGITS, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&data->statList);
    DestroyArray(data->buttons, 2, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&data->buttonList);
    DestructTilemap(data->windowTilemap);
    DestructSceneBase(data, &target_021e1d14);
    return data;
}

/* The same, then frees the scene object (the deleting destructor). */
DiyData * DeleteDiyData(DiyData *data) {
    data->base.vtable = &target_021e1fa4;
    data->virtualBaseVtable = &target_021e2074;
    data->base.control.vtable = &target_021e2004;
    ReleaseDiyDataResources(data);
    DestroySoundHandle(data->fade.sound);
    DestroyMemberAt20(data->fade.motion);
    DestroyArray(data->pageSprites, 3, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&data->pageList);
    DestroyArray(data->gridSprites, 3 * DIY_DATA_MEDALS + 1, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&data->gridList);
    DestroyArray(data->detail, DIY_DATA_DETAIL_SPRITES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&data->detailList);
    DestroyArray(data->statDigits, DIY_DATA_STAT_DIGITS, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&data->statList);
    DestroyArray(data->buttons, 2, sizeof(MenuSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&data->buttonList);
    DestructTilemap(data->windowTilemap);
    DestructSceneBase(data, &target_021e1d14);
    OperatorDelete_02002878(data);
    return data;
}
