/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateObjectAnimationPreviewCycle ov019_021eaed4_usa_field_method_members_raw
#define GetSpriteTileNumber target_0200aa84
#define FillCanvas target_01ff8398
#define QueueCanvasToVram target_01ff87cc
#define InterpolateQuadratic target_0200c4e8
#define HasObjectAnimationFrames target_0203099c
#define FindObjectSlotIndex target_02030f50
#define CountObjectAnimations target_02031408
#define GetObjectArtFrameCount target_02031458
#define HasObjectAnimationPlayedOnce target_02033198
#define gSaveWriteRecord target_021cb850
#define FillCanvasRect target_01ff842c
#define MoveDisplayObjectToObject target_0200f144
#define ClampInt_021e93b8 target_021e93b8
/* NAMES END */
#pragma always_inline on
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern "C" s32 GetSpriteTileNumber(void *);
extern "C" s32 InterpolateQuadratic(s32, s32, s32, s32, s32);
extern "C" s32 HasObjectAnimationFrames(s32, u32, s32);
extern "C" s32 FindObjectSlotIndex(s32, u32);
extern "C" s32 CountObjectAnimations(s32, u32);
/* Byte 0x16 of the art's entry: probably its number of frames. */
extern "C" s32 GetObjectArtFrameCount(s32, u32, s32);
/* 1 once the sprite's animation has played through (EditorSprite). */
extern "C" s32 HasObjectAnimationPlayedOnce(EditorSprite *);
extern "C" s32 gSaveWriteRecord;  /* the game being edited (CurrentGame) */
extern "C" void FillCanvas(void *, s32);
extern "C" void FillCanvasRect(void *, s32, s32, s32, s32, s32);
extern "C" void QueueCanvasToVram(void *, s32, s32);
extern "C" void MoveDisplayObjectToObject(void *, void *, s32, s32);
extern "C" void ClampInt_021e93b8(s32 *, s32, s32);

/* A control, to call SetControlVisibility (0x0200ea20) as a member
 * function; the class name is part of the link name. */
struct Object_0200ea20 {
    void method_0200ea20(s32);
};
struct Flags {
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;   /* CONTROL_VISIBLE in EditorControl.flags */
    u8 rest : 4;
};
/* A keyframe of a control's motion: the tick it ends on comes first. */
struct Keyframe {
    u16 duration;
    u8 pad[10];
};
/* EditorControl from its animation member (0x24) on. */
struct ControlAnimation {
    s32 time;          /* 0x24 20.12 */
    u8 pad4[4];
    Flags flags;       /* 0x2C inputFlags */
    u8 pad9[0x20 - 9];
    Keyframe *frames;  /* 0x44 */
    s32 count;         /* 0x48 */
};

/* The fade bar drawn into images2848[2] and shown on the bar control. */
#define FADE_IMAGE images2848[2]
#define FADE_BAR objectInfoControls[10]
#define ART_MARKER objectInfoControls[9]
/* objectInfoControls[5 + art] are the art entries of the info panel. */
#define FIRST_ART_ENTRY 5
#define ANIM(editor) (*(ControlAnimation *)(editor)->FADE_BAR.animation)
#define FADE_BAR_FLAGS(editor) (*(Flags *)&(editor)->FADE_BAR.flags)
/* Bit 0 of inputFlags is written through the control's own field: going
 * through ControlAnimation.flags compiles differently. */

/* Cycles the art preview of objectInfoPanel through the object's arts
 * (skipped while the panel is moved, or when the object has one art of
 * one frame). While the fade bar is shown it grows the bar over 20 ticks;
 * once the bar's motion has run its last keyframe it moves on to the next
 * art that has frames (restarting its animation) and points the art marker
 * at that art's entry; when the bar's time is back at 0 it hides the bar
 * and starts the animation. Otherwise, once the art has played through,
 * it shows the bar again, clears it and clears bit 0 of inputFlags on
 * info controls 1 and 2. */
extern "C" void UpdateObjectAnimationPreviewCycle(MicrogameEditor *editor)
{
    if (editor->objectInfoPanel.originX != 0)
        return;
    u32 object = editor->artPreview.object;
    s32 *g = &gSaveWriteRecord;
    if (CountObjectAnimations(*g, object) == 1) {
        if (GetObjectArtFrameCount(*g, object, FindObjectSlotIndex(*g, object)) == 1)
            return;
    }
    if (FADE_BAR_FLAGS(editor).bit3) {
        s32 t = ANIM(editor).time / 4096;
        ClampInt_021e93b8(&t, 0, 0x14);
        s32 height = InterpolateQuadratic(t, 0, 0x10, 0, 0x20);
        FillCanvas(editor->FADE_IMAGE, 0);
        FillCanvasRect(editor->FADE_IMAGE, 0, 0, 0x20, height, 1);
        QueueCanvasToVram(editor->FADE_IMAGE, 0x28, GetSpriteTileNumber(editor->FADE_BAR.image) << 7);
        ControlAnimation *anim = &ANIM(editor);
        if (ANIM(editor).time >= anim->frames[anim->count - 1].duration << 12) {
            do {
                editor->artPreview.art = (editor->artPreview.art + 1) % 4;
                editor->artPreview.frame = 0;
                editor->artPreview.elapsed = 0;
                editor->artPreview.started = 0;
            } while (HasObjectAnimationFrames(*g, object, editor->artPreview.art) == 0);
            MoveDisplayObjectToObject(&editor->ART_MARKER,
                                  &editor->objectInfoControls[editor->artPreview.art + FIRST_ART_ENTRY], 10, 4);
            ((Flags *)&editor->FADE_BAR.inputFlags)->bit0 = 1;
        }
        if (ANIM(editor).time <= 0) {
            ((Object_0200ea20 *)&editor->FADE_BAR)->method_0200ea20(0);
            editor->artPreview.elapsed = 0;
            editor->artPreview.started = 1;
        }
    } else {
        if (editor->artPreview.started == 0) {
            editor->artPreview.elapsed = 0;
            editor->artPreview.started = 1;
        }
        if (HasObjectAnimationPlayedOnce(&editor->artPreview) != 0) {
            ((Object_0200ea20 *)&editor->FADE_BAR)->method_0200ea20(1);
            ((Flags *)&editor->FADE_BAR.inputFlags)->bit0 = 0;
            FillCanvas(editor->FADE_IMAGE, 0);
            QueueCanvasToVram(editor->FADE_IMAGE, 0x28, GetSpriteTileNumber(editor->FADE_BAR.image) << 7);
            ((Flags *)&editor->objectInfoControls[1].inputFlags)->bit0 = 0;
            ((Flags *)&editor->objectInfoControls[2].inputFlags)->bit0 = 0;
        }
    }
}
