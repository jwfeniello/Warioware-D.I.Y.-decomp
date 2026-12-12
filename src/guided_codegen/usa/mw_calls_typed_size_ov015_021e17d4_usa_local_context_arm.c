/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRuleFrameEntry ov015_021e17d4_usa_local_context
#define DrawScaledObjectFramePreview target_0202d090
#define CopyObjectFrameTiles target_0202fd88
#define GetRuleFrameEntry target_021e1a2c
/* NAMES END */
typedef unsigned int u32;

typedef _Bool bool;
typedef struct st_21e17d4_0 {
  int field_0;
  int field_4;
  int field_8;
  short field_c;
  short field_e;
  short field_10;
  short field_12;
} st_21e17d4_0;

extern char target_021c53a4;
extern int DrawScaledObjectFramePreview();
extern int CopyObjectFrameTiles();
extern int GetRuleFrameEntry();
extern void *target_021cb850;

void UpdateRuleFrameEntry(unsigned int a0, int a1, unsigned int a2,
                                      unsigned int a3) {
  st_21e17d4_0 *v2;
  unsigned int v0;

  v0 = a3;
  v2 = GetRuleFrameEntry(a0, a1);
  if (!v2)
    return;
  void **context = &target_021cb850;
  if (!DrawScaledObjectFramePreview((*context), v2->field_0, v2->field_4, v2->field_8,
                       v2->field_c, v2->field_e, v2->field_10, v2->field_12))
    return;
  (&target_021c53a4)[a1] = 1;
  CopyObjectFrameTiles((*context), a0 + 9416, v2->field_0, v2->field_4, v2->field_8);
  return;
}
