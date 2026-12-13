/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructStudioScene ov003_021de4e0_usa_m2c_sweep_sp2p4_byte
#define ShowStudioOptionMessage ov003_021df3c0_usa_m2c_sweep_sp2p4_byte
#define SetMessageWindowText target_02043ae4
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructArrayElements target_020b5f70
#define ConstructWidgetList_02011758 target_02011758
#define DestructWidget_02012898 target_02012898
#define ConstructResourceHandle target_0200138c
#define ConstructListControl target_02011f90
#define ConstructSceneBase target_02035084
#define ConstructMask target_02045d24
/* NAMES END */
#include "wwdiy/diy_studio.h"

void ConstructResourceHandle(void *handle);
void ConstructMenuControlBaseB(SceneList *list);
void ConstructListControl(SceneFade *fade);
void ConstructSceneBase(void *scene, void *vtables);
void SetMessageWindowText(unsigned char *window, int text);
void ConstructMask(MenuMask *window);
void ConstructArrayElements(void *array, int count, int size, void *constructor, void *destructor);
extern int ConstructWidgetList_02011758;
extern int DestructWidget_02012898;
extern int gMessageBank;
/* The vtables: see DestructCalendarScene. */
extern int target_021dfa6c;
extern int target_021dfbbc;
extern int target_021dfc1c;
extern int target_021dfc8c;
extern int gStudioSelection;
int GetMessageString();

/* The studio scene's constructor (scene mode 5): builds the scene base and
 * the members, clears the sprite files and starts with making unlocked. */
void *ConstructStudioScene(DiyStudio *studio) {
    ConstructResourceHandle(&studio->virtualBaseVtable);
    ConstructSceneBase(studio, &target_021dfa6c);
    *(int **)&studio->base.vtable = &target_021dfbbc;
    *(int **)&studio->virtualBaseVtable = &target_021dfc8c;
    *(int **)&studio->base.control.vtable = &target_021dfc1c;
    ConstructMenuControlBaseB(&studio->buttonList);
    ConstructArrayElements(studio->buttons, STUDIO_BUTTONS, sizeof(SceneSprite), &ConstructWidgetList_02011758, &DestructWidget_02012898);
    ConstructMenuControlBaseB(&studio->infoList);
    ConstructArrayElements(studio->infoSprites, STUDIO_INFO_SPRITES, sizeof(SceneSprite), &ConstructWidgetList_02011758, &DestructWidget_02012898);
    ConstructListControl(&studio->fade);
    ConstructMask(&studio->speech);
    studio->sprites.files[0] = 0;
    studio->sprites.files[1] = 0;
    studio->sprites.palette = 0;
    studio->sprites.characters = 0;
    studio->makingUnlocked = 1;
    return studio;
}

/* Shows the selected option's message in the message window; while making
 * is locked, the texts that explain the options instead. */
void ShowStudioOptionMessage(DiyStudio *studio) {
    if (studio->makingUnlocked == 0) {
        switch (gStudioSelection) {
        case STUDIO_OPTION_MAKERMATIC:
            SetMessageWindowText(studio->base.messageWindow, GetMessageString(&gMessageBank, STUDIO_MESSAGE(STUDIO_MESSAGE_LOCKED_MAKERMATIC)));
            return;
        case STUDIO_OPTION_DIY_DATA:
            SetMessageWindowText(studio->base.messageWindow, GetMessageString(&gMessageBank, STUDIO_MESSAGE(STUDIO_MESSAGE_LOCKED_DIY_DATA)));
            return;
        case STUDIO_OPTION_MESSAGE_BOARD:
            SetMessageWindowText(studio->base.messageWindow, GetMessageString(&gMessageBank, STUDIO_MESSAGE(STUDIO_MESSAGE_LOCKED_BOARD)));
            return;
        }
    } else {
        switch (gStudioSelection) {
        case STUDIO_OPTION_MAKERMATIC:
            SetMessageWindowText(studio->base.messageWindow, GetMessageString(&gMessageBank, STUDIO_MESSAGE(STUDIO_MESSAGE_MAKERMATIC)));
            return;
        case STUDIO_OPTION_DIY_DATA:
            SetMessageWindowText(studio->base.messageWindow, GetMessageString(&gMessageBank, STUDIO_MESSAGE(STUDIO_MESSAGE_DIY_DATA)));
            return;
        case STUDIO_OPTION_MESSAGE_BOARD:
            SetMessageWindowText(studio->base.messageWindow, GetMessageString(&gMessageBank, STUDIO_MESSAGE(STUDIO_MESSAGE_BOARD)));
            return;
        }
    }
}
