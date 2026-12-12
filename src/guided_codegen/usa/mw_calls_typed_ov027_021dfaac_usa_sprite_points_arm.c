/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleTouchButtonPress_Field53644 ov027_021dfaac_usa_sprite_points
#define GetTouchPosition target_020059b4
#define ActivateButtonAndPlaySound target_02037bd4
#define PlaySoundEffect target_02005ba4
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


extern int target_021e2180,target_020c97d8;extern void ActivateButtonAndPlaySound(),PlaySoundEffect();extern u16 *GetTouchPosition();
#define VOL_FIELD(base, ptr, off) (*(volatile ptr)((u8*)(base)+(off)))

void HandleTouchButtonPress_Field53644(void *actor, void *p){ struct Point {s32 x,y;} first,second;
ActivateButtonAndPlaySound(actor,p,0,1,0);
first.x=M2C_FIELD(&target_021e2180,s32 *,248);
first.y=M2C_FIELD(&target_021e2180,s32 *,252)-112;
*(struct Point*)((u8*)p+116)=first;
second.x=M2C_FIELD(&target_021e2180,s32 *,240);
second.y=M2C_FIELD(&target_021e2180,s32 *,244)-112;
*(struct Point*)((u8*)p+92)=second;
M2C_FIELD(actor,s32 *,53636)=GetTouchPosition(&target_020c97d8)[0];
M2C_FIELD(actor,s32 *,53640)=GetTouchPosition(&target_020c97d8)[1];
M2C_FIELD(actor,s32 *,53644)=M2C_FIELD(p,s16 *,20);
PlaySoundEffect((u8*)actor+53588,56);
}
