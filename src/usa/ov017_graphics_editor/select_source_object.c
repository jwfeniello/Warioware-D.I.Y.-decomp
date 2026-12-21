typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* The object screen's callback table: pairs of words, a pointer to member
 * function each. */
extern GraphicsCallback target_02205524[];
extern s32 gGraphicsSelectorObject; /* object of the animation selector */
void PlaySoundEffect(GraphicsSound *, s32);
void MoveDisplayObjectToObject(GraphicsWidget *, GraphicsWidget *, u16, s32);
void RefreshObjectAnimationPreviews(GraphicsObjectMenu *);
void ArrangeEditorFramePreviews(GraphicsObjectMenu *);
void PlayMotionWithCallback(GraphicsWidgetList *, s32, GraphicsCallback);

#define CALLBACK_UPDATE_CONTROLS 68 /* ShowImportSourceName */
#define SOUND_SELECT 14

/* Press handler of the 15 object buttons in the animation source
 * selector (callback table entries 0, 2-6, 8, 9, 11, 12, 14, 20, 21, 46
 * and 97; id = object): when another object is pressed, makes it the selector object, refreshes the
 * animation previews, moves the object cursor onto the button, gives
 * sourceNameList ShowImportSourceName as its callback and plays sound 14. */
void SelectSourceObject(GraphicsObjectMenu *menu, GraphicsWidget *button) {
    GraphicsCallback callback;
    u8 object;

    object = button->id;
    if (gGraphicsSelectorObject != object) {
        gGraphicsSelectorObject = (s32) object;
        RefreshObjectAnimationPreviews(menu);
        ArrangeEditorFramePreviews(menu);
        MoveDisplayObjectToObject(&menu->objectWidgets[OBJECT_CURSOR], button, 8U, 4);
        callback = target_02205524[CALLBACK_UPDATE_CONTROLS];
        callback.thisAdjust = callback.thisAdjust - 0x70;
        PlayMotionWithCallback(&menu->sourceNameList, 0, callback);
        PlaySoundEffect(&menu->soundEffects, SOUND_SELECT);
    }
}
