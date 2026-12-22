#include "wwdiy/dwc_util.h"
#include "wwdiy/decls/main_lib_nitro.h"

void keyboard10_taskEnd0(DwcUtilTask *task);
void keyboard10_touchTriger(void);
void keyboard10_touchRelease(void);
void keyboard10_touch(void);
void keyboard10_key(void);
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
