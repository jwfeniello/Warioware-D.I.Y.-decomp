/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawSpriteLabelText main_02042c28_usa_parameter_types
#define DrawOrientedText target_020175e4
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned char byte;
typedef int bool;
typedef unsigned int undefined4;
extern void DrawOrientedText();

void DrawSpriteLabelText(undefined4 param_1,int param_2,int param_3,int param_4,int param_5,byte param_6,
                  u8 param_7,byte param_8)

{
  uint uVar1;
  
  if (param_2 != 0 && param_3 != 0) {
    if (param_7 != '\0') {
      uVar1 = (uint)param_8;
      DrawOrientedText((void *)param_2,param_4,param_5 + -1,uVar1,0x412,(void *)param_3);
      DrawOrientedText((void *)param_2,param_4 + -1,param_5,uVar1,0x412,(void *)param_3);
      DrawOrientedText((void *)param_2,param_4 + 1,param_5,uVar1,0x412,(void *)param_3);
      DrawOrientedText((void *)param_2,param_4,param_5 + 1,uVar1,0x412,(void *)param_3);
    }
    DrawOrientedText((void *)param_2,param_4,param_5,(uint)param_6,0x412,(void *)param_3);
  }
  return;
}

