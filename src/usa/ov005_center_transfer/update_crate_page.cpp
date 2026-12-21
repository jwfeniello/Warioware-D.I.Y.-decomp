#include "wwdiy/center.h"
#include "wwdiy/key_input.h"
/* SELECT + Down + R + L + X (PAD_BUTTON_* bits) */
#define RECORD_NUMBER_KEYS 0x784
extern "C" {
extern int gCenterCrateKind, gCenterCrateSlot, gCenterCrateOwner;
extern KeyInput gKeyInput;
extern const char str_05d_05d_05d_05d[]; /* "%05d-%05d-%05d-%05d" */
extern SceneCallback gNoCallback, gCenterStepLeaveCrateOffline_3;
int CanRunStep(CenterScene *), IsWindowClosed(CenterScene *),
    ShowWifiErrorWhenClosed(CenterScene *, SceneCallback offline, SceneCallback retry);
CenterCrateSlot *GetOpenCrateSlot(CenterScene *, int kind, int slot);
void MemClear(void *, int), snprintf(char *, int, const char *, ...),
    DrawBoardText(CenterScene *, char *, int x, int y, int align, int color),
    QueueCanvasToVram(void *, int target, int offset);
}

/* Step of an open crate: watches the connection. In a friend's crate,
 * holding SELECT, Down, L, R and X on a product writes its record and file
 * numbers on the screen (probably for reporting a product). */
extern "C" void UpdateCratePage(CenterScene *scene) {
    int fileId;
    if (!CanRunStep(scene))
        return;
    if (IsWindowClosed(scene)) {
        CenterCrateSlot *record = GetOpenCrateSlot(scene, gCenterCrateKind, gCenterCrateSlot);
        if (gCenterCrateOwner && record->filled &&
            ((gKeyInput.enabled ? gKeyInput.pressed : 0) & RECORD_NUMBER_KEYS) &&
            (gKeyInput.enabled ? gKeyInput.held : 0) == RECORD_NUMBER_KEYS) {
            char text[24];
            MemClear(text, 24);
            int recordId, recordHigh, recordLow, fileHigh, fileLow;
            recordId = record->recordId;
            fileId = record->fileId;
            recordHigh = recordId / 100000;
            recordLow = recordId % 100000;
            fileHigh = fileId / 100000;
            fileLow = fileId % 100000;
            snprintf(text, 24, str_05d_05d_05d_05d, recordHigh, recordLow, fileHigh, fileLow);
            text[23] = 0;
            CENTER_CANVAS_METHODS(&scene->text28BD8.charCanvas)
                ->clearArea(&scene->text28BD8.charCanvas, 0, 96, 0, 160, 16);
            DrawBoardText(scene, text, 252, 4, 32, 1);
            QueueCanvasToVram(&scene->text28BD8, 22, 32);
        }
    }
    if (ShowWifiErrorWhenClosed(scene, gCenterStepLeaveCrateOffline_3, gNoCallback))
        return;
}
