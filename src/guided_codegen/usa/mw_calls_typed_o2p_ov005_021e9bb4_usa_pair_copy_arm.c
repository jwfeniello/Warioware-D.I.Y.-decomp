/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TransferQueueChannelRequestState ov005_021e9bb4_usa_pair_copy
#define HandleTransferChannelChoiceState target_021ffa80
#define QueueTransferChannelRequest target_021ff5e0
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define ValidateTransferArchive target_022013c0
#define IsTransferIdleFlagSet target_022028b8
#define RestoreTransferState target_021e6ec4
#define StartTransferPromptWithSound target_021fb6cc
#define SetTransferPromptCallback target_021fc004
#define ResetTransferRecordStatistics target_02202a14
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

struct Data_func_ov005_021e6ec4_arg0 {
    u8 padding_0[9748];
    u32 field_2614;
    u32 field_2618;
    u8 padding_261c[3];
    u8 field_261f;
};
struct Data_func_ov005_021e8dcc_arg0_field28e7c {
    u8 padding_0[100];
    u32 field_64;
};
struct Data_func_ov005_021e8dcc_arg0 {
    u8 padding_0[9608];
    u32 field_2588;
    u32 field_258c;
    u8 padding_2590[40];
    u32 field_25b8;
    u8 padding_25bc[88];
    u32 field_2614;
    u32 field_2618;
    u8 padding_261c[3];
    u8 field_261f;
    u8 padding_2620[157788];
    struct Data_func_ov005_021e8dcc_arg0_field28e7c * field_28e7c;
};
struct Data_func_ov005_021e96c8_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[9394];
    u8 field_254e;
    u8 padding_254f[177];
    u32 field_2600;
    s32 field_2604;
    u8 padding_2608[24];
    u8 field_2620;
    u8 field_2621;
    u8 padding_2622[42];
    u8 field_264c;
    u8 padding_264d[2271];
    u8 field_2f2c;
    u8 field_2f2d;
    u8 padding_2f2e[366];
    u8 field_309c;
    u8 field_309d;
    u8 padding_309e[152638];
    u32 field_284dc;
    u32 field_284e0;
    u8 padding_284e4[880];
    u32 field_28854;
    u32 field_28858;
    u8 padding_2885c[1208];
    u32 field_28d14;
    u8 padding_28d18[4];
    u32 field_28d1c;
};
struct Data_func_ov005_021e97b8_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[9394];
    u8 field_254e;
};
struct Data_func_ov005_021e97f4_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[9384];
    u32 field_2544;
    u8 padding_2548[5];
    u8 field_254d;
    u8 field_254e;
    u8 padding_254f[253];
    u8 field_264c;
    u8 padding_264d[156019];
    u8 field_287c0;
    u8 padding_287c1[171];
    u32 field_2886c;
};
struct Data_func_ov005_021e9bb4_arg0_field28e7c_fieldc {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov005_021e9bb4_arg0_field28e7c {
    u8 padding_0[12];
    struct Data_func_ov005_021e9bb4_arg0_field28e7c_fieldc * field_c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u8 padding_1c[4];
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u8 field_2c;
    u8 field_2d;
    u8 padding_2e[2];
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u32 field_40;
    u8 padding_44[12];
    u32 field_50;
    u32 field_54;
};
struct Data_func_ov005_021e9bb4_arg0 {
    u8 padding_0[9608];
    u32 field_2588;
    u32 field_258c;
    u8 padding_2590[40];
    u32 field_25b8;
    u32 field_25bc;
    u8 padding_25c0[157884];
    struct Data_func_ov005_021e9bb4_arg0_field28e7c * field_28e7c;
};
struct Data_func_ov005_021e9cd4_arg0_field28e7c {
    u8 padding_0[24];
    u32 field_18;
};
struct Data_func_ov005_021e9cd4_arg0 {
    u8 padding_0[344];
    u32 field_158;
    u32 field_15c;
    u8 padding_160[9256];
    u32 field_2588;
    u32 field_258c;
    u8 padding_2590[132];
    u32 field_2614;
    u32 field_2618;
    u8 padding_261c[3];
    u8 field_261f;
    u8 padding_2620[157788];
    struct Data_func_ov005_021e9cd4_arg0_field28e7c * field_28e7c;
};
struct Data_func_ov005_021fb6cc_arg0 {
    u8 padding_0[9728];
    u32 field_2600;
    s32 field_2604;
    u8 padding_2608[24];
    u8 field_2620;
    u8 field_2621;
    u8 padding_2622[42];
    u8 field_264c;
    u8 padding_264d[1535];
    u8 field_2c4c;
    u8 field_2c4d;
    u8 padding_2c4e[734];
    u8 field_2f2c;
    u8 field_2f2d;
    u8 padding_2f2e[366];
    u8 field_309c;
    u8 field_309d;
    u8 padding_309e[152638];
    u32 field_284dc;
    u32 field_284e0;
    u8 padding_284e4[712];
    u32 field_287ac;
    u8 padding_287b0[164];
    u32 field_28854;
    u32 field_28858;
    u8 padding_2885c[16];
    u32 field_2886c;
    u32 field_28870;
    u32 field_28874;
    u8 field_28878;
    u8 padding_28879[1179];
    u32 field_28d14;
    u8 padding_28d18[4];
    u32 field_28d1c;
};
struct Data_func_ov005_021fc004_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[9394];
    u8 field_254e;
};
struct Data_func_ov005_021ff5e0_arg0_field28e7c_fieldc {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov005_021ff5e0_arg0_field28e7c {
    u8 padding_0[12];
    struct Data_func_ov005_021ff5e0_arg0_field28e7c_fieldc * field_c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u8 padding_1c[4];
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u8 field_2c;
    u8 field_2d;
    u8 padding_2e[2];
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u32 field_40;
    u8 padding_44[12];
    u32 field_50;
    u32 field_54;
};
struct Data_func_ov005_021ff5e0_arg0 {
    u8 padding_0[167548];
    struct Data_func_ov005_021ff5e0_arg0_field28e7c * field_28e7c;
};
struct Data_func_ov005_021ffa80_arg0 {
    u8 padding_0[167548];
    u32 field_28e7c;
};
struct Data_func_ov005_022028b8_arg0 {
    u8 padding_0[165824];
    u8 field_287c0;
    u8 padding_287c1[171];
    u32 field_2886c;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205fa0;
s32 MarkTransferPromptRequestAndCheckIdle(void);
s32 HandleTransferChannelChoiceState(struct Data_func_ov005_021ffa80_arg0 *, s32, s32, s32);
s32 ValidateTransferArchive(void *, s32);
s32 IsTransferIdleFlagSet(struct Data_func_ov005_022028b8_arg0 *);
void RestoreTransferState(struct Data_func_ov005_021e6ec4_arg0 *);
void StartTransferPromptWithSound(struct Data_func_ov005_021fb6cc_arg0 *);
void SetTransferPromptCallback(struct Data_func_ov005_021fc004_arg0 *, s32, s32, s32);
void QueueTransferChannelRequest(struct Data_func_ov005_021ff5e0_arg0 *, s32, void *, s32);
void ResetTransferRecordStatistics(void *, void **);

void TransferQueueChannelRequestState(struct Data_func_ov005_021e9bb4_arg0 *arg0) {
    u32 temp_r1;

    if (HandleTransferChannelChoiceState((struct Data_func_ov005_021ffa80_arg0 *) arg0, 1, 0, 0) == 0) {
        return;
    }
    arg0->field_25bc = 0;
    temp_r1 = arg0->field_25b8;
    switch (temp_r1) {
    case 2:
        arg0->field_25bc = 0x3800;
        break;
    case 0:
        arg0->field_25bc = 0x10000;
        break;
    case 1:
        arg0->field_25bc = 0x2000;
        break;
    }
    QueueTransferChannelRequest((struct Data_func_ov005_021ff5e0_arg0 *) arg0, 0, &arg0->padding_0[0x1BC] + 0x2400, 4);
    { typedef struct { u32 x; u32 y; } Pair; *(Pair *)&(arg0->field_2588) = *(const Pair *)&(M2C_FIELD(&target_02204fa0, u32 *, 0xC98)); }
}
