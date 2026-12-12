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
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)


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



