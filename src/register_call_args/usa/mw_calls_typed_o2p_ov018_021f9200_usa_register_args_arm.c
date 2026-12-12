/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSongGeneratorOptionButton3 ov018_021f9200_usa_register_args
#define SetEntryAnimation target_02011960_a3
#define PlaySoundEffect target_02005ba4_a0
#define MoveSpriteToObjectPos target_0200f144_a4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;

struct Data_MoveSpriteToObjectPos_arg0 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
    u8 padding_18[32];
    s16 field_38;
    s16 field_3a;
    u8 padding_3c[12];
    u32 field_48;
};
struct Data_MoveSpriteToObjectPos_arg1 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
    u8 padding_18[32];
    s16 field_38;
    s16 field_3a;
};
struct Data_SetEntryAnimation_arg0_fielde4 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_SetEntryAnimation_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[220];
    struct Data_SetEntryAnimation_arg0_fielde4 * field_e4;
    u8 padding_e8[12];
    u32 field_f4;
    u8 padding_f8[72];
    s16 field_140;
    u8 padding_142[44];
    s16 field_16e;
};
struct Data_func_ov018_021f9200_arg0 {
    u8 padding_0[228];
    u16 field_e4;
    u8 padding_e6[7170];
    u16 field_1ce8;
    u16 field_1cea;
    u8 padding_1cec[164];
    u8 field_1d90;
};
struct Data_func_ov018_021f9200_arg1 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
    u8 padding_18[32];
    s16 field_38;
    s16 field_3a;
    u8 padding_3c[128];
    u8 field_bc;
};
extern void PlaySoundEffect();
extern void MoveSpriteToObjectPos(struct Data_MoveSpriteToObjectPos_arg0 *, struct Data_MoveSpriteToObjectPos_arg1 *, u16, s32);
extern void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);

void SelectSongGeneratorOptionButton3(struct Data_func_ov018_021f9200_arg0 *arg0,struct Data_func_ov018_021f9200_arg1 *arg1)

{
  if ((uint)arg0->field_1d90 == (uint)arg1->field_bc) {
    return;
  }
  SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *)
                (arg0->padding_e6 + (uint)arg0->field_1d90 * 0x170 + 0x134e),0,(uint)arg0->field_e4)
  ;
  SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *)
                (arg0->padding_e6 + (uint)arg1->field_bc * 0x170 + 0x134e),0,arg0->field_e4 + 1);
  arg0->field_1d90 = arg1->field_bc;
  MoveSpriteToObjectPos((struct Data_MoveSpriteToObjectPos_arg0 *)(arg0->padding_e6 + 0x1bee),
                (struct Data_MoveSpriteToObjectPos_arg1 *)arg1,8,4);
  PlaySoundEffect(((u8 *)(arg0) + 0xc0), 14);
  return;
}
