/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleMenuButtonRestart ov015_021e00ec_usa_point_update
#define ActivateButtonAndPlaySound target_02037bd4_a5
#define ResetMenuSoundState target_02005f8c_a2
#define RestartControlAnimation target_0200f274_a2
#define ShowControlWithParams target_02012198_a5
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;

struct Data_ResetMenuSoundState_arg0 {
    u8 padding_0[872658];
    u8 field_d50d2;
    u8 padding_d50d3[13];
    u32 field_d50e0;
};
struct Data_RestartControlAnimation_arg0 {
    u8 padding_0[36];
    u32 field_24;
    u32 field_28;
    u8 padding_2c[8];
    u16 field_34;
    u8 padding_36[2];
    u16 field_38;
    u16 field_3a;
    u16 field_3c;
    u8 padding_3e[2];
    u8 field_40;
    u8 padding_41[7];
    u32 field_48;
};
struct Data_ShowControlWithParams_arg0 {
    u8 padding_0[12];
    u32 field_c;
    u8 padding_10[16];
    u8 field_20;
    u8 field_21;
    u8 padding_22[170];
    u32 field_cc;
    u32 field_d0;
    u32 field_d4;
    u8 field_d8;
};
struct Data_func_ov015_021e00ec_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[39];
    u32 field_80;
    u8 padding_84[104];
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[89988];
    u32 field_16078;
    u8 padding_1607c[16];
    u8 field_1608c;
    u8 field_1608d;
    u8 padding_1608e[146];
    u32 field_16120;
    u32 field_16124;
    u8 padding_16128[16];
    u32 field_16138;
    u32 field_1613c;
    u32 field_16140;
    u8 field_16144;
};
extern u8 target_020c0b68[];
extern u8 target_020ca010[];
extern u8 target_021a2c30[];
extern u8 target_021e3040[];
extern void ResetMenuSoundState(struct Data_ResetMenuSoundState_arg0 *, s32);
extern void RestartControlAnimation(struct Data_RestartControlAnimation_arg0 *, u16);
extern void ShowControlWithParams(struct Data_ShowControlWithParams_arg0 *, s32, s32, s32, u8);
extern void ActivateButtonAndPlaySound(s32, void *, u8, s32, s32);

void HandleMenuButtonRestart(struct Data_func_ov015_021e00ec_arg0 *arg0, void * slot_1)

{

  uint uVar1;
  
  if ((*(s32 *)target_021a2c30) == 1) {
    ActivateButtonAndPlaySound((int)arg0,slot_1,'\0',1,0);
    RestartControlAnimation((struct Data_RestartControlAnimation_arg0 *)(arg0->padding_0 + 0x38),8);
    {
        struct Point { int x,y; } point;
        point.x = (*(u32 *)(target_021e3040+0xa0));
        point.y = ((*(s32 *)(target_021e3040+0xa4)) - 0x70);
        *(struct Point *)&(arg0->field_ec) = point;
    }
    arg0->field_58 = arg0->field_58 | 0x80;
  }
  else {
    ActivateButtonAndPlaySound((int)arg0,slot_1,'\0',1,0);
    if ((*(s32 *)target_020c0b68) != -1) {
      ResetMenuSoundState((struct Data_ResetMenuSoundState_arg0 *)((u32)target_020ca010),0x10);
      ShowControlWithParams((struct Data_ShowControlWithParams_arg0 *)(arg0->padding_f4 + 0x15f78),2,0x10,8,'\x01');
      {
          struct Point { int x,y; } point;
          point.x = (*(u32 *)(target_021e3040+0x60));
          point.y = ((*(s32 *)(target_021e3040+0x64)) - 0x70);
          *(struct Point *)&(arg0->field_16120) = point;
      }
    }
  }
  return;
}
