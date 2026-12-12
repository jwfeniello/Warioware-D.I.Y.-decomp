/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartWidgetMotion main_0200d78c_usa_ghidra_infer
#define PushAnimationKeyframe target_0200d7bc
/* NAMES END */
typedef unsigned int u32;

typedef unsigned char uchar;
typedef unsigned short ushort;
typedef int bool;
extern void PushAnimationKeyframe();

void StartWidgetMotion(void *param_1,ushort param_2,short param_3,short param_4,short param_5,
                  uchar param_6,uchar param_7)

{
  PushAnimationKeyframe(param_1,param_2,param_3,param_4,param_5,param_6,param_7,-1);
  return;
}

