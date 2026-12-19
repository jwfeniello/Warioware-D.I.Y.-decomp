/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesettestconfirm_procInit ov030_0223aaec_usa_call
#define DWCUtilAutoConnectIntro_WaitDialog ov030_0223abc8_usa_call
#define scenesettestconfirm_draw ov030_0223ac04_usa_call
#define DWCUtilAutoConnectIntro_Input ov030_0223ac08_usa_call
#define scenesettestconfirm_endScene1 ov030_0223ac0c_usa_call
#define DWCUtilAutoConnectIntro_WaitFadeOut ov030_0223ac40_usa_call
#define scenesetusbcomplete_procInit ov030_0223ad3c_usa_call
#define scenesetusbcomplete_procInit1 ov030_0223ad70_usa_call
#define scenesetusbcomplete_procScene ov030_0223ad94_usa_call
#define scenesetusbcomplete_draw ov030_0223ada4_usa_call
#define DWCUtilUsbDone_FadeOut ov030_0223ada8_usa_call
#define scenesetusbcomplete_endScene1 ov030_0223ade4_usa_call
#define scenesetusbready_procInit ov030_0223af80_usa_call
#define scenesetusbready_procInit2 ov030_0223b010_usa_call
#define scenesetusbready_procScene ov030_0223b038_usa_call
#define scenesetusbready_input ov030_0223b04c_usa_call
#define scenesetusbready_draw ov030_0223b084_usa_call
#define scenesetusbready_endScene ov030_0223b0d8_usa_call
#define scenesetusbready1_procInit ov030_0223b370_usa_call
#define scenesetusbready1_procInit2 ov030_0223b3d0_usa_call
#define scenesetusbready1_procScene ov030_0223b3f8_usa_call
#define scenesetusbready1_input ov030_0223b40c_usa_call
#define scenesetusbready1_draw ov030_0223b444_usa_call
#define scenesetusbready1_endScene ov030_0223b494_usa_call
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlFade target_022429e0
#define DWCi_GXlVisible target_022434d0
#define DWCi_EFFlCheck target_022429bc
#define DWCi_BTNlSet target_022297a8
#define DWCi_GXlInvisible target_02243524
#define DWCi_IPTlCheckTrigger target_02243cbc
#define scenesettestconfirm_procInit1 target_0223ab40
#define scenesetusbcomplete_wait target_0223ae54
#define scenesetusbready_procInit1 target_0223afd4
#define scenesetusbready_button target_0223b088
#define scenesetusbready_endScene1 target_0223b0f8
#define scenesetusbready1_isFold target_0223b214
#define scenesetusbready1_procInit1 target_0223b3a4
#define scenesetusbready1_button target_0223b448
#define scenesetusbready1_endScene1 target_0223b4b4
#define DWCi_SNDlPlay target_0223d1e0
#define DWCi_SetParam_ target_0222de38
#define DWCi_BTNlGet target_02229794
#define DWCi_BTNlEnable target_02229808
#define DWCi_BTNlDisable target_02229820
#define DWCi_EFFlWait target_02242be0
#define DWCi_WINlGet target_0223e804
#define DWCi_WINlEnd target_0223e7c0
#define DWCi_WINlIsInit target_0223e818
#define DWCi_SceneSetTest target_0223a368
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define DWCi_COMMENTlDelete target_02229dc8
#define DWCi_SetParam2_ target_0222de74
#define DWCi_SceneSetTestConfirm target_0223aa28
/* NAMES END */
#include "wwdiy/dwc_util.h"

void scenesettestconfirm_procInit1(void);
void target_0223ac04(void); /* scenesettestconfirm_draw, below */
void target_0223ac08(void); /* DWCUtilAutoConnectIntro_Input, below */
void target_0223ac0c(void); /* scenesettestconfirm_endScene1, below */
void target_0223ac40(void); /* DWCUtilAutoConnectIntro_WaitFadeOut, below */
void target_0223ad70(void); /* scenesetusbcomplete_procInit1, below */
void target_0223ad94(void); /* scenesetusbcomplete_procScene, below */
void target_0223ada4(void); /* scenesetusbcomplete_draw, below */
void target_0223ade4(void); /* scenesetusbcomplete_endScene1, below */
void scenesetusbcomplete_wait(void);
void scenesetusbready_procInit1(void);
void target_0223b038(void); /* scenesetusbready_procScene, below */
void target_0223b04c(void); /* scenesetusbready_input, below */
void target_0223b084(void); /* scenesetusbready_draw, below */
void scenesetusbready_button(void);
void scenesetusbready_endScene1(void);
int scenesetusbready1_isFold(void);
void scenesetusbready1_procInit1(void);
void target_0223b3f8(void); /* scenesetusbready1_procScene, below */
void target_0223b40c(void); /* scenesetusbready1_input, below */
void target_0223b444(void); /* scenesetusbready1_draw, below */
void scenesetusbready1_button(void);
void scenesetusbready1_endScene1(void);

/* ---- "Tap OK to start a connection test." (scenesettestconfirm.c) ---- */

/* Fades the page in. */
void scenesettestconfirm_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS);
    DWCi_ChangeScene(scenesettestconfirm_procInit1);
}

/* Waits for the button of the message window. */
void DWCUtilAutoConnectIntro_WaitDialog(void) {
    target_0223ac04(); /* scenesettestconfirm_draw */
    target_0223ac08(); /* DWCUtilAutoConnectIntro_Input */
    if (DWCi_WINlGet() == DWC_UTIL_WINDOW_FIRST) {
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CONFIRM);
        DWCi_WINlEnd();
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CONFIRM);
        DWCi_ChangeScene(target_0223ac0c); /* scenesettestconfirm_endScene1 */
    }
}

/* Nothing on this page moves. */
void scenesettestconfirm_draw(void) {
}

/* The message window handles the keys. */
void DWCUtilAutoConnectIntro_Input(void) {
}

/* Once the message window is gone, fades the page out. */
void scenesettestconfirm_endScene1(void) {
    if (!DWCi_WINlIsInit()) {
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS, DWC_UTIL_FADE_FRAMES);
        DWCi_ChangeScene(target_0223ac40); /* DWCUtilAutoConnectIntro_WaitFadeOut */
    }
}

/* Once it is faded out, starts the test. */
void DWCUtilAutoConnectIntro_WaitFadeOut(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS);
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneSetTest);
    }
}

/* ---- The USB Connector is set up (scenesetusbcomplete.c) ---- */

/* Fades the page in. */
void scenesetusbcomplete_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(target_0223ad70); /* scenesetusbcomplete_procInit1 */
}

/* Waits for the page to fade in. */
void scenesetusbcomplete_procInit1(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        DWCi_ChangeScene(target_0223ad94); /* scenesetusbcomplete_procScene */
    }
}

/* One frame of the page. */
void scenesetusbcomplete_procScene(void) {
    scenesetusbcomplete_wait();
    target_0223ada4(); /* scenesetusbcomplete_draw */
}

/* Nothing on this page moves. */
void scenesetusbcomplete_draw(void) {
}

/* Fades the page out. */
void DWCUtilUsbDone_FadeOut(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_0223ade4); /* scenesetusbcomplete_endScene1 */
}

/* Once it is faded out, goes on to the connection test. */
void scenesetusbcomplete_endScene1(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB) && !DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
        DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
        DWCi_SetParam_(0, 0);
        DWCi_SetParam2_(0, 2);
        DWCi_ChangeScene(DWCi_SceneSetTestConfirm);
    }
}

/* ---- "Insert the Nintendo Wi-Fi USB Connector" (scenesetusbready.c) ---- */

/* Fades the page in. */
void scenesetusbready_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(scenesetusbready_procInit1);
}

/* Once the buttons are in place, lets the player press them. */
void scenesetusbready_procInit2(void) {
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_HIDDEN) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(target_0223b038); /* scenesetusbready_procScene */
    }
}

/* One frame of the page. */
void scenesetusbready_procScene(void) {
    target_0223b04c(); /* scenesetusbready_input */
    target_0223b084(); /* scenesetusbready_draw */
    scenesetusbready_button();
}

/* A and B press the buttons. */
void scenesetusbready_input(void) {
    if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_A)) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CONFIRM);
    }
    if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_B)) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
    }
}

/* Nothing on this page moves. */
void scenesetusbready_draw(void) {
}

/* A button was pressed: lets it be seen. */
void scenesetusbready_endScene(void) {
    DWCi_BTNlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(scenesetusbready_endScene1);
}

/* ---- Looking for the USB Connector (scenesetusbready1.c) ---- */

/* Fades the page in. */
void scenesetusbready1_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(scenesetusbready1_procInit1);
}

/* Once the buttons are in place, lets the player press them. */
void scenesetusbready1_procInit2(void) {
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_HIDDEN) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(target_0223b3f8); /* scenesetusbready1_procScene */
    }
}

/* One frame of the page. */
void scenesetusbready1_procScene(void) {
    target_0223b40c(); /* scenesetusbready1_input */
    target_0223b444(); /* scenesetusbready1_draw */
    scenesetusbready1_button();
}

/* B or a closed lid presses "cancel". */
void scenesetusbready1_input(void) {
    if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_B)) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
        return;
    }
    if (scenesetusbready1_isFold()) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
    }
}

/* Nothing on this page moves. */
void scenesetusbready1_draw(void) {
}

/* A button was pressed: lets it be seen. */
void scenesetusbready1_endScene(void) {
    DWCi_BTNlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(scenesetusbready1_endScene1);
}
