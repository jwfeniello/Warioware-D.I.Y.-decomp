#include "wwdiy/makermatic.h"

extern unsigned char gMessageBank[];
const char *GetMessageString(void *bank, int message);
void JumpObjectMotionToForwardEnd(void *control);
void SetControlVisibility(void *control, int visible);
void SetEntryAnimation(void *sprite, int a, int animation);
void DrawPromptTextLayer(MakerMatic *scene, CanvasSurface *image, const char *text);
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
    JumpObjectMotionToForwardEnd(&scene->slotButtons[MAKERMATIC_SLOT_COPY]);
    /* The slot is addressed from the array as bytes, as the retail code
     * computes it. */
    SetEntryAnimation((void *)((scene->copySource * MAKERMATIC_SPRITE_SIZE) + (int)scene->slots), 0,
                      (gMakerMaticKind * MAKERMATIC_SLOT_ANIMATIONS) + MAKERMATIC_SLOT_ANIM_COPY_SOURCE);
    ShowMakerGameThumbnail(scene);
    FocusMakerSlot(scene);
    DrawMakerSlotContents(scene);
    DrawPromptTextLayer(scene, &scene->messageImage, GetMessageString(gMessageBank, MAKERMATIC_MSG_COPY));
}
