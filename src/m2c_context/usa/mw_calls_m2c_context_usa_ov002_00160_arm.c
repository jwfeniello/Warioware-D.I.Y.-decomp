/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSaveTableEntryC1EOrCD4 ov002_021ebe58_usa_context
#define GetSaveTableEntry2154Or220A ov002_021ebe18_usa_context
#define GetSaveTableEntryEF2OrFA8 ov002_021ebdd8_usa_context
#define GetSaveTableEntryD88OrE3E ov002_021ebd98_usa_context
#define IsMenuRecordValid ov002_021eb548_usa_context
#define GetSaveTableEntryC1E target_0202a510
#define GetSaveTableEntryCD4 target_0202a528
#define GetSaveTableEntryD88 target_0202a540
#define GetSaveTableEntryE3E target_0202a558
#define GetSaveTableEntryEF2 target_0202a570
#define GetSaveTableEntryFA8 target_0202a588
#define GetSaveTableEntry2154 target_0202a5e0
#define GetSaveTableEntry220A target_0202a5f8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))


extern s32 GetSaveTableEntryC1E();
extern s32 GetSaveTableEntryCD4();
extern s32 GetSaveTableEntryD88();
extern s32 GetSaveTableEntryE3E();
extern s32 GetSaveTableEntryEF2();
extern s32 GetSaveTableEntryFA8();
extern s32 GetSaveTableEntry2154();
extern s32 GetSaveTableEntry220A();

s32 GetSaveTableEntryC1EOrCD4(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    switch (arg1) {
    case 0:
        return (s32) GetSaveTableEntryC1E((s32) arg0, arg2, arg3);
    case 1:
        return (s32) GetSaveTableEntryCD4((s32) arg0, arg2, arg3);
    default:
        return 0;
    }
}

s32 GetSaveTableEntry2154Or220A(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    switch (arg1) {
    case 0:
        return (s32) GetSaveTableEntry2154((s32) arg0, arg2, arg3);
    case 1:
        return (s32) GetSaveTableEntry220A((s32) arg0, arg2, arg3);
    default:
        return 0;
    }
}

s32 GetSaveTableEntryEF2OrFA8(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    switch (arg1) {
    case 0:
        return (s32) GetSaveTableEntryEF2((s32) arg0, arg2, arg3);
    case 1:
        return (s32) GetSaveTableEntryFA8((s32) arg0, arg2, arg3);
    default:
        return 0;
    }
}

s32 GetSaveTableEntryD88OrE3E(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    switch (arg1) {
    case 0:
        return (s32) GetSaveTableEntryD88((s32) arg0, arg2, arg3);
    case 1:
        return (s32) GetSaveTableEntryE3E((s32) arg0, arg2, arg3);
    default:
        return 0;
    }
}

s32 IsMenuRecordValid(void *arg0, s32 arg1) {
    if (arg1 == 0) {
        return 0;
    }
    if (M2C_FIELD(arg1, s8 *, 1) == -1) {
        return 0;
    }
    if (M2C_FIELD(arg1, u16 *, 2) != 0) {
        return 1;
    }
    return 0;
}

