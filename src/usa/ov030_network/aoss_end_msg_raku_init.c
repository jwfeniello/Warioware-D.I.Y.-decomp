#include "wwdiy/dwc_util.h"

extern DwcUtilAossInfo *DWCi_AOSSlEnd_bss_022556c8;               /* gDwcUtilAoss.info */
int AOSSi_EndLocal(void);
int ATERMi_ApConfigStart(int channels, int timeout, void (*callback)(), void (*allocate)(), void (*release)(),
                         int stack);
void rakuraku_cbConfig();
void rakuraku_memAlloc();
void rakuraku_memFree();
void OS_Terminate(void);
void OS_Sleep(int milliseconds);

/* ---- AOSS setup (libaoss.c) ---- */

/* Ends the AOSS setup; `save` keeps the settings it received. */
void DWCi_AOSSlEnd(s32 save) {
    AOSSi_EndLocal();
    if (save != 0) {
        if (gDwcUtilAoss.info->status == 0 && gDwcUtilAoss.done == 1) {
            DWCi_SETTINGlSetAoss(gDwcUtilAoss.info->security);
        }
    }
    DWCi_HEAPlFree_(&DWCi_AOSSlEnd_bss_022556c8);
}

/* ---- Message files (message.c) ---- */

/* Makes room for eight message files. */
void DWCi_MSGlInit(void) {
    DwcUtilMessages *messages;

    messages = DWCi_HEAPlAllocEx(sizeof(DwcUtilMessages), 4);
    gDwcUtilMessages = messages;
    gDwcUtilMessages->freeFiles = DWCi_QUElFormEx(8, messages, sizeof(DwcUtilMessageFile));
}

/* Loads a message file: after a header of 0x20 bytes, the section with the
 * offsets (its second word is its size), then the one with the texts. */
DwcUtilMessageFile *DWCi_MSGlRead(const char *path) {
    u32 size;
    u8 *data;
    u8 *section;
    DwcUtilMessageFile *file;

    file = DWCi_QUElPopBack(gDwcUtilMessages->freeFiles);
    data = DWCi_ARClReadEx(path, &size, 4);
    section = data + 0x20;
    file->data = data;
    file->offsets = (u32 *)(section + 0x10);
    file->texts = section + *(s32 *)(section + 4) + 8;
    return file;
}

/* ---- Rakuraku setup (rakuraku.c) ---- */

/* Starts waiting for the setup button of a Rakuraku access point. */
void DWCi_RAKUlInit(void) {
    gDwcUtilRakuMemory = DWCi_HEAPlAllocEx(12, -4);
    if (ATERMi_ApConfigStart(0xF, 0x40, rakuraku_cbConfig, rakuraku_memAlloc, rakuraku_memFree, 0x800) != 1) {
        OS_Terminate();
    }
    OS_Sleep(10);
}
