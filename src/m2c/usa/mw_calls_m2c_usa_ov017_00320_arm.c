/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaySoundEffect24 ov017_021fcca0_usa_m2c
#define MarkField10Dirty_021fd0d4 ov017_021fd0d4_usa_m2c
#define DrawObjectFrameTilePreview ov017_021fe128_usa_m2c
#define ClearFlagAndRefresh_021fc49c ov017_021fc49c_usa_m2c
#define RefreshGraphicsView ov017_021fca38_usa_m2c
#define EnterGraphicsSceneMode ov017_021fd0e4_usa_m2c
#define RefreshObjectFramePreview ov017_021fca50_usa_m2c
#define DrawObjectTileCostSummary target_021fc968
#define WritePackedTileRegion target_01ff8bc4
#define RequestSceneMode target_02002298
#define SetSceneDirtyFlag target_020022b0
#define PlaySoundEffect target_02005ba4
#define UploadSpriteTilesToVram target_020087c8
#define OpenFrameSizePicker target_021fd7f8
#define GetObjectFrameTiles_02031498 target_02031498
#define GetSpriteTileNumber target_0200aa84
#define GetObjectAnimationCapacity target_02031200
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

void WritePackedTileRegion();
void RequestSceneMode();
void SetSceneDirtyFlag();
void PlaySoundEffect();
void UploadSpriteTilesToVram();
void DrawObjectTileCostSummary();
void OpenFrameSizePicker();
extern GraphicsAppState target_021cad24;
extern s32 target_021a2ba0; /* animation chosen on the object screen */
extern s32 target_021a2bcc; /* object the paint screen edits */
extern s32 target_021a2c64; /* object chosen on the object screen */
extern s32 target_021a2c88; /* frame the paint screen edits */
extern s32 target_021a2c8c; /* animation the paint screen edits */
extern s32 target_021a2c94; /* enum GraphicsEditTarget */
s32 GetObjectFrameTiles_02031498();
u16 GetSpriteTileNumber();
u32 GetObjectAnimationCapacity();

/* Plays sound effect 0x24. */
void PlaySoundEffect24(GraphicsObjectMenu *menu) {
    PlaySoundEffect(&menu->soundEffects, 0x24);
}

void MarkField10Dirty_021fd0d4(GraphicsObjectMenu *menu) {
    SetSceneDirtyFlag(menu->sceneManager);
}

/* Unpacks the tiles of one frame of an object animation into image and
 * uploads them to the sprite tiles of widget (128 bytes per tile number; the
 * shift pair keeps the 16-bit tile number as the retail code does). Does
 * nothing without a widget. */
void DrawObjectFrameTilePreview(GraphicsWidget *widget, GraphicsSurface *image, s32 object, s32 animation, s32 frame) {
    if (widget == 0) {
        return;
    }
    WritePackedTileRegion(image, GetObjectFrameTiles_02031498(target_021cad24.game, object, animation, frame));
    UploadSpriteTilesToVram(GRAPHICS_SPRITE_VRAM, image->pixels, (u32) (GetSpriteTileNumber(widget->image) << 0x10) >> 9, image->size, 0);
}

/* Animation end callback: clears the busy flag and opens the frame size
 * picker. */
void ClearFlagAndRefresh_021fc49c(GraphicsObjectMenu *menu) {
    menu->controlFlags &= ~GRAPHICS_SCENE_BUSY;
    OpenFrameSizePicker(menu);
}

/* Shows the free object tiles minus frameCost (the cost of one more frame). */
void RefreshGraphicsView(GraphicsObjectMenu *menu) {
    DrawObjectTileCostSummary(menu, 1, menu->frameCost);
}

/* Switches to the paint screen (scene 0xB) to edit frame 0 of the chosen
 * object and animation. */
void EnterGraphicsSceneMode(GraphicsObjectMenu *menu) {
    RequestSceneMode(menu->sceneManager, 0xB);
    target_021a2c94 = GRAPHICS_EDIT_OBJECT;
    target_021a2bcc = target_021a2c64;
    target_021a2c8c = target_021a2ba0;
    target_021a2c88 = 0;
}

/* Shows the free object tiles plus the tiles the chosen animation uses. */
void RefreshObjectFramePreview(GraphicsObjectMenu *menu) {
    DrawObjectTileCostSummary(menu, 0, GetObjectAnimationCapacity(target_021cad24.game, target_021a2c64, menu->animation));
}
