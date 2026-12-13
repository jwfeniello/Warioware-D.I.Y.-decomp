/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupMemoryRegionCommand main_02094080_usa_angr
#define SetCardCommandWord target_0209393c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

extern char target_027e0000[];
extern char target_00000000[];
extern char target_00000800[];
extern char target_027e0080[];
extern char target_023e0000[];
extern char target_027ff680[];
extern char target_037f8000[];

struct MainExState {
    u32 unk0;
    u32 enabled;
};
extern struct MainExState target_021d48d8;

extern u32 SetCardCommandWord(void);

void *SetupMemoryRegionCommand(int id)
{
    switch (id) {
    case 0:
        return (void *)target_023e0000;
    case 2:
        if (!target_021d48d8.enabled || (SetCardCommandWord() & 3) == 1) {
            return 0;
        } else {
            return (void *)0x2700000;
        }
    case 3:
        return (void *)0x2000000;
    case 4:
    {
        u32 irqStackLo = (u32)target_027e0000 + 0x3f80 - (u32)target_00000800;
        u32 sysStackLo;
        if (!(s32)target_00000000) {
            sysStackLo = (u32)target_027e0000;
            if (sysStackLo < (u32)target_027e0080) {
                sysStackLo = (u32)target_027e0080;
            }
        } else if ((s32)target_00000000 < 0) {
            sysStackLo = (u32)target_027e0080 - (s32)target_00000000;
        } else {
            sysStackLo = irqStackLo - (s32)target_00000000;
        }
        return (void *)sysStackLo;
    }
    case 5:
        return (void *)target_027ff680;
    case 6:
        return (void *)target_037f8000;
    default:
        return 0;
    }
}
