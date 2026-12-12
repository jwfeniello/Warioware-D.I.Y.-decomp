/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LookupModeTableB main_0202d2b0_usa_lookup_mode
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

extern M2C_UNK target_020ba0d8;

s32 LookupModeTableB(s32 arg0,s32 arg1){s32 result=0;switch(arg0){case 0:return ((s32 *)&target_020ba0d8)[arg1];case 1:case 2:break;}return 0;}
