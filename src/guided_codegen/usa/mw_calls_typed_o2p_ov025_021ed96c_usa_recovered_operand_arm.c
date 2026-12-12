/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSpriteMotion ov025_021ed96c_usa_recovered_operand
#define _s32_div_f target_020b3f68_a2
#define gPlayTempo target_020c0b70
#define StartWidgetMotionDefault target_0200d75c_a6
#define PlaySoundIfEnabled target_02005b84_a2
#define UpdateAnimationTimer target_0200d814_a1
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;

typedef unsigned short ushort;
typedef int bool;
typedef unsigned long long ulonglong;
struct Data_UpdateAnimationTimer_arg0 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov025_021ed96c_arg0 {
    u8 padding_0[274168];
    u8 field_42ef8;
    u8 padding_42ef9[8431];
    u32 field_44fe8;
    u8 field_44fec;
};
extern u64 _s32_div_f(s32, s32);
extern u8 gPlayTempo[];
extern void PlaySoundIfEnabled(s32, s32);
extern void StartWidgetMotionDefault(void *, u16, s16, s16, s16, u8);
extern void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);

void UpdateSpriteMotion(struct Data_func_ov025_021ed96c_arg0 *arg0)

{
  ulonglong uVar1;
  
  arg0->field_44fe8 = 0;
  arg0->field_44fec = '\0';
  *(u16 *)((u8 *)arg0 + 0x42ee0) = 0;
  *(u16 *)((u8 *)arg0 + 0x42ee2) = 0;
  UpdateAnimationTimer((struct Data_UpdateAnimationTimer_arg0 *)(((u8 *)(arg0->padding_0) + 0x42ef0)));
  uVar1 = _s32_div_f(0,(*(s32 *)gPlayTempo));
  StartWidgetMotionDefault(arg0->padding_0 + 0x42ef0,(ushort)uVar1,4,0x78,0x7d,'\0');
  uVar1 = _s32_div_f(0x8e8,(*(s32 *)gPlayTempo));
  StartWidgetMotionDefault(arg0->padding_0 + 0x42ef0,(ushort)uVar1,4,0x78,0x7d,'\x04');
  uVar1 = _s32_div_f(0x960,(*(s32 *)gPlayTempo));
  StartWidgetMotionDefault(arg0->padding_0 + 0x42ef0,(ushort)uVar1,5,0x78,0x7d,'\x04');
  uVar1 = _s32_div_f(0x1ba8,(*(s32 *)gPlayTempo));
  StartWidgetMotionDefault(arg0->padding_0 + 0x42ef0,(ushort)uVar1,5,0x116,0x7d,'\x04');
  arg0->field_42ef8 = arg0->field_42ef8 & ~0x2u;
  PlaySoundIfEnabled((int)(arg0->padding_0 + 0x411c8),0x1f6);
  return;
}
