/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DecrementMenuScrollIndex ov004_021ea1f0_usa_context
#define SetSceneSettingValue_0B5A_2B7A ov004_021ea444_usa_context
#define SetSceneSettingValue_2B7E_2B7C ov004_021ea114_usa_context
#define GetSceneSelectionIndex_021ea4b8 target_021ea4b8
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


extern s16 target_020c0b5a;
extern s16 target_021a2b7a;
extern s16 target_021a2b7c;
extern s16 target_021a2b7e;
extern s32 GetSceneSelectionIndex_021ea4b8();
extern u8 target_021a2b71;

void DecrementMenuScrollIndex(void *arg0, s32 arg1) {
    switch (arg1) {
    case 1:
        if (target_021a2b7e != 0) {
            target_021a2b7e -= 1;
        }
        return;
    case 4:
        if (GetSceneSelectionIndex_021ea4b8(arg0, arg1) != 0) {
            target_021a2b7c -= 1;
        }
        return;
    }
}

void SetSceneSettingValue_0B5A_2B7A(s32 arg0, s16 arg1, s32 arg2) {
    switch (arg1) {
    case 1:
        target_020c0b5a = (s16) arg2;
        return;
    case 4:
        switch (target_021a2b71) {
        case 2:
            target_021a2b7a = arg2 + 0xE;
            return;
        case 0:
            target_021a2b7a = (s16) arg2;
            return;
        case 1:
            target_021a2b7a = arg2 + 6;
            return;
        }
        break;
    }
}

void SetSceneSettingValue_2B7E_2B7C(s32 arg0, s16 arg1, s32 arg2) {
    switch (arg1) {
    case 1:
        target_021a2b7e = (s16) arg2;
        return;
    case 4:
        switch (target_021a2b71) {
        case 2:
            target_021a2b7c = arg2 + 8;
            return;
        case 0:
            target_021a2b7c = (s16) arg2;
            return;
        case 1:
            target_021a2b7c = arg2 + 3;
            return;
        }
        break;
    }
}

