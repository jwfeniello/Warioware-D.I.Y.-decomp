/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSceneControlAndClearBuffer ov016_021e0a10_usa_point_update
#define ResetMenuSoundState target_02005f8c_a2
#define ShowControlWithParams target_02012198_a5
#define ClearBuffer100 target_0202d760_a1
#define ActivateButtonAndPlaySound target_02037bd4_a5
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;

struct Data_ResetMenuSoundState_arg0 {
    u8 padding_0[872658];
    u8 field_d50d2;
    u8 padding_d50d3[13];
    u32 field_d50e0;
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
struct Data_func_ov016_021e0a10_arg0 {
    u8 padding_0[49888];
    u32 field_c2e0;
    u8 padding_c2e4[16];
    u8 field_c2f4;
    u8 field_c2f5;
    u8 padding_c2f6[146];
    u32 field_c388;
    u32 field_c38c;
    u8 padding_c390[16];
    u32 field_c3a0;
    u32 field_c3a4;
    u32 field_c3a8;
    u8 field_c3ac;
};
extern u8 target_020ca010[];
extern u8 target_021a5d24[];
extern u8 target_021e53f0[];
extern void ResetMenuSoundState(struct Data_ResetMenuSoundState_arg0 *, s32);
extern void ShowControlWithParams(struct Data_ShowControlWithParams_arg0 *, s32, s32, s32, u8);
extern void ClearBuffer100(void *);
extern void ActivateButtonAndPlaySound(s32, void *, u8, s32, s32);

void ShowSceneControlAndClearBuffer(struct Data_func_ov016_021e0a10_arg0 *arg0,uint *arg1)

{
  uint uVar1;
  
  ActivateButtonAndPlaySound((int)arg0,arg1,'\0',1,0);
  ClearBuffer100((void *)((u32)target_021a5d24));
  ShowControlWithParams((struct Data_ShowControlWithParams_arg0 *)(arg0->padding_0 + 0xc2d4),2,0x10,1,'\x01');
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_021e53f0+0x148));
      point.y = ((*(s32 *)(target_021e53f0+0x14c)) - 0x70);
      *(struct Point *)&(arg0->field_c388) = point;
  }
  ResetMenuSoundState((struct Data_ResetMenuSoundState_arg0 *)((u32)target_020ca010),0x10);
  return;
}
