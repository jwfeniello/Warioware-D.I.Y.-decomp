/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCUtilPageMulti4_WaitFadeOut ov030_02231f08_usa_call
#define scenesetaplist_procInit ov030_022323f4_usa_call
#define scenesetaplist_procInit2 ov030_02232484_usa_call
#define scenesetaplist_procScene ov030_022324ac_usa_call
#define scenesetaplist_endScene ov030_02232a90_usa_call
#define scenesetaplist_procError ov030_022334f4_usa_call
#define scenesetaplist_procError1 ov030_02233520_usa_call
#define scenesetedit32_procInit ov030_02233738_usa_call
#define scenesetedit32_procInit1 ov030_0223378c_usa_call
#define scenesetedit32_procInit2 ov030_02233808_usa_call
#define scenesetedit32_procScene ov030_02233828_usa_call
#define scenesetedit32_draw ov030_022339f8_usa_call
#define DWCUtilWepKeyboard_StartClose ov030_022339fc_usa_call
#define scenesetedit32_endScene1 ov030_02233a18_usa_call
#define scenesetedit32_procError ov030_02234018_usa_call
#define sceneseteditaddress_procInit ov030_022342b8_usa_call
#define sceneseteditaddress_procInit2 ov030_02234398_usa_call
#define sceneseteditaddress_procScene ov030_022343b8_usa_call
#define sceneseteditaddress_draw ov030_0223476c_usa_call
#define DWCUtilAddressEdit_EndEntry ov030_02234770_usa_call
#define sceneseteditaddress_endScene1 ov030_0223478c_usa_call
#define sceneseteditaddress_procError ov030_02234ce0_usa_call
#define DWCi_SceneSetError ov030_02234d50_usa_call
#define sceneseterror_procInit ov030_02235160_usa_call
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlFade target_022429e0
#define DWCi_GXlVisible target_022434d0
#define DWCi_EFFlCheck target_022429bc
#define DWCi_SNDlPlay target_0223d1e0
#define DWCi_EFFlWait target_02242be0
#define DWCi_WINlGet target_0223e804
#define DWCi_WINlEnd target_0223e7c0
#define scenesetaplist_procInit1 target_02232448
#define scenesetaplist_input target_022324c0
#define scenesetaplist_draw target_02232714
#define scenesetaplist_button target_02232984
#define scenesetaplist_endScene1 target_02232ab0
#define scenesetedit32_input target_02233838
#define scenesetedit32_endScene2 target_02233a48
#define scenesetedit32_procError1 target_02234044
#define sceneseteditaddress_procInit1 target_0223430c
#define sceneseteditaddress_input target_022343c8
#define sceneseteditaddress_endScene2 target_022347bc
#define sceneseteditaddress_procError1 target_02234d0c
#define sceneseterror_initGraphics target_02234d6c
#define sceneseterror_drawMessage target_02234dec
#define sceneseterror_procInit1 target_02235194
#define DWCi_GXlInvisible target_02243524
#define DWCi_BTNlEnable target_02229808
#define gDwcUtilTextEntry target_02255740
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define DWCi_COMMENTlDelete target_02229dc8
#define DWCi_SetParam_ target_0222de38
#define DWCi_SetParam2_ target_0222de74
#define DWCi_SceneSetTestConfirm target_0223aa28
#define DWCi_BTNlGet target_02229794
#define DWCi_BTNlDisable target_02229820
#define DWCi_WINlIsInit target_0223e818
#define DWCi_SBlEnable target_0223bb6c
#define DWCi_KBlInit target_0222a590
#define DWCi_KBlSetErase target_0222a93c
#define DWCi_KBlSetInput target_0222a950
#define DWCi_KBlGet target_0222a928
#define DWCi_KBlEnd target_0222a8f4
#define DWCi_KB10lGet target_0222c5ac
#define DWCi_KB10lEnd target_0222c578
/* NAMES END */
#include "wwdiy/dwc_util.h"

void scenesetaplist_procInit1(void);
void target_022324ac(void); /* scenesetaplist_procScene, below */
void scenesetaplist_input(void);
void scenesetaplist_draw(void);
void scenesetaplist_button(void);
void scenesetaplist_endScene1(void);
void target_02233520(void); /* scenesetaplist_procError1, below */
void target_0223378c(void); /* scenesetedit32_procInit1, below */
void target_02233808(void); /* scenesetedit32_procInit2, below */
void target_02233828(void); /* scenesetedit32_procScene, below */
void scenesetedit32_input(void);
void target_022339f8(void); /* scenesetedit32_draw, below */
void target_02233a18(void); /* scenesetedit32_endScene1, below */
void scenesetedit32_endScene2(void);
void scenesetedit32_procError1(void);
void sceneseteditaddress_procInit1(void);
void target_022343b8(void); /* sceneseteditaddress_procScene, below */
void sceneseteditaddress_input(void);
void target_0223476c(void); /* sceneseteditaddress_draw, below */
void target_0223478c(void); /* sceneseteditaddress_endScene1, below */
void sceneseteditaddress_endScene2(void);
void sceneseteditaddress_procError1(void);
void sceneseterror_initGraphics(void);
void sceneseterror_drawMessage(void);
void target_02235160(void); /* sceneseterror_procInit, below */
void sceneseterror_procInit1(void);

/* ---- "AOSS setup is complete" (scenesetaosscomplete.c) ---- */

/* Once it is faded out, goes on to the connection test. */
void DWCUtilPageMulti4_WaitFadeOut(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB) && !DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
        DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
        DWCi_SetParam_(0, 0);
        DWCi_SetParam2_(0, 1);
        DWCi_ChangeScene(DWCi_SceneSetTestConfirm);
    }
}

/* ---- The access points found (scenesetaplist.c) ---- */

/* Fades the page in. */
void scenesetaplist_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_LIST_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_LIST_LAYERS);
    DWCi_ChangeScene(scenesetaplist_procInit1);
}

/* Once the buttons are in place, lets the player press them. */
void scenesetaplist_procInit2(void) {
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_HIDDEN) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(target_022324ac); /* scenesetaplist_procScene */
    }
}

/* One frame of the page. */
void scenesetaplist_procScene(void) {
    scenesetaplist_input();
    scenesetaplist_draw();
    scenesetaplist_button();
}

/* A button was pressed: lets it be seen. */
void scenesetaplist_endScene(void) {
    DWCi_BTNlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(scenesetaplist_endScene1);
}

/* Closes the message window at the press of its button. */
void scenesetaplist_procError(void) {
    if (DWCi_WINlGet() == DWC_UTIL_WINDOW_FIRST) {
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CONFIRM);
        DWCi_WINlEnd();
        DWCi_ChangeScene(target_02233520); /* scenesetaplist_procError1 */
    }
}

/* Once the message window is gone, back to the list. */
void scenesetaplist_procError1(void) {
    if (!DWCi_WINlIsInit()) {
        DWCi_BTNlEnable();
        DWCi_SBlEnable();
        DWCi_ChangeScene(target_022324ac); /* scenesetaplist_procScene */
    }
}

/* ---- Entering the SSID or the WEP key (scenesetedit32.c) ---- */

/* Fades the page in. */
void scenesetedit32_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(target_0223378c); /* scenesetedit32_procInit1 */
}

/* Once it is faded in, brings in the keyboard. Nothing can be erased from an
 * empty line, nor added to a full one. */
void scenesetedit32_procInit1(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB) && !DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        DWCi_KBlInit();
        DWCi_SNDlPlay(DWC_UTIL_SOUND_KEYBOARD_OPEN);
        if (gDwcUtilTextEntry->length == 0) {
            DWCi_KBlSetErase(0);
        }
        if (gDwcUtilTextEntry->length == DWC_UTIL_TEXT_ENTRY_MAX) {
            DWCi_KBlSetInput(0);
        }
        DWCi_ChangeScene(target_02233808); /* scenesetedit32_procInit2 */
    }
}

/* Waits for the keyboard. */
void scenesetedit32_procInit2(void) {
    if (DWCi_KBlGet() != DWC_UTIL_CODE_KEYBOARD_IDLE) {
        DWCi_ChangeScene(target_02233828); /* scenesetedit32_procScene */
    }
}

/* One frame of the page. */
void scenesetedit32_procScene(void) {
    scenesetedit32_input();
    target_022339f8(); /* scenesetedit32_draw */
}

/* Nothing on this page moves. */
void scenesetedit32_draw(void) {
}

/* The entry is over: lets the press be seen. */
void DWCUtilWepKeyboard_StartClose(void) {
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_02233a18); /* scenesetedit32_endScene1 */
}

/* Sends the keyboard away. */
void scenesetedit32_endScene1(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        DWCi_KBlEnd();
        DWCi_SNDlPlay(DWC_UTIL_SOUND_KEYBOARD_CLOSE);
        DWCi_ChangeScene(scenesetedit32_endScene2);
    }
}

/* Closes the message window at the press of its button. */
void scenesetedit32_procError(void) {
    if (DWCi_WINlGet() == DWC_UTIL_WINDOW_FIRST) {
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CONFIRM);
        DWCi_WINlEnd();
        DWCi_ChangeScene(scenesetedit32_procError1);
    }
}

/* ---- Entering an address (sceneseteditaddress.c) ---- */

/* Fades the page in. */
void sceneseteditaddress_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(sceneseteditaddress_procInit1);
}

/* Waits for the number pad. */
void sceneseteditaddress_procInit2(void) {
    if (DWCi_KB10lGet() != DWC_UTIL_CODE_PAD_IDLE) {
        DWCi_ChangeScene(target_022343b8); /* sceneseteditaddress_procScene */
    }
}

/* One frame of the page. */
void sceneseteditaddress_procScene(void) {
    sceneseteditaddress_input();
    target_0223476c(); /* sceneseteditaddress_draw */
}

/* Nothing on this page moves. */
void sceneseteditaddress_draw(void) {
}

/* The entry is over: lets the press be seen. */
void DWCUtilAddressEdit_EndEntry(void) {
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_0223478c); /* sceneseteditaddress_endScene1 */
}

/* Sends the number pad away. */
void sceneseteditaddress_endScene1(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        DWCi_KB10lEnd();
        DWCi_SNDlPlay(DWC_UTIL_SOUND_KEYBOARD_CLOSE);
        DWCi_ChangeScene(sceneseteditaddress_endScene2);
    }
}

/* Closes the message window at the press of its button. */
void sceneseteditaddress_procError(void) {
    if (DWCi_WINlGet() == DWC_UTIL_WINDOW_FIRST) {
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CONFIRM);
        DWCi_WINlEnd();
        DWCi_ChangeScene(sceneseteditaddress_procError1);
    }
}

/* ---- The test failed (sceneseterror.c) ---- */

/* Shows why the connection test failed. */
void DWCi_SceneSetError(void) {
    sceneseterror_initGraphics();
    sceneseterror_drawMessage();
    DWCi_ChangeScene(target_02235160); /* sceneseterror_procInit */
}

/* Fades the page in. */
void sceneseterror_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(sceneseterror_procInit1);
}
