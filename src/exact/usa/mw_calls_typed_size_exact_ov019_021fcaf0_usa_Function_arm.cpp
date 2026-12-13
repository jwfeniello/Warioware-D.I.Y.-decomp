/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RebuildEditorObjectDrawList ov019_021fcaf0_usa_Function
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetControlVisibility target_0200ea20
#define CountActiveMicrogameObjects target_020313b4
#define GetMicrogameObjectSlotOrder target_02031618
#define gSaveWriteRecord target_021cb850
#define RestartMicrogameRuntime target_01ff9d5c
#define UpdatePreviewTimeDisplay target_021e9c3c
#define IsObjectRuleSlotUsed target_02030a34
#define GetObjectSize target_02030fec
#define SetSpriteAnimationIndex target_0200aa2c
#define PositionObjectSpriteOverlays target_02033068
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* The panel's vtable; slot 18 probably detaches its children before
 * they are attached again in drawing order. */
struct PanelObject {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18();
};

#define RESULT_MARKER 6
/* controls7ED8[object] get animation CENTRE_MARKER_ANIMATION + the
 * object's size. */
#define CENTRE_MARKER_ANIMATION 0x51

extern "C" {
extern u8 *gSaveWriteRecord;  /* CurrentGame: the game being edited */
void RestartMicrogameRuntime(MicrogameRuntime *);
void SetControlVisibility(void *control, s32 visible);
void UpdatePreviewTimeDisplay(MicrogameEditor *);
void AttachChildToVector_02010eb0(EditorPanel *panel, void *child);
s32 IsObjectRuleSlotUsed(u8 *game, s32 object, s32 rule);
s32 CountActiveMicrogameObjects(u8 *game);
/* The object at place `place` of the object order (0 = front). */
s32 GetMicrogameObjectSlotOrder(u8 *game, s32 place);
/* The object's size n: its art is (n + 1) * 16 pixels square. */
s32 GetObjectSize(u8 *game, s32 object);
void SetSpriteAnimationIndex(u8 *image, s32 animation);
void PositionObjectSpriteOverlays(EditorSprite *);

}

/* Resets the preview for the object view: makes stageDisplay the
 * runtime's display, restarts the runtime, hides the result marker and
 * updates the time display. Then rebuilds the children of firstTabPanel
 * in drawing order: widget7CA0; the stageDisplay sprites of objects
 * whose rule 0 slot is unused; for each active object from the back of
 * the object order to the front, its sprite (with switchMarker
 * controls9468[object] and centreMarker controls7ED8[object]) and
 * controls7ED8[object] (animation 0x51 + size; controls9468[object]
 * shown when toggle2B74C is set); control7D68; and controls9468 of each
 * active object, back to front. Finally places the overlays of all 15
 * sprites. */
extern "C" void RebuildEditorObjectDrawList(MicrogameEditor *editor)
{
    s32 i, place, object;
    EditorSprite *sprite;
    EditorControl *centreMarker, *switchMarker;
    u8 **game;

    editor->runtime.display = (Display *)&editor->stageDisplay;
    RestartMicrogameRuntime(&editor->runtime);
    SetControlVisibility(&editor->controls6488[RESULT_MARKER], 0);
    UpdatePreviewTimeDisplay(editor);
    ((PanelObject *)&editor->firstTabPanel)->slot18();
    AttachChildToVector_02010eb0(&editor->firstTabPanel, editor->widget7CA0);
    game = &gSaveWriteRecord;
    for (i = 0; i < EDITOR_OBJECTS; i++) {
        if (IsObjectRuleSlotUsed(*game, i, 0) == 0)
            AttachChildToVector_02010eb0(&editor->firstTabPanel, &editor->stageDisplay.sprites[i]);
    }
    for (place = CountActiveMicrogameObjects(*game) - 1; place >= 0; place--) {
        object = GetMicrogameObjectSlotOrder(*game, place);
        sprite = &editor->stageDisplay.sprites[object];
        switchMarker = &editor->controls9468[object];
        centreMarker = &editor->controls7ED8[object];
        sprite->switchMarker = switchMarker;
        sprite->centreMarker = centreMarker;
        AttachChildToVector_02010eb0(&editor->firstTabPanel, sprite);
        SetSpriteAnimationIndex(centreMarker->image,
                                (s16)(GetObjectSize(*game, object) + CENTRE_MARKER_ANIMATION));
        SetControlVisibility(switchMarker, (u8)editor->toggle2B74C);
        AttachChildToVector_02010eb0(&editor->firstTabPanel, centreMarker);
    }
    AttachChildToVector_02010eb0(&editor->firstTabPanel, &editor->control7D68);
    for (place = CountActiveMicrogameObjects(*game) - 1; place >= 0; place--)
        AttachChildToVector_02010eb0(&editor->firstTabPanel,
                                     &editor->controls9468[GetMicrogameObjectSlotOrder(*game, place)]);
    for (i = 0; i < EDITOR_OBJECTS; i++)
        PositionObjectSpriteOverlays(&editor->stageDisplay.sprites[i]);
}
