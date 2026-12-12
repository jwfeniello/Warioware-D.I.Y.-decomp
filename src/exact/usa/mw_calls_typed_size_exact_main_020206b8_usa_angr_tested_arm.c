/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateWirelessChannelEventState main_020206b8_usa_angr
#define CopyConnectionSlotData target_0201f248
#define FlagChannelEventMatch target_0201eef0
#define FlagChannelEventPending target_0201ef1c
#define RequestChannelState target_0201ef74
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

typedef unsigned char uint8_t; typedef signed char int8_t;
typedef unsigned short uint16_t; typedef signed short int16_t;
typedef unsigned int uint32_t; typedef int int32_t;
typedef unsigned long long uint64_t; typedef long long int64_t;
typedef _Bool bool;
#define false 0
#define true 1
typedef struct st_20206b8_0 {
    char padding_0[2];
    unsigned short field_2;
    char padding_4[4];
    unsigned short field_8;
    char field_a;
    char padding_b[5];
    unsigned short field_10;
} st_20206b8_0;


extern int FlagChannelEventMatch(unsigned int, int);
extern int FlagChannelEventPending(unsigned int, int);
extern int RequestChannelState(unsigned int, int, unsigned int, st_20206b8_0 *);
extern int CopyConnectionSlotData(unsigned int, int, unsigned int, void *, void *);

void UpdateWirelessChannelEventState(unsigned int a0, st_20206b8_0 *a1, unsigned int a2)
{
    if (a1->field_2)
    {
        RequestChannelState(a0, 5, a2, a1);
        FlagChannelEventPending(a0, 11);
        return;
    }
    switch (a1->field_8)
    {
    case 7:
        CopyConnectionSlotData(a0, 1, a1->field_10, &a1[1].field_2, &a1->field_a);
        break;
    case 9:
        CopyConnectionSlotData(a0, 0, a1->field_10, NULL, NULL);
        break;
    case 26:
        CopyConnectionSlotData(a0, 0, a1->field_10, NULL, NULL);
        break;
    case 0:
        FlagChannelEventMatch(a0, 9);
        break;
    case 2:
        break;
    }
}
