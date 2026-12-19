/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_KB10lEnd ov030_0222c578_usa_call
#define DWCi_KB10lGet ov030_0222c5ac_usa
#define DWCi_KB10lSetErase ov030_0222c5c0_usa
#define DWCi_KB10lSetInput ov030_0222c5d4_usa
#define DWCi_KB10lSetShift ov030_0222c5e8_usa
#define keyboard10_taskMain ov030_0222c89c_usa_call
#define main_procEnd ov030_0222ddd0_usa_call
#define DWCi_Language ov030_0222deb0_usa
#define DWCi_MSGlRelease ov030_0222dff0_usa_call
#define move_taskEnd ov030_0222e16c_usa_call
#define DWCi_MOVlChangeCallback ov030_0222e1c4_usa_body
#define DWCi_MOVlGetChild ov030_0222e1e8_usa
#define DWCi_SceneEnd ov030_0222e64c_usa_call
#define sceneinit_procFade ov030_0222e8dc_usa_call
#define scenemenu_procInit ov030_0222eaf4_usa_call
#define scenemenu_procInit2 ov030_0222eb84_usa_call
#define scenemenu_procScene ov030_0222ebac_usa_call
#define scenemenu_draw ov030_0222ecec_usa_call
#define scenemenu_endScene ov030_0222ed40_usa_call
#define scenemenu_endScene1 ov030_0222ed60_usa_call
#define sceneopterase_procInit ov030_0222efcc_usa_call
#define sceneopterase_procInit2 ov030_0222f05c_usa_call
#define sceneopterase_procScene ov030_0222f084_usa_call
#define sceneopterase_input ov030_0222f098_usa_call
#define DWCi_EFFlFade target_022429e0
#define DWCi_ChangeScene target_0222de28
#define gDwcUtilNumberPad target_022556c0
#define DWCi_GXlVisible target_022434d0
#define gDwcUtilMove target_022556f0
#define keyboard10_taskEnd0 target_0222d498
#define keyboard10_touchTriger target_0222c8b4
#define keyboard10_touchRelease target_0222ca90
#define keyboard10_touch target_0222cc60
#define keyboard10_key target_0222ce9c
#define GX_DispOff target_0208fd44
#define PM_SetLCDPower target_0209c234
#define DWCi_SetLedNormal target_02244964
#define DWCi_IPTlEnd target_022439d4
#define DWCi_ITRlEnd target_0224415c
#define DWCi_SNDlEnd target_0223d1b4
#define DWCi_CELLlEnd target_022421d8
#define DWCi_OBJlEnd target_02244374
#define DWCi_FNTlEnd target_02242d74
#define DWCi_EFFlEnd target_022429a8
#define DWCi_ARClEnd target_02241e3c
#define DWCi_TSKlEnd target_02244a88
#define DWCi_HEAPlEnd target_02243844
#define DWCi_RepairVram target_022447c4
#define DWCi_MOVFinalize target_02240f24
#define sceneend_endScene target_0222e688
#define sceneinit_procWait target_0222e918
#define scenemenu_procInit1 target_0222eb48
#define scenemenu_input target_0222ebc0
#define scenemenu_button target_0222ecf0
#define scenemenu_endScene2 target_0222edac
#define sceneopterase_procInit1 target_0222f020
#define sceneopterase_draw target_0222f0d0
#define sceneopterase_button target_0222f0d4
#define DWCi_BTNlGet target_02229794
#define DWCi_BTNlEnable target_02229808
#define DWCi_IPTlCheckTrigger target_02243cbc
#define DWCi_BTNlSet target_022297a8
#define DWCi_CELLlDelete target_02242388
#define DWCi_TSKlChangeFunc target_02244c20
#define gDwcUtilMain target_022556cc
#define DWCi_ARClRelease target_02242078
#define DWCi_QUElPushBack target_022428b0
#define gDwcUtilMessages target_022556ec
#define DWCi_TSKlDelete target_02244c28
#define DWCi_BTNlDisable target_02229820
#define DWCi_EFFlWait target_02242be0
#define DWCi_EFFlCheck target_022429bc
/* NAMES END */
#include "wwdiy/dwc_util.h"

void keyboard10_taskEnd0(DwcUtilTask *task);
void keyboard10_touchTriger(void);
void keyboard10_touchRelease(void);
void keyboard10_touch(void);
void keyboard10_key(void);
void GX_DispOff(void);
void PM_SetLCDPower(int on);
void DWCi_SetLedNormal(void);
void DWCi_IPTlEnd(void);
void DWCi_ITRlEnd(void);
void DWCi_SNDlEnd(void);
void DWCi_CELLlEnd(void);
void DWCi_OBJlEnd(void);
void DWCi_FNTlEnd(void);
void DWCi_EFFlEnd(void);
void DWCi_ARClEnd(void);
void DWCi_TSKlEnd(void);
void DWCi_HEAPlEnd(void);
void DWCi_RepairVram(void);
int DWCi_MOVFinalize(void);

void sceneend_endScene(void);
void sceneinit_procWait(void);
void scenemenu_procInit1(void);
void target_0222ebac(void); /* scenemenu_procScene, below */
void scenemenu_input(void);
void target_0222ecec(void); /* scenemenu_draw, below */
void scenemenu_button(void);
void target_0222ed60(void); /* scenemenu_endScene1, below */
void scenemenu_endScene2(void);
void sceneopterase_procInit1(void);
void target_0222f084(void); /* sceneopterase_procScene, below */
void target_0222f098(void); /* sceneopterase_input, below */
void sceneopterase_draw(void);
void sceneopterase_button(void);

/* ---- The number pad (keyboard10.c) ---- */

/* Sends the number pad off the screen. */
void DWCi_KB10lEnd(void) {
    DWCi_CELLlDelete(gDwcUtilNumberPad->cursor);
    DWCi_TSKlChangeFunc(gDwcUtilNumberPad->task, keyboard10_taskEnd0);
}

/* The key entered this frame, or DWC_UTIL_CODE_PAD_IDLE. */
u32 DWCi_KB10lGet(void) {
    return gDwcUtilNumberPad->code;
}

/* Whether the left arrow, the digits and the right arrow work now. */
void DWCi_KB10lSetErase(u32 enabled) {
    gDwcUtilNumberPad->eraseEnabled = enabled;
}

void DWCi_KB10lSetInput(u32 enabled) {
    gDwcUtilNumberPad->inputEnabled = enabled;
}

void DWCi_KB10lSetShift(u32 enabled) {
    gDwcUtilNumberPad->shiftEnabled = enabled;
}

/* One frame of the number pad. */
void keyboard10_taskMain(void) {
    keyboard10_touchTriger();
    keyboard10_touchRelease();
    keyboard10_touch();
    keyboard10_key();
}

/* ---- The program (main.c) ---- */

/* Shuts everything down and gives the video memory back. */
void main_procEnd(void) {
    GX_DispOff();
    DWC_UTIL_SUB_DISPCNT &= ~DWC_UTIL_DISPLAY_ON;
    DWCi_SetLedNormal();
    PM_SetLCDPower(1);
    DWCi_IPTlEnd();
    DWCi_ITRlEnd();
    DWCi_SNDlEnd();
    DWCi_CELLlEnd();
    DWCi_OBJlEnd();
    DWCi_FNTlEnd();
    DWCi_EFFlEnd();
    DWCi_ARClEnd();
    DWCi_TSKlEnd();
    DWCi_HEAPlEnd();
    DWCi_RepairVram();
}

/* The language the game asked for. */
u32 DWCi_Language(void) {
    return gDwcUtilMain.language;
}

/* ---- Message files (message.c) ---- */

/* Gives a message file back. */
void DWCi_MSGlRelease(DwcUtilMessageFile *file) {
    DWCi_ARClRelease(file->data);
    DWCi_QUElPushBack(gDwcUtilMessages->freeFiles, file);
}

/* ---- Moving the settings to another console (move.c) ---- */

/* Task: ends the move as soon as the wireless part lets it. */
void move_taskEnd(DwcUtilTask *task) {
    if (DWCi_MOVFinalize() != 0) {
        gDwcUtilMove->ended = 1;
        DWCi_TSKlDelete(DWC_UTIL_TASKS_FRAME, task);
    }
}

/* Who hears what happens to the move (DWC_UTIL_MOVE_...). */
void DWCi_MOVlChangeCallback(DwcUtilMoveCallback callback) {
    gDwcUtilMove->callback = callback;
}

/* The console that the settings go to. */
void *DWCi_MOVlGetChild(void) {
    return gDwcUtilMove->user;
}

/* ---- Leaving (sceneend.c) ---- */

/* Leaves the program: fades everything out. */
void DWCi_SceneEnd(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_EVERY_LAYER, 20);
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_EVERY_LAYER, 20);
    DWCi_ChangeScene(sceneend_endScene);
}

/* ---- The first scene (sceneinit.c) ---- */

/* Fades in the backgrounds that all the scenes share. */
void sceneinit_procFade(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG1, 20);
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_BG1, 20);
    DWCi_ChangeScene(sceneinit_procWait);
}

/* ---- The menu: connection settings or options (scenemenu.c) ---- */

/* Fades the page in. */
void scenemenu_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS);
    DWCi_ChangeScene(scenemenu_procInit1);
}

/* Once the buttons are in place, lets the player press them. */
void scenemenu_procInit2(void) {
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_HIDDEN) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(target_0222ebac); /* scenemenu_procScene */
    }
}

/* One frame of the page. */
void scenemenu_procScene(void) {
    scenemenu_input();
    target_0222ecec(); /* scenemenu_draw */
    scenemenu_button();
}

/* Nothing on this page moves. */
void scenemenu_draw(void) {
}

/* A button was pressed: lets it be seen. */
void scenemenu_endScene(void) {
    DWCi_BTNlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_0222ed60); /* scenemenu_endScene1 */
}

/* Fades the page out. */
void scenemenu_endScene1(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS | DWC_UTIL_BG1,
                      DWC_UTIL_FADE_FRAMES);
        DWCi_ChangeScene(scenemenu_endScene2);
    }
}

/* ---- "Erase your Nintendo WFC ID and connection settings?" (sceneopterase.c) ---- */

/* Fades the page in. */
void sceneopterase_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(sceneopterase_procInit1);
}

/* Once the buttons are in place, lets the player press them. */
void sceneopterase_procInit2(void) {
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_HIDDEN) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(target_0222f084); /* sceneopterase_procScene */
    }
}

/* One frame of the page. */
void sceneopterase_procScene(void) {
    target_0222f098(); /* sceneopterase_input */
    sceneopterase_draw();
    sceneopterase_button();
}

/* A and B press the buttons. */
void sceneopterase_input(void) {
    if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_A)) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CONFIRM);
    }
    if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_B)) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
    }
}
