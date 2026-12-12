/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitRecordScenePrompt ov008_021e2210_usa_field_method_members
#define LoadScreenTilemap target_02009380
#define GetMessageString target_0200c3cc
#define DestructImageBufferC target_02008c44
#define LoadTwoResources target_0200136c
#define ConstructSceneControlBase target_02008c18
#define CopyTilemap target_02008fe0
#define EnableButtonAndRefresh target_0200e47c
#define SetAnimationActive target_0200ee2c
#define MoveControlToControl target_0200ef78
#define DrawEditorPromptBackground target_02038ca0
#define StartRecordPanelSlide target_021e2464
#define SetControlVisibility target_0200ea20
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


extern "C" M2C_UNK target_021a0b48;
extern "C" s32 target_021a0ad0;
extern "C" s32 target_021a2760;
extern "C" s32 target_021e63a4;
extern "C" s32 target_021e6434;
extern "C" s32 target_021e6514;
extern "C" s8 * GetMessageString(M2C_UNK *, s32);
extern "C" void * DestructImageBufferC(void *);
extern "C" void LoadTwoResources(M2C_UNK *);
extern "C" void ConstructSceneControlBase(void *);
extern "C" void CopyTilemap(void *, s32, s32, void *);
extern "C" void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
extern "C" void EnableButtonAndRefresh(void *);
extern "C" void SetControlVisibility(void *, s32);
extern "C" void SetAnimationActive(void *, s32);
extern "C" void MoveControlToControl(void *, void *);
extern "C" void DrawEditorPromptBackground(void *, void *, s32);
extern "C" void StartRecordPanelSlide(void *);

struct Object_0200ea20 {
    void method_0200ea20(s32);
};
struct MemberLayout {
    u8 reserved_0[146492];
    Object_0200ea20 member_23c3c;
    u8 reserved_23c3d[367];
    Object_0200ea20 member_23dac;
    u8 reserved_23dad[7055];
    Object_0200ea20 member_2593c;
    u8 reserved_2593d[6839];
    Object_0200ea20 member_273f4;
    u8 reserved_273f5[12727];
    Object_0200ea20 member_2a5ac;
    u8 reserved_2a5ad[21875];
    s32 field_2fb20;
    u8 reserved_2fb24[44];
    Object_0200ea20 member_2fb50;
};
extern "C" void InitRecordScenePrompt(void *arg0) {
    MemberLayout *owner=(MemberLayout *)arg0;
    struct { u32 words[5]; } sp0;
    s32 var_r1;
    s32 var_r1_2;

    owner->field_2fb20 = 0;
    owner->member_2fb50.method_0200ea20((s32)(0));
    LoadTwoResources(&target_021e63a4);
    LoadScreenTilemap(&target_021a0ad0, &target_021e6514, 0, 0);
    ConstructSceneControlBase(&sp0);
    LoadScreenTilemap(&sp0, &target_021e6434, 0, 0);
    CopyTilemap(&target_021a0b48, 4, 4, &sp0);
    if (owner->field_2fb20 == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    owner->member_273f4.method_0200ea20((s32)(var_r1));
    if (owner->field_2fb20 == 1) {
        var_r1_2 = 1;
    } else {
        var_r1_2 = 0;
    }
    owner->member_2a5ac.method_0200ea20((s32)(var_r1_2));
    owner->member_2593c.method_0200ea20((s32)(1));
    EnableButtonAndRefresh(((u8 *)arg0) + 0x2395C);
    SetAnimationActive(((u8 *)arg0) + 0x23ACC, 1);
    owner->member_23c3c.method_0200ea20((s32)(0));
    owner->member_23dac.method_0200ea20((s32)(0));
    StartRecordPanelSlide(arg0);
    MoveControlToControl(((u8 *)arg0) + 0x2565C, (void *) ((owner->field_2fb20 * 0x170) + (s32) (((u8 *)arg0) + 0x2537C)));
    DrawEditorPromptBackground(arg0, ((u8 *)arg0) + 0x22528, (s32) GetMessageString(&target_021a2760, 0x3000A));
    DestructImageBufferC(&sp0);
}

