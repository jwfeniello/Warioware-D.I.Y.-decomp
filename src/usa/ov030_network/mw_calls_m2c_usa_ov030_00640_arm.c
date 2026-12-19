/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_COMMENTlDelete ov030_02229dc8_usa_m2c
#define DWCi_HLlEnd ov030_0222a30c_usa_m2c
#define DWCi_HLlInit ov030_0222a294_usa_m2c
#define DWCi_COMMENTlDispEx ov030_02229cf4_usa_m2c
#define DWCi_CMNlLoadResource target_02229e60
#define gDwcUtilCommentShown target_0225566c
#define GX_LoadBG1Scr target_02091b44
#define gDwcUtilHeadline target_022556b4
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define DWCi_FNTlDrawRect target_022432e8
#define DWCi_FNTlRenewBg target_02243454
#define DWCi_HEAPlFree_ target_022438d8
#define GXS_LoadBG0Scr target_02091ae4
#define GX_LoadBG1Char target_02091d84
#define str_char_jtNull_nsc_l target_02250ac4
#define str_char_jbBgHl_ncg_l target_02250cf8
#define gDwcUtilMessageFile target_022556f8
#define DWCi_CMNlFontFlag target_0222a058
#define DWCi_Entry target_0222dec0
#define DWCi_FNTlFormBgEx target_02242ec8
#define DWCi_MSGlGetEx target_0222e034
#define DWCi_HEAPlAllocEx target_022438b4
/* NAMES END */
#include "wwdiy/dwc_core.h"

void GX_LoadBG1Scr();
void DWCi_CMNlLoadResource();
void DWCi_FNTlDeleteBgLcd();
void DWCi_FNTlDrawRect();
void DWCi_FNTlRenewBg();        /* frees a text form */
void DWCi_HEAPlFree_();        /* frees, and clears the pointer */
void GXS_LoadBG0Scr();
void GX_LoadBG1Char();
extern char str_char_jtNull_nsc_l[];
extern char str_char_jbBgHl_ncg_l[];
extern char *target_02250ca8[2];       /* the headline's screen data for each way in */
extern void *gDwcUtilMessageFile;
extern u8 gDwcUtilCommentShown;
extern void *gDwcUtilHeadline;
s32 DWCi_CMNlFontFlag();
s32 DWCi_Entry();
s32 DWCi_FNTlFormBgEx();
u16 *DWCi_MSGlGetEx();
void *DWCi_HEAPlAllocEx();       /* allocates */

#define SUB_BG0_OFFSET (*(s32 *)0x04001010)

/* Takes the comment off the upper screen; 0 if there is none. */
s32 DWCi_COMMENTlDelete(void) {
    if (gDwcUtilCommentShown == 0) {
        return 0;
    }
    DWCi_FNTlDeleteBgLcd(1);
    gDwcUtilCommentShown = 0;
    return 1;
}

void DWCi_HLlEnd(void) {
    DWCi_HEAPlFree_(&gDwcUtilHeadline);
}

/* Prepares the headline at the top of the settings pages. */
void DWCi_HLlInit(void) {
    s32 entry;

    gDwcUtilHeadline = DWCi_HEAPlAllocEx(0xC0, 4);
    DWCi_CMNlLoadResource(str_char_jbBgHl_ncg_l, GX_LoadBG1Char);
    entry = DWCi_Entry();
    switch (entry) {
    case 0:
        DWCi_CMNlLoadResource(target_02250ca8[0], GX_LoadBG1Scr);
        return;
    case 1:
        DWCi_CMNlLoadResource(target_02250ca8[1], GX_LoadBG1Scr);
        return;
    }
}

/* Shows a message with values filled in on the upper screen; 0 if there is
 * one already. */
s32 DWCi_COMMENTlDispEx(s32 messageId, s32 value1, s32 value2) {
    s32 form;
    u16 *text;

    if (gDwcUtilCommentShown != 0) {
        return 0;
    }
    DWCi_CMNlLoadResource(str_char_jtNull_nsc_l, GXS_LoadBG0Scr);
    SUB_BG0_OFFSET = 0x01920000;
    form = DWCi_FNTlFormBgEx(1, 0);
    text = DWCi_MSGlGetEx(gDwcUtilMessageFile, messageId, value1, value2);
    DWCi_FNTlDrawRect(form, 0x14U, 0U, 0xD8U, 0x40, 2, DWCi_CMNlFontFlag(), text);
    DWCi_FNTlRenewBg(form);
    gDwcUtilCommentShown = 1;
    return 1;
}
