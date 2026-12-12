/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessDeviceEntryAndWait main_0202c288_usa_narrow_args
#define WaitForDeviceWorker target_02007580
#define SetGroupAndFindUnused target_0202c4b0
#define WriteSaveRecordToCard target_0202c600_a2662840387
#define ReadSaveBlock target_0202c4e0_a3197533978
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

extern s32 target_0219f920;
s32 SetGroupAndFindUnused(void *, s32);
void WaitForDeviceWorker(void *);

void ProcessDeviceEntryAndWait(s32 *arg0, s32 arg1, s32 arg2) {
    extern void WriteSaveRecordToCard(void *, s32, s32, s32, s32);
    extern void ReadSaveBlock(void *, s32);
    s32 outgoing_0;

    if (SetGroupAndFindUnused(arg0, arg1) != 0) {
        ReadSaveBlock(arg0, arg1);
        WaitForDeviceWorker(&target_0219f920);
        outgoing_0 = 0;
        WriteSaveRecordToCard(arg0, arg1, arg2, 0, outgoing_0);
        WaitForDeviceWorker(&target_0219f920);
    }
}

