/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMakerSlotCopy ov008_021e17f8_usa_m2c_records_members_sweep_sp2p4_natural
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define CloseControlIfOpen target_0200e4a4
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define DrawEditorPromptBackground target_02038ca0
#define ShowMakerGameThumbnail target_021e2d8c
#define FocusMakerSlot target_021e3118
#define DrawMakerSlotContents target_021e3244
/* NAMES END */
#include "wwdiy/makermatic.h"

extern unsigned char gMessageBank[];
const char *GetMessageString(void *bank, int message);
void CloseControlIfOpen(void *control);
void SetControlVisibility(void *control, int visible);
void SetEntryAnimation(void *sprite, int a, int animation);
void DrawEditorPromptBackground(MakerMatic *scene, CanvasSurface *image, const char *text);
void ShowMakerGameThumbnail(MakerMatic *scene);
void FocusMakerSlot(MakerMatic *scene);
void DrawMakerSlotContents(MakerMatic *scene);

/* Starts copy mode (MAKERMATIC_CB_START_COPY, after the copy button):
 * unlocks input, makes the chosen slot the copy source and chooses the
 * other slot as the target, hides the copy button, shows the source slot
 * as copy source and asks "Copy?". */
void StartMakerSlotCopy(MakerMatic *scene) {
    int other;

    scene->base.control.flags &= ~SCENE_CONTROL_LOCKED;
    scene->copySource = (unsigned int)gMakerMaticSlot;
    if (gMakerMaticSlot == 0) {
        other = 1;
    } else {
        other = 0;
    }
    gMakerMaticSlot = other;
    SetControlVisibility(&scene->slotButtons[MAKERMATIC_SLOT_COPY], 0);
    CloseControlIfOpen(&scene->slotButtons[MAKERMATIC_SLOT_COPY]);
    /* The slot is addressed from the array as bytes, as the retail code
     * computes it. */
    SetEntryAnimation((void *)((scene->copySource * MAKERMATIC_SPRITE_SIZE) + (int)scene->slots), 0,
                      (gMakerMaticKind * MAKERMATIC_SLOT_ANIMATIONS) + MAKERMATIC_SLOT_ANIM_COPY_SOURCE);
    ShowMakerGameThumbnail(scene);
    FocusMakerSlot(scene);
    DrawMakerSlotContents(scene);
    DrawEditorPromptBackground(scene, &scene->messageImage, GetMessageString(gMessageBank, MAKERMATIC_MSG_COPY));
}
