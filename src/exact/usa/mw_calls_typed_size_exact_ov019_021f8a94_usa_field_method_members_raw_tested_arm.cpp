/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateObjectSelectorButtons ov019_021f8a94_usa_field_method_members_raw
#define SetEntryAnimation target_02011960_a3
#define IsObjectRuleSlotUsed target_02030a34_a3
#define SetControlVisibility target_0200ea20_a2
#define IsObjectSlotUsed target_02030964_a2
#define IsObjectFollowChainClear target_02206288_a3
#define MoveControlToControl target_0200ef78_a2
#define MoveSpriteToObjectPos target_0200f144_a4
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
extern "C" s32 IsObjectSlotUsed(s32, s32);
extern "C" s32 IsObjectRuleSlotUsed(void *, s32, s32);
extern "C" s32 IsObjectFollowChainClear(void *, s32, s32);
extern "C" u8 target_021cb850[];
extern "C" void SetControlVisibility(void *, s32);
extern "C" void MoveControlToControl(void *, void *);
extern "C" void MoveSpriteToObjectPos(void *, void *, u16, s32);
extern "C" void SetEntryAnimation(void *, s32, s32);

struct Entry {
    u8 pad0[0x20];
    u8 low20 : 7;
    u8 hidden : 1;
    u8 pad21[0x164 - 0x21];
    u16 low164 : 12;
    u16 state : 4;
    u8 pad166[0x170 - 0x166];
};

struct Owner {
    u8 reserved_0[0xaad0];
    Entry entries[32];
    u8 reserved_d8d0[0x2b768 - 0xd8d0];
    s32 field_2b768;
    u8 reserved_2b76c[168];
    s32 field_2b814;
};

extern "C" void UpdateObjectSelectorButtons(Owner *owner, u8 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6) {
    int i;
    Entry *e;
    Entry *icon;
    i = 0;
    do {
        icon = &owner->entries[i + 0x11];
        SetControlVisibility(icon, IsObjectRuleSlotUsed(*(u32 **)target_021cb850, i, 0));
        if (IsObjectSlotUsed((int)*(u32 **)target_021cb850, i) == 0) {
            icon = &owner->entries[i + 1];
            SetEntryAnimation(icon, 1, 0);
            icon->hidden = 1;
            icon->state = 0;
        } else if (arg3 == 0 && i == owner->field_2b768) {
            e = &owner->entries[i + 1];
            SetEntryAnimation(e, 0, 0);
            e->hidden = 1;
            e->state = 1;
            icon->state = 1;
        } else if (arg6 != 0 && IsObjectFollowChainClear(owner, owner->field_2b768, i) == 0) {
            e = &owner->entries[i + 1];
            SetEntryAnimation(e, 0, 0);
            e->hidden = 1;
            e->state = 2;
            icon->state = 2;
        } else if (arg5 == 0 && IsObjectRuleSlotUsed(*(u32 **)target_021cb850, i, 0) == 0) {
            e = &owner->entries[i + 1];
            SetEntryAnimation(e, 0, 0);
            e->hidden = 1;
            e->state = 2;
            icon->state = 2;
        } else if (arg4 == 0 && IsObjectRuleSlotUsed(*(u32 **)target_021cb850, i, 0) != 0) {
            e = &owner->entries[i + 1];
            SetEntryAnimation(e, 0, 0);
            e->hidden = 1;
            e->state = 2;
            icon->state = 2;
        } else {
            e = &owner->entries[i + 1];
            SetEntryAnimation(e, 0, 0);
            e->hidden = 0;
            e->state = 0;
            icon->state = 0;
            if (arg2 != 0 && owner->field_2b814 == -1)
                owner->field_2b814 = i;
        }
        i++;
    } while (i < 0xf);
    SetControlVisibility(&owner->entries[16], owner->field_2b814 != -1);
    int sel = owner->field_2b814;
    if (sel != -1) {
        if (arg1 != 0)
            MoveSpriteToObjectPos(&owner->entries[16], &owner->entries[sel + 1], 8, 4);
        else
            MoveControlToControl(&owner->entries[16], &owner->entries[sel + 1]);
    }
}
