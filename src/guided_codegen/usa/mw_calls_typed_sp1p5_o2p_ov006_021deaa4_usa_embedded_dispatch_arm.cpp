/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateProfileSceneMic ov006_021deaa4_usa_embedded_dispatch
#define UpdateMenuTextScroll target_020437b0
#define UpdateMicPitchLevel target_02018410
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_021a2b3c;
extern "C" u8 UpdateMenuTextScroll(void *);
extern "C" void UpdateMicPitchLevel(void *);

struct MethodTable3 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual M2C_UNK invoke(...);
};
extern "C" void UpdateProfileSceneMic(void *arg0) {
    if (((u32) (M2C_FIELD(&target_021a2b3c, u8 *, 5) << 0x1E) >> 0x1F) != 0) {
        M2C_FIELD(arg0, s32 *, 0x11BEC) = 0;
    }
    M2C_FIELD(arg0, s32 *, 0x11BEC) = (s32) (M2C_FIELD(arg0, s32 *, 0x11BEC) + 1);
    UpdateMenuTextScroll(((u8 *)arg0) + 0x23E8);
    ((MethodTable3 *)(((u8 *)(arg0) + 0x38)))->invoke(M2C_FIELD((((u8 *)arg0) + M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, -0xC)), s32 *, 0x1C));
    UpdateMicPitchLevel(((u8 *)arg0) + 0x10B88);
}