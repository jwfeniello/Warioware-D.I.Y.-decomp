/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopGraphicsEditorSoundsAndOpenPanel ov017_021f4fec_usa_point_update
#define StopSoundHandle_02005be0 target_02005be0_a2
#define ResetMenuSoundState target_02005f8c_a2
#define ShowControlWithParams target_02012198_a5
#define WriteCanvasToEditTarget target_021f51f4_a1
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;

struct Data_StopSoundHandle_02005be0_arg0 {
    u32 field_0;
    u8 field_4;
};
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
struct Data_func_ov017_021f4fec_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[11027];
    u32 field_2b6c;
    u8 field_2b70;
    u8 padding_2b71[3];
    u32 field_2b74;
    u8 field_2b78;
    u8 padding_2b79[3];
    u32 field_2b7c;
    u8 field_2b80;
    u8 padding_2b81[103091];
    u32 field_1be34;
    u8 padding_1be38[16];
    u8 field_1be48;
    u8 field_1be49;
    u8 padding_1be4a[146];
    u32 field_1bedc;
    u32 field_1bee0;
    u8 padding_1bee4[16];
    u32 field_1bef4;
    u32 field_1bef8;
    u32 field_1befc;
    u8 field_1bf00;
};
extern u8 target_020ca010[];
extern u8 target_021a2c94[];
extern u8 target_02202600[];
extern void StopSoundHandle_02005be0(struct Data_StopSoundHandle_02005be0_arg0 *, s32);
extern void ResetMenuSoundState(struct Data_ResetMenuSoundState_arg0 *, s32);
extern void ShowControlWithParams(struct Data_ShowControlWithParams_arg0 *, s32, s32, s32, u8);
extern void WriteCanvasToEditTarget(void *);

void StopGraphicsEditorSoundsAndOpenPanel(struct Data_func_ov017_021f4fec_arg0 *arg0)

{
  int iVar1;
  
  WriteCanvasToEditTarget(arg0);
  StopSoundHandle_02005be0((struct Data_StopSoundHandle_02005be0_arg0 *)&arg0->field_2b6c,0);
  StopSoundHandle_02005be0((struct Data_StopSoundHandle_02005be0_arg0 *)&arg0->field_2b74,0);
  StopSoundHandle_02005be0((struct Data_StopSoundHandle_02005be0_arg0 *)&arg0->field_2b7c,0);
  arg0->field_58 = arg0->field_58 | 0x80;
  ShowControlWithParams((struct Data_ShowControlWithParams_arg0 *)(arg0->padding_2b81 + 0x192a7),2,0x10,1,'\x01');
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_02202600+0xa0));
      point.y = ((*(s32 *)(target_02202600+0xa4))) - 0x70;
      *(struct Point *)&(arg0->field_1bedc) = point;
  }
  if ((*(s32 *)target_021a2c94) != 1) {
    ResetMenuSoundState((struct Data_ResetMenuSoundState_arg0 *)((u32)target_020ca010),0x10);
  }
  return;
}
