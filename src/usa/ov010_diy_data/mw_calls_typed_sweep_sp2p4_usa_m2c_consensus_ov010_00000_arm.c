/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructDiyData ov010_021de4e0_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructDiyData ov010_021de654_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteDiyData ov010_021de780_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructSprite target_02012898
#define DestructDisplayContainer target_02012908
#define __cxa_vec_cleanup target_020b6020
#define ConstructDisplayContainerB target_0200feb4
#define ConstructSpriteB target_02011758
#define __cxa_vec_ctor target_020b5f70
#define vtable_COData_021e1fa4 target_021e1fa4
#define vtable_COData target_021e2004
#define vtable_COData_021e2074 target_021e2074
#define ReleaseDiyDataResources target_021df424
#define ConstructSceneBase target_02035084
#define DestructSoundPlayer target_02005b70
#define DestructMotion target_0200cd04
#define DestructTilemap target_02008c44
#define DestructSceneBase target_0203553c
#define ConstructDisplayFade target_02011f90
#define ConstructTask target_0200138c
#define OperatorDelete_02002878 target_02002878
#define ConstructTilemap target_02008c18
/* NAMES END */
#include "wwdiy/diy_data.h"

void * DestructDisplayContainer(void *);
/* The vtables: the scene's base-class table (passed to ConstructSceneBase),
 * then the scene's own three: at the start, at the virtual base and at the
 * control (base.control, scene + 0x38). */
extern int target_021e1d14;
extern int vtable_COData_021e1fa4;
extern int vtable_COData;
extern int vtable_COData_021e2074;
int DestructSoundPlayer(void *);
int DestructMotion(void *);
int DestructSprite(void *);
void * DestructTilemap(void *);
void * ConstructDisplayContainerB(void *);
void * ConstructSpriteB(void *);
void * ConstructDisplayFade(void *);
void * ConstructSceneBase(void *, void *);
void * DestructSceneBase(void *, void *);
void ConstructTask(void *);
void OperatorDelete_02002878(void *);
void ConstructTilemap(void *);
void __cxa_vec_ctor(void *, int, int, void *, void *);
void __cxa_vec_cleanup(void *, int, int, void *);
void ReleaseDiyDataResources(DiyData *);

/* The D.I.Y. Data screen's constructor (scene mode 31): builds the scene
 * base, the prompt frame's tilemap, the sprite lists and the fade, and
 * clears the sprite file handles. */
DiyData * ConstructDiyData(DiyData *data) {
    ConstructTask(&data->virtualBaseVtable);
    ConstructSceneBase(data, &target_021e1d14);
    data->base.vtable = &vtable_COData_021e1fa4;
    data->virtualBaseVtable = &vtable_COData_021e2074;
    data->base.control.vtable = &vtable_COData;
    ConstructTilemap(data->windowTilemap);
    ConstructDisplayContainerB(&data->buttonList);
    __cxa_vec_ctor(data->buttons, 2, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&data->statList);
    __cxa_vec_ctor(data->statDigits, DIY_DATA_STAT_DIGITS, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&data->detailList);
    __cxa_vec_ctor(data->detail, DIY_DATA_DETAIL_SPRITES, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&data->gridList);
    __cxa_vec_ctor(data->gridSprites, 3 * DIY_DATA_MEDALS + 1, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&data->pageList);
    __cxa_vec_ctor(data->pageSprites, 3, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayFade(&data->fade);
    data->sprites.files[0] = 0;
    data->sprites.files[1] = 0;
    data->sprites.cells = 0;
    data->sprites.animations = 0;
    return data;
}

/* The destructor: frees the screen's files and message bank
 * (ReleaseDiyDataResources), then destroys the members in the reverse order
 * of the constructor and the scene base. */
DiyData * DestructDiyData(DiyData *data) {
    data->base.vtable = &vtable_COData_021e1fa4;
    data->virtualBaseVtable = &vtable_COData_021e2074;
    data->base.control.vtable = &vtable_COData;
    ReleaseDiyDataResources(data);
    DestructSoundPlayer(data->fade.sound);
    DestructMotion(data->fade.motion);
    __cxa_vec_cleanup(data->pageSprites, 3, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&data->pageList);
    __cxa_vec_cleanup(data->gridSprites, 3 * DIY_DATA_MEDALS + 1, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&data->gridList);
    __cxa_vec_cleanup(data->detail, DIY_DATA_DETAIL_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&data->detailList);
    __cxa_vec_cleanup(data->statDigits, DIY_DATA_STAT_DIGITS, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&data->statList);
    __cxa_vec_cleanup(data->buttons, 2, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&data->buttonList);
    DestructTilemap(data->windowTilemap);
    DestructSceneBase(data, &target_021e1d14);
    return data;
}

/* The same, then frees the scene object (the deleting destructor). */
DiyData * DeleteDiyData(DiyData *data) {
    data->base.vtable = &vtable_COData_021e1fa4;
    data->virtualBaseVtable = &vtable_COData_021e2074;
    data->base.control.vtable = &vtable_COData;
    ReleaseDiyDataResources(data);
    DestructSoundPlayer(data->fade.sound);
    DestructMotion(data->fade.motion);
    __cxa_vec_cleanup(data->pageSprites, 3, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&data->pageList);
    __cxa_vec_cleanup(data->gridSprites, 3 * DIY_DATA_MEDALS + 1, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&data->gridList);
    __cxa_vec_cleanup(data->detail, DIY_DATA_DETAIL_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&data->detailList);
    __cxa_vec_cleanup(data->statDigits, DIY_DATA_STAT_DIGITS, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&data->statList);
    __cxa_vec_cleanup(data->buttons, 2, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&data->buttonList);
    DestructTilemap(data->windowTilemap);
    DestructSceneBase(data, &target_021e1d14);
    OperatorDelete_02002878(data);
    return data;
}
