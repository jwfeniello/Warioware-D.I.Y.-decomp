/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LookupModeTableA main_0202d284_usa_lookup_mode
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

extern M2C_UNK target_020ba060;

s32 LookupModeTableA(s32 arg0,s32 arg1){s32 result=0;switch(arg0){case 0:return ((s32 *)&target_020ba060)[arg1];case 1:case 2:break;}return 0;}
