typedef unsigned int u32;
typedef int s32;
#include "wwdiy/music_editor.h"
#define NULL 0

extern MusicCallback gNoCallback; /* empty callback */
extern MusicCallback target_0220c3dc[]; /* callback table of the panel */
extern s32 gTypeInfoCDisplayObject;
extern s32 gTypeInfoIMenuBase;
s32 __dynamic_cast(s32 *, void *, void *, s32);
void JumpObjectMotionToStart(void *);
void SetMotionReverse(void *, s32);
void RestartSpriteImageAnimation(void *);
void SetEntryAnimation(void *, s32, s32);

/* When the parent is of the class at 020c165c, stores the parent pointer
 * at +0x154 of it and the empty callback at +0x158. */
void LinkCastChildToSelfAndResetPos(SongGeneratorPanel *panel) {
    s32 *window;

    window = panel->parent;
    if (window != NULL) {
        window = (s32 *) __dynamic_cast(window, &gTypeInfoCDisplayObject, &gTypeInfoIMenuBase, -1);
    }
    if (window == NULL) {
        return;
    }
    *(void **)((unsigned char *)window + 0x154) = panel->parent;
    *(MusicCallback *)((unsigned char *)window + 0x158) = gNoCallback;
}

/* When bit 3 of byte 0x124 is set: clears callback5C of `widget`, marks
 * widgets21FC[1] (imageF4 = 1) and turns off the animation of
 * widgets21FC[2]. */
void HidePanelIfFlagSet(SongGeneratorPanel *panel, MusicWidget *widget) {
    if (panel->hideOption == 0) {
        return;
    }
    widget->callback5C = gNoCallback;
    panel->widgets21FC[1].imageF4 = 1;
    SetMotionReverse(&panel->widgets21FC[2], 0);
}

/* Updates widgets21FC[1], sets widgets21FC[2] to animation
 * animBase + style, refreshes it, turns its animation off and gives
 * `widget` callback 0 of the panel's table. */
void RefreshEditorCounterDisplay(SongGeneratorPanel *panel, MusicWidget *widget) {
    RestartSpriteImageAnimation(&panel->widgets21FC[1]);
    SetEntryAnimation(&panel->widgets21FC[2], 1, panel->animBase + panel->style);
    JumpObjectMotionToStart(&panel->widgets21FC[2]);
    SetMotionReverse(&panel->widgets21FC[2], 0);
    widget->callback = target_0220c3dc[0];
}
