/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructAudioRecorder main_0201988c_usa_typed
#define ChannelBaseDestructor_02018698 target_02018698
#define DestroyArray target_020b6020
#define ResetChannelManagerSlots target_02019f64
/* NAMES END */
typedef unsigned int u32;

extern void * ChannelBaseDestructor_02018698();
extern void ResetChannelManagerSlots();
extern void DestroyArray();

int ** ConstructAudioRecorder(int **a1)
{
  *a1 = (int *)0x20c09b8u;
  ResetChannelManagerSlots(a1);
  DestroyArray((int)(a1 + 981), 16, 92, 0x02019878u);
  DestroyArray((int)(a1 + 613), 16, 92, 0x02019878u);
  ChannelBaseDestructor_02018698(a1 + 593);
  ChannelBaseDestructor_02018698(a1 + 573);
  return a1;
}

