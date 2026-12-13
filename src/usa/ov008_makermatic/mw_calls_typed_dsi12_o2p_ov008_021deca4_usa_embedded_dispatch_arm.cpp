/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMakerMaticFrame ov008_021deca4_usa_embedded_dispatch
#define IncrementCounter target_02039d4c
#define UpdatePromptPaletteCycle target_020378f8
#define UpdateSceneLayerScroll target_02038cf0
#define UpdateScrollWithSpeedButton target_02038d04
/* NAMES END */
#include "wwdiy/makermatic.h"

extern "C" void UpdatePromptPaletteCycle(MakerMatic *scene, int a, int frameTime);
extern "C" void UpdateSceneLayerScroll(void);
extern "C" void UpdateScrollWithSpeedButton(MakerMatic *scene);
extern "C" void IncrementCounter(MakerMatic *scene, int kind);

/* The scene's control (SceneBase.control); slot 3 of its vtable is its
 * update, called with the frame time. */
struct MakerMaticControl {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual int update(...);
};

/* The frame time: the int at MAKERMATIC_FRAME_TIME_OFFSET in the virtual
 * base, found through the offset at vtable[-3]. */
#define FRAME_TIME(scene) \
    (*(int *)((((unsigned char *)scene) + ((int *)*(void **)scene)[-3]) + MAKERMATIC_FRAME_TIME_OFFSET))

/* The scene's per-frame update: scrolls the layers, updates the controls
 * with the frame time, the message window and the prompt's palette cycle,
 * and while the slot screen shows adds to the kind's editing time
 * (IncrementCounter; probably SaveRecord.editTime). The visible bit is
 * read with shifts as the retail code does. */
extern "C" void UpdateMakerMaticFrame(MakerMatic *scene) {
    UpdateSceneLayerScroll();
    ((MakerMaticControl *)&scene->base.control)->update(FRAME_TIME(scene));
    UpdateScrollWithSpeedButton(scene);
    UpdatePromptPaletteCycle(scene, 0x20, FRAME_TIME(scene));
    if (((unsigned int)(scene->slotButtonList.flags << 0x1C) >> 0x1F) == 0) {
        return;
    }
    IncrementCounter(scene, gMakerMaticKind);
}
