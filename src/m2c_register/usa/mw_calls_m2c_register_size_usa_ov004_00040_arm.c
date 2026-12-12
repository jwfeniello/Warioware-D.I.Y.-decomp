/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySceneSettingSelection ov004_021e657c_usa_m2c_register
#define SetSceneSettingValue_2B7E_2B7C target_021ea114
#define SetSceneSettingValue_0B5A_2B7A target_021ea444
#define GetSceneSelectionIndex_021ea560 target_021ea560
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


 SetSceneSettingValue_2B7E_2B7C();
 SetSceneSettingValue_0B5A_2B7A();
extern M2C_UNK target_021cad24;
extern u8 target_021a2b71;
s16 GetSceneSelectionIndex_021ea4b8();
s16 GetSceneSelectionIndex_021ea560();

void ApplySceneSettingSelection(void *arg0, u8 arg1) {
    s16 var_r6;
    void *var_r5;
    u8 var_r4;
    u8 temp_r2;
    u8 temp_r2_3;
    u8 temp_r2_2;

    var_r4 = arg1;
    var_r5 = arg0;
    switch (var_r4) {
    case 1:
        if (GetSceneSelectionIndex_021ea560() != -1) {
            return;
        }
        var_r6 = (s16) M2C_FIELD(&target_021cad24, s32 *, 0xB48);
        SetSceneSettingValue_0B5A_2B7A(var_r5, var_r4, var_r6);
        if ((s32) var_r6 > 0xC) {
            var_r6 = 0xC;
        }
        SetSceneSettingValue_2B7E_2B7C(var_r5, var_r4, var_r6);
        return;
    case 3:
        if ((u32) M2C_FIELD(var_r5, u8 *, 0x2B38) <= 6U) {
            target_021a2b71 = 0;
            return;
        }
        if ((u32) M2C_FIELD(var_r5, u8 *, 0x2B39) <= 8U) {
            target_021a2b71 = 1;
            return;
        }
        if ((u32) M2C_FIELD(var_r5, u8 *, 0x2B3A) <= 8U) {
            target_021a2b71 = 2;
        }
        return;
    case 4:
        switch (target_021a2b71) {
        case 0:
            temp_r2 = M2C_FIELD(var_r5, u8 *, 0x2B38);
            if ((u32) temp_r2 <= 6U) {
                var_r6 = temp_r2 - 1;
                SetSceneSettingValue_0B5A_2B7A(arg0, arg1, var_r6);
                var_r6 -= 3;
                if ((s32) var_r6 < 0) {
                    var_r6 = 0;
                }
                SetSceneSettingValue_2B7E_2B7C(var_r5, var_r4, var_r6);
                return;
            }
            SetSceneSettingValue_0B5A_2B7A(var_r5, var_r4, GetSceneSelectionIndex_021ea560());
            SetSceneSettingValue_2B7E_2B7C(var_r5, var_r4, GetSceneSelectionIndex_021ea4b8(var_r5, var_r4));
            return;
        case 1:
            temp_r2_2 = M2C_FIELD(var_r5, u8 *, 0x2B39);
            if ((u32) temp_r2_2 <= 8U) {
                var_r6 = temp_r2_2 - 1;
                SetSceneSettingValue_0B5A_2B7A(arg0, arg1, var_r6);
                var_r6 -= 3;
                if ((s32) var_r6 < 0) {
                    var_r6 = 0;
                }
                SetSceneSettingValue_2B7E_2B7C(var_r5, var_r4, var_r6);
                return;
            }
            SetSceneSettingValue_0B5A_2B7A(var_r5, var_r4, GetSceneSelectionIndex_021ea560());
            SetSceneSettingValue_2B7E_2B7C(var_r5, var_r4, GetSceneSelectionIndex_021ea4b8(var_r5, var_r4));
            return;
        case 2:
            temp_r2_3 = M2C_FIELD(var_r5, u8 *, 0x2B3A);
            if ((u32) temp_r2_3 <= 8U) {
                var_r6 = temp_r2_3 - 1;
                SetSceneSettingValue_0B5A_2B7A(arg0, arg1, var_r6);
                var_r6 -= 3;
                if ((s32) var_r6 < 0) {
                    var_r6 = 0;
                }
                SetSceneSettingValue_2B7E_2B7C(var_r5, var_r4, var_r6);
                return;
            }
            SetSceneSettingValue_0B5A_2B7A(var_r5, var_r4, GetSceneSelectionIndex_021ea560());
            SetSceneSettingValue_2B7E_2B7C(var_r5, var_r4, GetSceneSelectionIndex_021ea4b8(var_r5, var_r4));
            return;
        }
        break;
    }
}

