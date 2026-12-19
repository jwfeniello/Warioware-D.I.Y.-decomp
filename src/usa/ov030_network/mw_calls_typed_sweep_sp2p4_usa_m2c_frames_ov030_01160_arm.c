/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesettest_initAc ov030_0223a49c_usa_m2c_sweep_sp2p4_frame_10
#define DWC_AC_Create target_0220c300
#define gTestAccessPointConfig target_0224ee24
#define MIi_CpuCopy32 target_02095540
#define DWCi_AC_InsertApInfo target_0220c7c4
#define scenesettest_taskAc target_0223a6ec
#define DWCi_SETTINGlGet target_0223c5d8
#define DWCi_GetParam2_ target_0222de88
#define gDwcUtilTestPage target_0225577c
#define DWCi_TSKlForm target_02244b80
/* NAMES END */
#include "wwdiy/dwc_util.h"

extern u32 gTestAccessPointConfig[3];
void MIi_CpuCopy32(const void *source, void *target, int size);
int DWC_AC_Create(void *config);
void DWCi_AC_InsertApInfo(int connection, DwcUtilSettingsEdit *settings);   /* gives the connection these settings */
void scenesettest_taskAc();

/* Starts connecting. A test of the settings being edited (value 3 of the
 * scene 0) uses them before they are saved; 2 tests the USB Connector. */
void scenesettest_initAc(void) {
    struct {
        s32 testedAs;
        u32 config[2];                              /* 0x04 for DWC_AC_Create, 12 bytes */
        u8 unused0C[2];
        s8 connection;                              /* 0x0E 1-3, 4 the USB Connector */
        u8 unused0F[1];
    } frame;
    s32 started;
    DwcUtilSettingsEdit *settings;

    settings = DWCi_SETTINGlGet();
    MIi_CpuCopy32(gTestAccessPointConfig, frame.config, 12);
    DWCi_GetParam2_(NULL, &frame.testedAs);
    if (frame.testedAs == 2) {
        frame.connection = 4;
    } else {
        frame.connection = settings->connection + 1;
    }
    started = DWC_AC_Create(frame.config);
    gDwcUtilTestPage.started = started;
    if (started != 0 && frame.testedAs == 0) {
        DWCi_AC_InsertApInfo(settings->connection, settings);
    }
    DWCi_TSKlForm(DWC_UTIL_TASKS_FRAME, scenesettest_taskAc, NULL, DWC_UTIL_TASK_PRIORITY);
}
