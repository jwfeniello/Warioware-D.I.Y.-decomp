/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_AOSSlStart ov030_0222d8f0_usa_m2c
#define libaoss_aossAlloc ov030_0222d950_usa_m2c
#define libaoss_aossFree ov030_0222d960_usa_m2c
#define DWC_StartUtility ov030_0222d96c_usa_m2c
#define DWCi_ChangeScene ov030_0222de28_usa_m2c
#define DWCi_SetParam_ ov030_0222de38_usa_m2c
#define DWCi_SetParam2_ ov030_0222de74_usa_m2c
#define DWCi_Entry ov030_0222dec0_usa_m2c
#define DWCi_Flag ov030_0222ded8_usa_m2c
#define kDWCi_Language ov030_0222df08_usa_m2c
#define DWCi_MSGlEnd ov030_0222df84_usa_m2c
#define DWCi_MOVlEnd ov030_0222e14c_usa_m2c
#define DWCi_MOVlAdmitChild ov030_0222e1dc_usa_m2c
#define DWCi_RAKUlEnd ov030_0222e50c_usa_m2c
#define gDwcUtilMain target_022556cc
#define DWC_Auth_SetCustomNas target_0220fd68
#define gDwcUtilAoss target_022556c4
#define str_https_nas_nintendowifi_net_ac_02250ef0 target_02250ef0
#define AOSSi_Init target_02222e45
#define ATERMi_ApConfigEnd target_02229399
#define OS_Terminate target_02094ec0
#define main_checkParam target_0222da14
#define main_initGame target_0222da90
#define main_initGraph target_0222db58
#define main_procEnd target_0222ddd0
#define DWCi_SNDlInit target_0223d0e4
#define DWCi_IPTlCheckFold target_0224406c
#define DWCi_SetLedWireless target_02244938
#define OS_WaitVBlankIntr target_02094be8
#define DWCi_Auth_GetCustomNas target_0220fd78
#define DWCi_MOVStartDownloadandBootChild target_022410c8
#define move_taskEnd target_0222e16c
#define DWCi_HEAPlFree_ target_022438d8
#define DWCi_HEAPlAllocEx target_022438b4
#define DWCi_HEAPlFree2 target_0224391c
#define DWCi_SceneInit target_0222e6fc
#define DWCi_IPTlRead target_02243a0c
#define DWCi_TSKlAct target_02244ad0
#define gDwcUtilMessages target_022556ec
#define DWCi_TSKlForm target_02244b80
#define gDwcUtilRakuMemory target_022556f4
/* NAMES END */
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
