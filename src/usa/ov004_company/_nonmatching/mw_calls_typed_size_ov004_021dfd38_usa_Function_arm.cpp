/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartCompanyScene ov004_021dfd38_usa_Function
#define gCompanyRoom target_021a2b5d
#define gSaveManager target_021a2d24
#define gCompanyDoor target_021a2b5c
#define gCompanyJobTop target_021a2b7e
#define gCompanyStep target_021a2b7a
#define gCompanyStepTop target_021a2b7c
#define gCompanyLessonKind target_021a2b73
#define gCompanyLesson target_021a2b71
#define gCompanyEntry target_021a2b76
#define gCompanyJob target_020c0b5a
#define StartCompanyScene_bss_021a2b61 target_021a2b61
#define StartCompanyScene_bss_021a2b69 target_021a2b69
#define CountCompletedJobGroups target_021e3e34
#define CountCompletedTechniqueGroups target_021e3ea4
#define SetUpCompanyScene target_021dfe7c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;

extern "C" u8 target_021a2b72[];
extern "C" u8 gSaveManager[];
extern "C" u8 gCompanyRoom[];
extern "C" u8 gCompanyDoor[];
extern "C" u8 gCompanyJobTop[];
extern "C" u8 gCompanyStep[];
extern "C" u8 gCompanyStepTop[];
extern "C" u8 gCompanyLessonKind[];
extern "C" u8 gCompanyLesson[];
extern "C" u8 gCompanyEntry[];
extern "C" u8 target_021a2b6d[];
extern "C" u8 target_021a2b64[];
extern "C" u8 target_021a2b6f[];
extern "C" u8 target_021a2b6c[];
extern "C" u8 gCompanyJob[];
extern "C" u8 StartCompanyScene_bss_021a2b61[];
extern "C" u8 StartCompanyScene_bss_021a2b69[];
extern "C" u8 CountCompletedJobGroups(u8 *p);
extern "C" u8 CountCompletedTechniqueGroups(u8 *p);
extern "C" void SetUpCompanyScene(u8 *p);

#define B(x) (*(u8 *)(x))
#define H(x) (*(u16 *)(x))

/* Vtable slot 2: opens the company. From the main menu it starts in the
 * lobby with every list at its top and remembers what is open (the
 * MakerMatics, the dojo, the groups of jobs and techniques done), so that a
 * change can be announced; otherwise it starts in the room of a problem (6)
 * or of an example (7). */
extern "C" void StartCompanyScene(u8 *p)
{
    u8 mode = B(target_021a2b72);
    u8 *g = gSaveManager;
    if (mode == 0) {
        B(p + 0x2b48) = 1;
        B(gCompanyRoom) = 0;
        B(gCompanyDoor) = 0;
        B(target_021a2b6d) = B(g + 0x6b6);
        B(target_021a2b64) = B(g + 0x6b7);
        B(target_021a2b6f) = B(g + 0x6b8);
        u8 v = B(g + 0x2b23);
        H(gCompanyJob) = 0xffff;
        H(gCompanyJobTop) = 0;
        H(gCompanyStep) = 0;
        H(gCompanyStepTop) = 0;
        B(gCompanyLessonKind) = 0;
        B(gCompanyLesson) = 0;
        H(gCompanyEntry) = 0;
        B(target_021a2b6c) = v;
        B(StartCompanyScene_bss_021a2b61) = CountCompletedJobGroups(p);
        B(StartCompanyScene_bss_021a2b69) = CountCompletedTechniqueGroups(p);
    } else if (mode == 1) {
        B(gCompanyRoom) = 6;
    } else if (mode == 2) {
        B(gCompanyRoom) = 7;
    }
    SetUpCompanyScene(p);
}
