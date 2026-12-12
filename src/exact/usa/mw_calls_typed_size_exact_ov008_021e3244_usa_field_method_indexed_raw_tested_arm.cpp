/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRecordSlotEntry ov008_021e3244_usa_field_method_indexed_raw
#define SetEntryAnimation target_02011960
#define IsValidArchiveHeader target_0202da58
#define SetControlVisibility target_0200ea20
#define GetSpriteTileNumber target_0200aa84
#define IsRecordTrackInUse target_02032090
#define GetRecordSlotData target_02032274
#define DrawGlyphToImageBuffer target_02039a64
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

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef signed char schar;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code(...);
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define LZCOUNT(x) __clz((u32)(x))
#define SUB84(a,n) ((u32)((u64)(a)>>(8*(n))))
#define CONCAT31(a,b) (((u32)(a)<<8)|(u8)(b))
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
extern "C" s32 GetSpriteTileNumber(void *);
extern "C" s32 IsValidArchiveHeader(void *);
extern "C" s32 IsRecordTrackInUse(void *, int);
extern "C" u8 *GetRecordSlotData(void *, int);
extern "C" s32 DrawGlyphToImageBuffer(void *, void *, void *, int);
extern "C" s32 target_021a2bec;
extern "C" s32 target_021a2c34;
extern "C" void SetControlVisibility(void *, int);
extern "C" void SetEntryAnimation(void *, int, int);

struct Item {
    u8 pad0[0xc8];
    u8 sub[0x164 - 0xc8];
    u16 lo : 12;
    u16 state : 4;
    u8 pad166[0x170 - 0x166];
};
struct Rec {
    u8 data[0x114];
};
struct Bank {
    u8 pad0[0x107];
    Rec recs[24];
};
struct Object_01ff87cc {
    u8 pad0[4];
    u8 *pixels;
    u8 pad8[0x28 - 8];
    void method_01ff87cc(s32, s32);
};

#define BANK(a) ((a) + 0x24c8 + (target_021a2bec << 16))

extern "C" void DrawRecordSlotEntry(u8 *arg0)
{
    switch (target_021a2c34) {
    case 1: {
        SetControlVisibility(arg0 + 0x2eb84, IsValidArchiveHeader(BANK(arg0)));
        if (IsValidArchiveHeader(BANK(arg0)) == 0)
            return;
        int count = (arg0 + (target_021a2bec << 16))[0x25ca];
        int i = 0;
        do {
            SetEntryAnimation((Item *)(arg0 + 0x2a684) + i, 0, 0);
            Item *it;
            if (IsRecordTrackInUse(BANK(arg0), i) != 0) {
                it = (Item *)(arg0 + 0x2a684) + (i + 0x18);
                SetEntryAnimation(it, 0, 0);
                DrawGlyphToImageBuffer(arg0, &((Bank *)BANK(arg0))->recs[i], it->sub, 0);
            } else {
                it = (Item *)(arg0 + 0x2a684) + (i + 0x18);
                SetEntryAnimation(it, 1, 0);
            }
            it->state = 2;
            i++;
        } while (i < 0x18);
        for (i = 0; i < count; i++) {
            SetEntryAnimation((Item *)(arg0 + 0x2a684) + i, 0, 1);
            ((Item *)(arg0 + 0x2a684))[i + 0x18].state = 0;
        }
        break;
    }
    case 2: {
        SetControlVisibility(arg0 + 0x2f7dc, IsValidArchiveHeader(BANK(arg0)));
        int i = 0;
        do {
            u8 *dst = *(u8 **)(arg0 + i * 0x28 + 0x22554);
            u32 src = (u32)GetRecordSlotData(BANK(arg0), i);
            int y = 0;
            do {
                int x = 0;
                do {
                    u8 c = (u8)((*(u8 *)(src + (((y << 1) & 7) + (((x << 1) & ~7) + ((y << 1) & ~7) * 0x18))) << ((x << 1) & 7)) & 0x80) ? 1 : 0xe;
                    int m = x % 32;
                    int o = m / 8 * 32 + m % 8 / 2 + x / 32 * 0x800 / 2 + y / 8 * 0x100 / 2 + y % 8 * 4;
                    u8 d = dst[o];
                    if (x & 1)
                        dst[o] = (d & 0xf) + c * 16;
                    else
                        dst[o] = (d & 0xf0) + c;
                    x++;
                } while (x < 0x60);
                y++;
            } while (y < 0x40);
            ((Object_01ff87cc *)(arg0 + 0x22550 + i * 0x28))->method_01ff87cc(0x28, GetSpriteTileNumber(((Item *)(arg0 + 0x2ec5c))[i + 4].sub) << 7);
            i++;
        } while (i < 4);
        break;
    }
    }
}
