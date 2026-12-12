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
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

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

