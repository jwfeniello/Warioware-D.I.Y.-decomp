/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSceneArrays ov004_021de560_usa_typed
#define DestroyArray target_020b6020
#define DestructImageBuffer target_01ff81fc
#define ReleaseSceneImageBuffer target_021de6b0
/* NAMES END */
typedef unsigned int u32;

extern void * DestructImageBuffer();
extern void DestroyArray();
extern void ReleaseSceneImageBuffer();

void * ConstructSceneArrays(void *a1)
{
  ReleaseSceneImageBuffer((int)a1);
  DestructImageBuffer((char *)a1 + 2000);
  DestroyArray((int)a1 + 1680, 8, 40, 0x01ff81fcu);
  DestroyArray((int)a1 + 80, 40, 40, 0x01ff81fcu);
  DestroyArray((int)a1, 2, 40, 0x01ff81fcu);
  return a1;
}

