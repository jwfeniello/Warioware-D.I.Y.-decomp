/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowEditorRuleListPanels ov019_021efb48_usa_native_null
#define PositionEditorPanel_02204278 target_02204278
#define IsObjectRuleSlotUsed target_02030a34
#define IsEditorRuleSet target_02030ad8
#define PositionEditorPanel_022041c0 target_022041c0_a2
#define PositionEditorList target_02203818
#define PositionEditorSelectionList target_02203fc4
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" M2C_UNK target_021cad24;
extern "C" s32 IsObjectRuleSlotUsed(void *, s32, s32);
extern "C" s32 IsEditorRuleSet(s32, s32);
extern "C" void  PositionEditorPanel_022041c0(void *, Callback);
extern "C" void PositionEditorList(void *);
extern "C" void PositionEditorSelectionList(void *);
extern "C" void PositionEditorPanel_02204278(void *, Callback);

extern "C" void ShowEditorRuleListPanels(void *arg0, void *arg1) {
    s32 temp_r0;

    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    M2C_FIELD(arg1, Callback *, 0x5C) = 0;
    M2C_FIELD(arg1, Callback *, 0xB4) = 0;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2B730);
    switch (temp_r0) {
    case 0x1:
        if (IsObjectRuleSlotUsed((void *) M2C_FIELD(&target_021cad24, s32 *, 0xB2C), M2C_FIELD(arg0, s32 *, 0x2B768), M2C_FIELD(arg0, s32 *, 0x2B76C)) != 0) {
            PositionEditorList(arg0);
            PositionEditorPanel_022041c0(arg0, static_cast<Callback>(0));
            return;
        }
        PositionEditorPanel_02204278(arg0, static_cast<Callback>(0));
        return;
    case 0x40:
        if (IsEditorRuleSet(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), M2C_FIELD(arg0, s32 *, 0x2B76C)) != 0) {
            PositionEditorSelectionList(arg0);
            return;
        }
        PositionEditorPanel_02204278(arg0, static_cast<Callback>(0));
        return;
    }
}

