#include "wwdiy/dwc_util.h"

extern const char str_https_nas_nintendowifi_net_ac_02250ef0[];
int AOSSi_Init(DwcUtilAossInfo *info);
int ATERMi_ApConfigEnd(void);
void OS_Terminate(void);
int main_checkParam(int language, u32 parameter);
void main_initGame(void);
void main_initGraph(void);
void main_procEnd(void);
void DWCi_SNDlInit(void);
void DWCi_IPTlCheckFold(void);
void DWCi_SetLedWireless(void);
void OS_WaitVBlankIntr(void);
const char *DWCi_Auth_GetCustomNas(void);                     /* returns the address of the login server */
void DWC_Auth_SetCustomNas(const char *url);                 /* sets it */
void DWCi_MOVStartDownloadandBootChild(void);
void move_taskEnd(DwcUtilTask *task);

/* ---- AOSS setup (libaoss.c) ---- */

/* Runs the AOSS setup. Returns 1 when it is done, 0 to try again, 2 when it
 * failed. */
s32 DWCi_AOSSlStart(void) {
    u8 status;

    if (AOSSi_Init(gDwcUtilAoss.info) == 0) {
        gDwcUtilAoss.done = 1;
        return 1;
    }
    status = gDwcUtilAoss.info->status;
    /* 1, or 3 to 5 */
    if (status == 1 || (u8)(status + 0xFD) <= 2) {
        return 0;
    }
    return 2;
}

void *libaoss_aossAlloc(int size) {
    return DWCi_HEAPlAllocEx(size, 32);
}

/* The memory of the AOSS library. */
void libaoss_aossFree(void *block) {
    DWCi_HEAPlFree2(block);
}

/* ---- The program (main.c) ---- */

/* Runs the settings program until the player leaves it. `parameter` holds
 * the first scene and flags (DwcUtilMain). Returns -1 for a wrong language
 * or parameter. */
s32 DWC_StartUtility(void *work, u8 language, u32 parameter) {
    const char *loginServer;

    gDwcUtilMain.work = work;
    if (main_checkParam(language, parameter) == 0) {
        return -1;
    }
    loginServer = DWCi_Auth_GetCustomNas();
    DWC_Auth_SetCustomNas(str_https_nas_nintendowifi_net_ac_02250ef0);
    gDwcUtilMain.finished = 0;
    main_initGame();
    main_initGraph();
    DWCi_SNDlInit();
    target_0222de28(DWCi_SceneInit); /* DWCi_ChangeScene */
    do {
        DWCi_IPTlRead();
        gDwcUtilMain.update();
        DWCi_TSKlAct(DWC_UTIL_TASKS_FRAME);
        DWCi_IPTlCheckFold();
        DWCi_SetLedWireless();
        OS_WaitVBlankIntr();
    } while (gDwcUtilMain.finished == 0);
    main_procEnd();
    DWC_Auth_SetCustomNas(loginServer);
    return 0;
}

/* The function to call each frame from now on. */
void DWCi_ChangeScene(DwcUtilScene scene) {
    gDwcUtilMain.update = scene;
}

/* How the step marks and the buttons of the next scene come in. */
void DWCi_SetParam_(s32 stepLayout, s32 buttonLayout) {
    gDwcUtilMain.stepLayout = stepLayout;
    gDwcUtilMain.buttonLayout = buttonLayout;
}

/* Two values for the next scene; each scene has its own use for them. */
void DWCi_SetParam2_(s32 value2, s32 value3) {
    gDwcUtilMain.value2 = value2;
    gDwcUtilMain.value3 = value3;
}

/* The scene the game asked for: 0 the menu, 1 the connections. */
u32 DWCi_Entry(void) {
    return gDwcUtilMain.entry;
}

/* Whether the game set any of these flags. */
s32 DWCi_Flag(s32 flags) {
    if (flags & gDwcUtilMain.flags) {
        return 1;
    }
    return 0;
}

/* The digit for the language in the program sent to the other console. One of
 * the flags (2) gives another kind of English. */
u8 kDWCi_Language(void) {
    if (gDwcUtilMain.language == 6) {
        return '8';
    }
    if (gDwcUtilMain.language == 1 && !(gDwcUtilMain.flags & 2)) {
        return '7';
    }
    return gDwcUtilMain.language + '1';
}

/* ---- Message files (message.c) ---- */

/* Frees the message files. */
void DWCi_MSGlEnd(void) {
    DWCi_HEAPlFree_(&gDwcUtilMessages);
}

/* ---- Moving the settings to another console (move.c) ---- */

/* Ends the move, at the end of the frame. */
void DWCi_MOVlEnd(void) {
    DWCi_TSKlForm(DWC_UTIL_TASKS_FRAME, move_taskEnd, NULL, DWC_UTIL_TASK_PRIORITY);
}

/* Lets the other console start the program it downloaded. */
void DWCi_MOVlAdmitChild(void) {
    DWCi_MOVStartDownloadandBootChild();
}

/* ---- Rakuraku setup (rakuraku.c) ---- */

/* Ends the Rakuraku setup. */
void DWCi_RAKUlEnd(void) {
    if (ATERMi_ApConfigEnd() != 1) {
        OS_Terminate();
    }
    DWCi_HEAPlFree_(&gDwcUtilRakuMemory);
}
