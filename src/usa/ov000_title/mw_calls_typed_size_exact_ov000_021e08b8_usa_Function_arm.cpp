/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpTitleScene ov000_021e08b8_usa_Function
#define AddDisplayChild target_02010eb0
#define gBgLayers target_021a0ad0
#define SetControlVisibility target_0200ea20
#define SetRomDirectory target_0200136c
#define UpdateSpriteImageMatrix target_0200a90c
#define LoadCellBankFile target_0200b288
#define LoadAnimationBankFile target_0200b360
#define GetPaletteIndexForTarget target_02007eb0
#define LoadPaletteFile target_02007a58
#define LoadTitlePalette target_021e1d7c
#define LoadObjCharFile target_0200aff0
#define SetTilemapFormatAndSize target_02008ddc
#define CopyWholeTilemap target_02008fac
#define AttachSpriteWidgetToVector target_020114b0
#define str_OpO_NCLR target_021e3458
#define str_OpO_NCGR_P target_021e3464
#define gTitleCallbacks target_021e2a20
#define gScreens target_020c94f4
#define FreeTitleSceneResources target_021e0f54
#define InitializeScenePromptControls target_02035678
#define LoadFile target_02001304
#define NNS_G2dFontInitAuto target_02089fc4
#define LoadMessageBank target_0200c2e0
#define LoadCanvasCharFileWithFormat target_01ff8540
#define LoadScreenTilemap target_02009380
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define QueueCanvasToVram target_01ff87cc
#define ResetBackgroundLayers target_02009b20
#define ClearAllBgLayers target_02009b8c
#define SetSpriteAnimParams target_020118bc
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadScreenSoundGroup target_0200604c
#define str_OrderFont16_NFTR_ov000 target_021e3410
#define gMessageBank target_021a2760
#define str_Menu_Title target_021e3424
#define SetUpTitleScene_data_021e2fec target_021e2fec
#define SetUpTitleScene_data_021e3158 target_021e3158
#define str_Op_NCER target_021e3430
#define str_Op_NANR target_021e3438
#define str_Title_NCER target_021e3440
#define str_Title_NANR target_021e344c
#define SetUpTitleScene_data_021e1ea8 target_021e1ea8
#define gSound target_020ca010
#define gPalettes target_021a0a6c
/* NAMES END */
#include "wwdiy/title_screen.h"
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32;
/* A callback as two words, copied whole. */
struct Pt { u32 v[2]; };
extern "C" {
void FreeTitleSceneResources(void *);
void InitializeScenePromptControls(void *);
void SetRomDirectory(void *);
u32 LoadFile(void *, int);
void NNS_G2dFontInitAuto(void *, u32);
void LoadMessageBank(void *, int);
void LoadCanvasCharFileWithFormat(void *, u32, int, int);
void LoadScreenTilemap(void *, u32, int, int);
u32 LoadCellBankFile(void *, void *, int);
u32 LoadAnimationBankFile(void *, void *, int);
void ResetScreenSettings(void *);
void ApplyDisplaySettings(void *);
int GetPaletteIndexForTarget(int);
void LoadPaletteFile(void *, void *, int);
void LoadTitlePalette(void *, int, int);
void QueueCanvasToVram(void *, int, int);
void LoadObjCharFile(int, void *, int, int);
void ResetBackgroundLayers(void *);
void ClearAllBgLayers(void *);
void SetTilemapFormatAndSize(void *, int, int);
void CopyWholeTilemap(void *, int, void *);
void AttachSpriteWidgetToVector(void *, void *, void *, int, void *, u32, u32, int);
void SetSpriteAnimParams(void *, u32, u32, int);
void SetSpriteAnimationIndex(void *, s16);
void UpdateSpriteImageMatrix(void *);
void AddDisplayChild(void *, void *);
void SetControlVisibility(void *, int);
void LoadScreenSoundGroup(void *, int);
/* The files: str_Common_ov000 "Common" and 021e3424 "Menu/Title" (the
 * folders SetRomDirectory opens), 021e3410 OrderFont16.NFTR, 021e3430
 * and 021e3438 Op.NCER/.NANR, 021e3440 and 021e344c Title.NCER/.NANR,
 * 021e3458 OpO.NCLR, 021e3464 OpO.NCGR.P; 021e2fec the images' character
 * files, 021e3158 the tilemaps. */
extern u8 target_021e3408[], str_OrderFont16_NFTR_ov000[], gMessageBank[], str_Menu_Title[];
extern u32 SetUpTitleScene_data_021e2fec[], SetUpTitleScene_data_021e3158[];
extern u8 str_Op_NCER[], str_Op_NANR[], str_Title_NCER[], str_Title_NANR[];
extern u8 str_OpO_NCLR[], str_OpO_NCGR_P[];
/* data_ov000_021e2110 and 021e1ea8: the layout records of the actors and
 * of the logo sprite. */
extern u8 gTitleCallbacks[], target_021e2110[], SetUpTitleScene_data_021e1ea8[], gSound[];
}
/* The scene as a C++ class: the control at 0x38 is its second base, so a
 * static_cast to it gives the receiver (null stays null), as the retail
 * code computes it. */
struct TitleBytes { u8 bytes[0x38]; };
struct TitleControlBase { u8 x; };
struct TitleClass : TitleBytes, TitleControlBase {};
#define RECEIVER(title) (static_cast<TitleControlBase *>((TitleClass *)(title)))
/* Words of ScreenSettings by byte offset (wwdiy/scene.h names few). */
#define G(screen, offset) (*(u32 *)((u8 *)&gScreens[screen] + (offset)))
#define SET_PRIORITY(n, v) title->actors[n].attributes = (u16)((title->actors[n].attributes & ~SCENE_SPRITE_PRIORITY_MASK) | (v))
/* Byte 0x17 of a sprite's image (0xDF of the sprite): bit 0 is set for
 * the particles and the logo before UpdateSpriteImageMatrix (meaning
 * unknown). */
#define IMAGE_FLAGS 0x17

/* Sets up the whole scene: frees what was loaded, sets up the prompt
 * controls, loads the font, the message bank, the 25 images, the 39
 * tilemaps and both sprite file pairs; sets up both screens' display
 * (both start with BG0 and OBJ), the OBJ palettes and characters and the
 * BG0 layers of both screens from tilemaps 0 and 1; places the widget at
 * the screen centre with TITLE_CALLBACK_SKIP; attaches the actors (all
 * hidden), the 32 particles (animations 3-11, off screen), the logo, the
 * widget, the captions and the fade; and gives some actors priority 3 or
 * 2. */
extern "C" void SetUpTitleScene(TitleScreen *title)
{
    FreeTitleSceneResources(title);
    InitializeScenePromptControls(title);
    SetRomDirectory(target_021e3408);
    title->fontFile = (void *)LoadFile(str_OrderFont16_NFTR_ov000, 0);
    NNS_G2dFontInitAuto(title->font, (u32)title->fontFile);
    LoadMessageBank(gMessageBank, TITLE_MESSAGE_BANK);
    SetRomDirectory(str_Menu_Title);
    for (int i = 0; i < TITLE_IMAGES; i++) LoadCanvasCharFileWithFormat(&title->images[i], SetUpTitleScene_data_021e2fec[i], 0, 1);
    for (int i = 0; i < TITLE_TILEMAPS; i++) LoadScreenTilemap(&title->tilemaps[i], SetUpTitleScene_data_021e3158[i], 0, 0);
    title->sprites[0].files[0] = (void *)LoadCellBankFile(&title->sprites[0].cells, str_Op_NCER, 0);
    title->sprites[0].files[1] = (void *)LoadAnimationBankFile(&title->sprites[0].animations, str_Op_NANR, 0);
    title->sprites[1].files[0] = (void *)LoadCellBankFile(&title->sprites[1].cells, str_Title_NCER, 0);
    title->sprites[1].files[1] = (void *)LoadAnimationBankFile(&title->sprites[1].animations, str_Title_NANR, 0);
    ResetScreenSettings(gScreens);
    G(1, 0x08) = 0; G(1, 0x10) = 0x11; G(1, 0x6c) = 0; G(1, 0x68) = 2; G(1, 0x70) = 2; G(1, 0x64) = 3;
    G(1, 0x14) = 2; G(1, 0x24) = 0; G(1, 0x34) = 0; G(1, 0x50) = 1; G(1, 0x20) = 1; G(1, 0x30) = 5;
    G(1, 0x48) = 3; G(1, 0x60) = 7; G(0, 0x04) = 0; G(0, 0x10) = 0x11; G(0, 0x68) = 2; G(0, 0x70) = 1;
    G(0, 0x6c) = 2; G(0, 0x64) = 3; G(0, 0x14) = 2; G(0, 0x24) = 0; G(0, 0x34) = 0; G(0, 0x4c) = 0;
    G(0, 0x20) = 1; G(0, 0x30) = 6; G(0, 0x48) = 3; G(0, 0x60) = 5;
    ApplyDisplaySettings(gScreens);
    LoadPaletteFile(gPalettes + GetPaletteIndexForTarget(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ), str_OpO_NCLR, 0);
    LoadPaletteFile(gPalettes + GetPaletteIndexForTarget(GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ), str_OpO_NCLR, 0);
    LoadTitlePalette(title, GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, 0);
    LoadTitlePalette(title, GRAPHICS_SUB_ENGINE | GRAPHICS_BG, 0);
    QueueCanvasToVram(title->images, 0x34, 0);
    LoadObjCharFile(GRAPHICS_MAIN_ENGINE, str_OpO_NCGR_P, 0, 1);
    LoadObjCharFile(GRAPHICS_SUB_ENGINE, str_OpO_NCGR_P, 0, 1);
    ResetBackgroundLayers(gBgLayers);
    ClearAllBgLayers(gBgLayers);
    gBgLayers[4].visible = 1;
    gBgLayers[0].visible = 1;
    SetTilemapFormatAndSize(&gSubBg0, 2, 0);
    SetTilemapFormatAndSize(gBgLayers, 2, 0);
    CopyWholeTilemap(&gSubBg0, 0, &title->tilemaps[0]);
    CopyWholeTilemap(gBgLayers, 0, &title->tilemaps[1]);
    gBgLayers[5].visible = 1;
    gBgLayers[1].visible = 1;
    title->widget.receiver = RECEIVER(title);
    title->widget.centerX = 0x80; title->widget.centerY = 0x60; title->widget.center2X = 0x80; title->widget.center2Y = 0x60;
    Pt pt;
    pt.v[0] = *(u32 *)(gTitleCallbacks + TITLE_CALLBACK_SKIP * 8);
    pt.v[1] = *(u32 *)(gTitleCallbacks + TITLE_CALLBACK_SKIP * 8 + 4) - SCENE_CALLBACK_ADJUST;
    *(Pt *)&title->widget.onPress = pt;
    AttachSpriteWidgetToVector(&title->actorList, title->actors, target_021e2110, TITLE_ACTORS, RECEIVER(title), title->sprites[0].cells, title->sprites[0].animations, 0);
    for (int i = 0; i < TITLE_PARTICLES; i++) {
        SceneSprite *sb = &title->particles[i];
        SetSpriteAnimParams(&title->particles[i], title->sprites[0].cells, title->sprites[0].animations, 0);
        SetSpriteAnimationIndex(sb->image, (s16)(i % 9 + 3));
        title->particles[i].target = 0x18;  /* main engine OBJ */
        title->particles[i].x = -0x20;
        title->particles[i].y = -0x20;
        sb->image[IMAGE_FLAGS] = (sb->image[IMAGE_FLAGS] & ~1) | 1;
        UpdateSpriteImageMatrix(sb->image);
        AddDisplayChild(&title->particleList, sb);
    }
    AttachSpriteWidgetToVector(&title->logoList, title->logo, SetUpTitleScene_data_021e1ea8, 1, RECEIVER(title), title->sprites[1].cells, title->sprites[1].animations, 0);
    AddDisplayChild(&title->base.control, &title->actorList);
    AddDisplayChild(&title->base.control, &title->particleList);
    AddDisplayChild(&title->base.control, &title->logoList);
    AddDisplayChild(&title->base.control, &title->widget);
    AddDisplayChild(&title->base.control, &title->captions[0]);
    AddDisplayChild(&title->base.control, &title->captions[1]);
    AddDisplayChild(&title->base.control, &title->fade);
    for (int i = 0; i < TITLE_ACTORS; i++) SetControlVisibility(&title->actors[i], 0);
    SetControlVisibility(&title->particleList, 0);
    SetControlVisibility(&title->logoList, 0);
    SET_PRIORITY(0, 0xc00);
    SET_PRIORITY(29, 0x800);
    SET_PRIORITY(27, 0x800);
    SET_PRIORITY(30, 0x800);
    SET_PRIORITY(31, 0x800);
    SET_PRIORITY(32, 0x800);
    title->logo[0].image[IMAGE_FLAGS] = (title->logo[0].image[IMAGE_FLAGS] & ~1) | 1;
    UpdateSpriteImageMatrix(title->logo[0].image);
    title->captions[0].x = 0x80; title->captions[0].y = 0xb4;
    SetControlVisibility(&title->captions[0], 0);
    title->captions[1].x = 0x80; title->captions[1].y = 0xa0;
    SetControlVisibility(&title->captions[1], 0);
    title->fade.receiver = RECEIVER(title);
    title->fade.flag21 = 1;
    title->sequence.next = 0;
    title->caption = 0;
    LoadScreenSoundGroup(gSound, 0x3d);
}
