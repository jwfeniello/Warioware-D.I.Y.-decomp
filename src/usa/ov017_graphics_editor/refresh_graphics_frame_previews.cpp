typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;

#include "wwdiy/canvas.h"
#include "wwdiy/graphics_editor.h"
#include "wwdiy/save_access.h"

extern "C" {
extern int gGraphicsEditObject, gGraphicsEditAnimation, gGraphicsEditFrame;
int GetObjectSize(u8 *game, int object);
int GetObjectArtFrameCount(u8 *game, int object, int art);
u8 *GetObjectFrameTiles_02031498(u8 *game, int object, int art, int frame);
void ConstructImageBuffer(CanvasSurface *), DestructImageBuffer(CanvasSurface *);
void InitObjectFrameCanvas(CanvasSurface *, unsigned size);
void ReadPackedTileRegion(CanvasSurface *, u8 *packed);
void WritePackedTileRegion(CanvasSurface *, u8 *packed);
u8 *AllocWithFlags(unsigned size, int clear);
void FreeHeapLocked(void *block);
void CopyToVram(int target, u8 *source, int offset, int size);
void SetSpriteAnimationIndex(void *image, short sequence);
int GetSpriteTileNumber(void *image);
void SetEntryAnimation(GraphicsWidget *, int state, int offset);
void SetControlVisibility(void *, unsigned char visible);
void SetMotionOffset(void *, short x, short y);
void PlaceDisplayObjectAt(void *, void *other);
void MoveGraphicsWidget(GraphicsWidget *, short x, short y);
}

#define EDITED_GAME ((u8 *)gSaveManager.writeRecord)
#pragma always_inline on
static inline void SetAnimation(GraphicsWidget *widget, int animation) {
    SetSpriteAnimationIndex(widget->image, animation);
}

/* Fills the second stage of the frame picker: the frames of the picked
 * animation in a 2 x 2 grid with their numbers, on both screens; the frame
 * being edited is marked, and drawn from the editor's canvas. With `toBoth`
 * the frames are also sent to the main engine and the cursor goes to the
 * first one. */
extern "C" void RefreshGraphicsFramePreviews(GraphicsEditor *editor, bool toBoth) {
    int size = GetObjectSize(EDITED_GAME, gGraphicsEditObject);
    int frames = GetObjectArtFrameCount(EDITED_GAME, gGraphicsEditObject, editor->pickerAnimation);
    for (int i = 0; i < 4; i++) {
        SetAnimation(&editor->widgets19598[i], i + 0x90);
        MoveGraphicsWidget(&editor->widgets19598[i], -12 - (editor->objectSize + 1) * 8, -12);
        SetAnimation(&editor->widgets1B240[i], i + 0x90);
        MoveGraphicsWidget(&editor->widgets1B240[i], -12 - (editor->objectSize + 1) * 8, -12);
        SetControlVisibility(&editor->widgets1A100[i], 0);
        SetControlVisibility(&editor->pickerFrames[i], 0);
        SetAnimation(&editor->widgets1AC80[i], size + 0x7e);
    }
    for (int i = 0; i < frames; i++) {
        SetAnimation(&editor->widgets19598[i], i + 0x88);
        SetAnimation(&editor->widgets1B240[i], i + 0x88);
        SetControlVisibility(&editor->widgets1A100[i], 1);
        SetControlVisibility(&editor->pickerFrames[i], 1);
        SetAnimation(&editor->widgets1AC80[i], size + 0x76);
    }
    int half = (size + 1) * 8;
    for (int i = 0; i < 4; i++) {
        SetControlVisibility(&editor->widgets18458[i], 0);
        SetAnimation(&editor->widgets18FD8[i], size + 0x7e);
        SetControlVisibility(&editor->framePreviewSprites[i], 0);
        editor->pickerFrameSlots[i].halfWidth = half;
        editor->pickerFrameSlots[i].halfHeight = half;
    }
    SetControlVisibility(&editor->widget19B58, 0);
    SetControlVisibility(&editor->widget1B800, 0);

    CanvasSurface canvas;
    ConstructImageBuffer(&canvas);
    InitObjectFrameCanvas(&canvas, size);
    for (int i = 0; i < 4; i++) {
        s16 x = i % 2 * 100 - 50, y = i / 2 * 70 - 35;
        SetMotionOffset(&editor->lists180F8[i], x + 106, y + 100);
        SetMotionOffset(&editor->pickerFrameSlots[i], x + 128, y + 96);
        if (i < frames) {
            SetControlVisibility(&editor->widgets18458[i], 1);
            SetAnimation(&editor->widgets18FD8[i], size + 0x76);
            GraphicsWidget *sprite = &editor->framePreviewSprites[i];
            SetControlVisibility(sprite, 1);
            if (editor->pickerAnimation == gGraphicsEditAnimation && i == gGraphicsEditFrame) {
                SetControlVisibility(&editor->widget19B58, 1);
                SetMotionOffset(&editor->widget19B58, x + 94 - (editor->objectSize + 1) * 8, y + 116);
                SetControlVisibility(&editor->widget1B800, 1);
                SetMotionOffset(&editor->widget1B800, x + 116 - (editor->objectSize + 1) * 8, y + 112);
            }
            u16 tile = GetSpriteTileNumber(sprite->image);
            if (gGraphicsEditAnimation == editor->pickerAnimation && gGraphicsEditFrame == i) {
                u8 *packed = AllocWithFlags(editor->canvas[gGraphicsEditFrame][editor->canvasBuffer].surface.size, 0);
                ReadPackedTileRegion(&editor->canvas[gGraphicsEditFrame][editor->canvasBuffer].surface, packed);
                WritePackedTileRegion(&canvas, packed);
                FreeHeapLocked(packed);
            } else {
                WritePackedTileRegion(&canvas, GetObjectFrameTiles_02031498(EDITED_GAME, gGraphicsEditObject,
                                                                            editor->pickerAnimation, i));
            }
            CopyToVram(GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, canvas.pixels, tile << 7, canvas.size);
            if (toBoth)
                CopyToVram(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, canvas.pixels, tile << 7, canvas.size);
        }
    }
    if (toBoth) {
        editor->pickerFrame = 0;
        GraphicsWidget *cursor = &editor->pickerWidgets[PICKER_CURSOR];
        PlaceDisplayObjectAt(cursor, &editor->pickerFrameSlots[editor->pickerFrame]);
        SetEntryAnimation(cursor, 1, size);
    }
    DestructImageBuffer(&canvas);
}
