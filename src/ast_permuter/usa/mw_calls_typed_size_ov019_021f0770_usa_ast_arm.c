/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishEditorRectSelection ov019_021f0770_usa_ast
#define PlaySoundEffect target_02005ba4
#define SwapHalfwords_021f0844 target_021f0844
#define StopSoundHandle_02005be0 target_02005be0
#define StartEditorObjectMotionPreview target_021f908c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

void PlaySoundEffect(void *, s32);
void StopSoundHandle_02005be0(void *, s32);
void SwapHalfwords_021f0844(s16 *, s16 *);
void StartEditorObjectMotionPreview(void *);

void FinishEditorRectSelection(void *arg0, void *arg1)
{
  struct ObjectFields
  {
    u8 reserved_0[177968];
    s32 field_2b730;
    u8 reserved_2b734[248];
    u8 field_2b82c;
    u8 reserved_2b82d[1];
    s16 field_2b82e;
    s16 field_2b830;
    s16 field_2b832;
    s16 field_2b834;
    u8 reserved_2b836[8];
    u8 field_2b83e;
  };
  void *temp_r0;
  if (((((u32) ((*((u8 *) (((u8 *) arg1) + 0x21))) << 0x19)) >> 0x1F) != 0) && (((struct ObjectFields *) arg0)->field_2b82c != 0))
  {
    if (((s32) ((struct ObjectFields *) arg0)->field_2b82e) > ((s32) ((struct ObjectFields *) arg0)->field_2b832))
    {
      SwapHalfwords_021f0844(arg0 + 0x2B82E, arg0 + 0x2B832);
    }
    if (((s32) ((struct ObjectFields *) arg0)->field_2b830) > ((s32) ((struct ObjectFields *) arg0)->field_2b834))
    {
      SwapHalfwords_021f0844(arg0 + 0x2B830, arg0 + 0x2B834);
    }
    if (((struct ObjectFields *) arg0)->field_2b730 != 0x16)
    {
      StartEditorObjectMotionPreview(arg0);
    }
    temp_r0 = arg0;
    temp_r0 = temp_r0 + 0x29D8;
    if (((struct ObjectFields *) arg0)->field_2b83e != 0)
    {
      PlaySoundEffect(temp_r0, 0x33);
    }
    else
    {
      PlaySoundEffect(temp_r0, 0x30);
    }
    ((struct ObjectFields *) arg0)->field_2b83e = 0U;
    StopSoundHandle_02005be0(arg0 + 0x29E0, 0);
  }
}

