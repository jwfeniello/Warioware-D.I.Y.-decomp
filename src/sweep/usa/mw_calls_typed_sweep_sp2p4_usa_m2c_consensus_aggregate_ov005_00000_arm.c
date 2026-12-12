/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructTransferPanelState ov005_021def48_usa_m2c_consensus_sweep_sp2p4_aggregate
#define DestructTransferScene ov005_021dfbe0_usa_m2c_consensus_sweep_sp2p4_this_all
#define DeletingDestructTransferScene ov005_021e026c_usa_m2c_consensus_sweep_sp2p4_this_all
#define DestructWidget_02012898 target_02012898
#define DestroyArray target_020b6020
#define DestructWidgetList_02011b80 target_02011b80
#define DestructImageBufferC target_02008c44
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructImageBuffer target_01ff81fc
#define DestructWidget_0203a420 target_0203a420
#define DestructWidget_0203d6e4 target_0203d6e4
#define OperatorDelete_02002878 target_02002878
#define DestructTextKeyboardScene target_0203d70c
#define DestructResourceWidgetBase target_0204094c
#define FreeTextStringBuffer target_0200c05c
#define DestructSceneControlBaseMembers target_0203553c
#define ConstructTransferChannelA target_021defa8
#define ConstructTransferChannelB target_021defd8
#define DestroyTransferChannelMembers target_021dfb78
#define ShutdownTransferScene target_021e0900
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
M2C_UNK ** DestructWidgetList_02011b80(M2C_UNK **);
M2C_UNK ** DestructTextKeyboardScene(M2C_UNK **);
M2C_UNK ** DestructResourceWidgetBase(M2C_UNK **);
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02206464;
extern M2C_UNK target_02206e84;
extern M2C_UNK target_02206ee4;
extern M2C_UNK target_02206f54;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
s32 DestructWidget_0203a420(void *);
s32 DestructWidget_0203d6e4(void *);
void * DestructImageBuffer(void *);
void * DestructImageBufferC(void *);
void * FreeTextStringBuffer(void *);
void * DestructSceneControlBaseMembers(void *, void *);
void * ConstructTransferChannelA(void *);
void * ConstructTransferChannelB(void *);
void * DestroyTransferChannelMembers(void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, s32, s32, void *);
void ShutdownTransferScene(void *);

void * ConstructTransferPanelState(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0) = 0;
    M2C_FIELD(arg0, s8 *, 1) = 0;
    M2C_FIELD(arg0, Copy2 *, 0x4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    ConstructTransferChannelA(arg0 + 0xC);
    ConstructTransferChannelB(arg0 + 0x58);
    ConstructTransferChannelA(arg0 + 0x98);
    ConstructTransferChannelB(arg0 + 0xE4);
    M2C_FIELD(arg0, s8 *, 0x124) = 0;
    M2C_FIELD(arg0, s8 *, 0x125) = 0;
    return arg0;
}

void * DestructTransferScene(void *arg0) {
    void **temp_r0;
    void *temp_r5;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_02206e84;
    M2C_FIELD(arg0, M2C_UNK **, 0x4BB9C) = &target_02206f54;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_02206ee4;
    ShutdownTransferScene(arg0);
    DestroySoundHandle(arg0 + 0x4BB88);
    DestroySoundHandle(arg0 + 0x4BB80);
    temp_r5 = M2C_FIELD(arg0, void **, 0x28E7C);
    if (temp_r5 != NULL) {
        DestroyTransferChannelMembers(temp_r5);
        OperatorDelete_02002878(temp_r5);
    }
    FreeTextStringBuffer(arg0 + 0x28CC8);
    DestructImageBuffer(arg0 + 0x28C78);
    DestructImageBuffer(arg0 + 0x28C28);
    DestructImageBuffer(arg0 + 0x28BD8);
    DestructImageBuffer(arg0 + 0x28B88);
    DestructImageBufferC(arg0 + 0x28B74);
    DestructImageBufferC(arg0 + 0x28B60);
    DestructImageBufferC(arg0 + 0x28B4C);
    DestructImageBufferC(arg0 + 0x28B38);
    DestructImageBufferC(arg0 + 0x28B24);
    DestructImageBufferC(arg0 + 0x28B10);
    DestructImageBufferC(arg0 + 0x28AFC);
    DestructImageBufferC(arg0 + 0x28AE8);
    DestructImageBufferC(arg0 + 0x28AD4);
    DestroyArray(arg0 + 0x288CC, 0x1A, 0x14, DestructImageBufferC);
    DestroyArray(arg0 + 0x2887C, 4, 0x14, DestructImageBufferC);
    DestroySoundHandle(arg0 + 0x28860);
    DestroyMemberAt20(arg0 + 0x287C4);
    DestroySoundHandle(arg0 + 0x28798);
    DestroyMemberAt20(arg0 + 0x286FC);
    DestroySoundHandle(arg0 + 0x286D0);
    DestroyMemberAt20(arg0 + 0x28634);
    DestroySoundHandle(arg0 + 0x28608);
    DestroyMemberAt20(arg0 + 0x2856C);
    DestroySoundHandle(arg0 + 0x28540);
    DestroyMemberAt20(arg0 + 0x284A4);
    DestroyArray(arg0 + 0x27EC0, 4, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0x27A70, 3, 0x170, DestructWidget_02012898);
    DestructWidget_0203a420(arg0 + 0x278E0);
    DestructWidget_0203a420(arg0 + 0x27750);
    DestroyArray(arg0 + 0x26610, 0xC, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x26538);
    DestructWidget_02012898(arg0 + 0x263C8);
    DestructWidget_02012898(arg0 + 0x26258);
    DestroyArray(arg0 + 0x22E98, 0x24, 0x170, DestructWidget_02012898);
    DestructResourceWidgetBase(arg0 + 0x22BDC);
    temp_r0 = M2C_FIELD(arg0, void ***, 0x22BD8);
    if (temp_r0 != NULL) {
        M2C_FIELD(*temp_r0, M2C_UNK (**)(), 4)(temp_r0);
    }
    DestructTextKeyboardScene(arg0 + 0x191F4);
    DestructWidget_02012898(arg0 + 0x19084);
    DestroyArray(arg0 + 0x18C34, 3, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0x187E4, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x1870C);
    DestructWidgetList_02011b80(arg0 + 0x18634);
    DestructWidget_02012898(arg0 + 0x184C4);
    DestructWidget_02012898(arg0 + 0x18354);
    DestructWidgetList_02011b80(arg0 + 0x1827C);
    DestructWidget_02012898(arg0 + 0x1810C);
    DestroyArray(arg0 + 0x1758C, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x174B4);
    DestroyArray(arg0 + 0x16934, 8, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0x15DB4, 8, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0x15214, 8, 0x174, DestructWidget_0203d6e4);
    DestroyArray(arg0 + 0x14694, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x145BC);
    DestructWidgetList_02011b80(arg0 + 0x144E4);
    DestroyArray(arg0 + 0x13F24, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x13E4C);
    DestroyArray(arg0 + 0x11BCC, 0x18, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x11AF4);
    DestroyArray(arg0 + 0x11254, 6, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0x1099C, 6, 0x174, DestructWidget_0203d6e4);
    DestroyArray(arg0 + 0x1054C, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x10474);
    DestroyArray(arg0 + 0x10194, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x100BC);
    DestroyArray(arg0 + 0xF25C, 0xA, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0xE3FC, 0xA, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0xE324);
    DestroyArray(arg0 + 0xB804, 0x1E, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0xA9A4, 0xA, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0xA274, 5, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0x9B44, 5, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x9A6C);
    DestroyArray(arg0 + 0x94AC, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x93D4);
    DestroyArray(arg0 + 0x6E74, 0x1A, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x6D9C);
    DestructWidgetList_02011b80(arg0 + 0x6CC4);
    DestructWidgetList_02011b80(arg0 + 0x6BEC);
    DestroyArray(arg0 + 0x4ADC, 0x17, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x4A04);
    DestroyArray(arg0 + 0x45B4, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x44DC);
    DestroyArray(arg0 + 0x408C, 3, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0x3ACC, 4, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0x37EC, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x3714);
    DestroyArray(arg0 + 0x32C4, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x31EC);
    DestroyArray(arg0 + 0x27DC, 7, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x2704);
    DestructWidgetList_02011b80(arg0 + 0x262C);
    DestructSceneControlBaseMembers(arg0, &target_02206464);
    return arg0;
}

void * DeletingDestructTransferScene(void *arg0) {
    void **temp_r0;
    void *temp_r5;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_02206e84;
    M2C_FIELD(arg0, M2C_UNK **, 0x4BB9C) = &target_02206f54;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_02206ee4;
    ShutdownTransferScene(arg0);
    DestroySoundHandle(arg0 + 0x4BB88);
    DestroySoundHandle(arg0 + 0x4BB80);
    temp_r5 = M2C_FIELD(arg0, void **, 0x28E7C);
    if (temp_r5 != NULL) {
        DestroyTransferChannelMembers(temp_r5);
        OperatorDelete_02002878(temp_r5);
    }
    FreeTextStringBuffer(arg0 + 0x28CC8);
    DestructImageBuffer(arg0 + 0x28C78);
    DestructImageBuffer(arg0 + 0x28C28);
    DestructImageBuffer(arg0 + 0x28BD8);
    DestructImageBuffer(arg0 + 0x28B88);
    DestructImageBufferC(arg0 + 0x28B74);
    DestructImageBufferC(arg0 + 0x28B60);
    DestructImageBufferC(arg0 + 0x28B4C);
    DestructImageBufferC(arg0 + 0x28B38);
    DestructImageBufferC(arg0 + 0x28B24);
    DestructImageBufferC(arg0 + 0x28B10);
    DestructImageBufferC(arg0 + 0x28AFC);
    DestructImageBufferC(arg0 + 0x28AE8);
    DestructImageBufferC(arg0 + 0x28AD4);
    DestroyArray(arg0 + 0x288CC, 0x1A, 0x14, DestructImageBufferC);
    DestroyArray(arg0 + 0x2887C, 4, 0x14, DestructImageBufferC);
    DestroySoundHandle(arg0 + 0x28860);
    DestroyMemberAt20(arg0 + 0x287C4);
    DestroySoundHandle(arg0 + 0x28798);
    DestroyMemberAt20(arg0 + 0x286FC);
    DestroySoundHandle(arg0 + 0x286D0);
    DestroyMemberAt20(arg0 + 0x28634);
    DestroySoundHandle(arg0 + 0x28608);
    DestroyMemberAt20(arg0 + 0x2856C);
    DestroySoundHandle(arg0 + 0x28540);
    DestroyMemberAt20(arg0 + 0x284A4);
    DestroyArray(arg0 + 0x27EC0, 4, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0x27A70, 3, 0x170, DestructWidget_02012898);
    DestructWidget_0203a420(arg0 + 0x278E0);
    DestructWidget_0203a420(arg0 + 0x27750);
    DestroyArray(arg0 + 0x26610, 0xC, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x26538);
    DestructWidget_02012898(arg0 + 0x263C8);
    DestructWidget_02012898(arg0 + 0x26258);
    DestroyArray(arg0 + 0x22E98, 0x24, 0x170, DestructWidget_02012898);
    DestructResourceWidgetBase(arg0 + 0x22BDC);
    temp_r0 = M2C_FIELD(arg0, void ***, 0x22BD8);
    if (temp_r0 != NULL) {
        M2C_FIELD(*temp_r0, M2C_UNK (**)(), 4)(temp_r0);
    }
    DestructTextKeyboardScene(arg0 + 0x191F4);
    DestructWidget_02012898(arg0 + 0x19084);
    DestroyArray(arg0 + 0x18C34, 3, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0x187E4, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x1870C);
    DestructWidgetList_02011b80(arg0 + 0x18634);
    DestructWidget_02012898(arg0 + 0x184C4);
    DestructWidget_02012898(arg0 + 0x18354);
    DestructWidgetList_02011b80(arg0 + 0x1827C);
    DestructWidget_02012898(arg0 + 0x1810C);
    DestroyArray(arg0 + 0x1758C, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x174B4);
    DestroyArray(arg0 + 0x16934, 8, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0x15DB4, 8, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0x15214, 8, 0x174, DestructWidget_0203d6e4);
    DestroyArray(arg0 + 0x14694, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x145BC);
    DestructWidgetList_02011b80(arg0 + 0x144E4);
    DestroyArray(arg0 + 0x13F24, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x13E4C);
    DestroyArray(arg0 + 0x11BCC, 0x18, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x11AF4);
    DestroyArray(arg0 + 0x11254, 6, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0x1099C, 6, 0x174, DestructWidget_0203d6e4);
    DestroyArray(arg0 + 0x1054C, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x10474);
    DestroyArray(arg0 + 0x10194, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x100BC);
    DestroyArray(arg0 + 0xF25C, 0xA, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0xE3FC, 0xA, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0xE324);
    DestroyArray(arg0 + 0xB804, 0x1E, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0xA9A4, 0xA, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0xA274, 5, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0x9B44, 5, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x9A6C);
    DestroyArray(arg0 + 0x94AC, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x93D4);
    DestroyArray(arg0 + 0x6E74, 0x1A, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x6D9C);
    DestructWidgetList_02011b80(arg0 + 0x6CC4);
    DestructWidgetList_02011b80(arg0 + 0x6BEC);
    DestroyArray(arg0 + 0x4ADC, 0x17, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x4A04);
    DestroyArray(arg0 + 0x45B4, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x44DC);
    DestroyArray(arg0 + 0x408C, 3, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0x3ACC, 4, 0x170, DestructWidget_02012898);
    DestroyArray(arg0 + 0x37EC, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x3714);
    DestroyArray(arg0 + 0x32C4, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x31EC);
    DestroyArray(arg0 + 0x27DC, 7, 0x170, DestructWidget_02012898);
    DestructWidgetList_02011b80(arg0 + 0x2704);
    DestructWidgetList_02011b80(arg0 + 0x262C);
    DestructSceneControlBaseMembers(arg0, &target_02206464);
    OperatorDelete_02002878(arg0);
    return arg0;
}

