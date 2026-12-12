/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSoundEditorFrame ov018_021ed404_usa_idavirtual
#define DrawNextMessageGlyph target_02039198
#define IncrementCounter target_02039d4c
#define DrawScoreBarBackgroundsAndNumbers target_021f5ba4
#define UpdateArrangementPlayhead target_021f635c
/* NAMES END */
typedef unsigned int u32;

struct VirtualInterface0 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void invoke(u32);
};
extern "C" void DrawNextMessageGlyph(...);
extern "C" void IncrementCounter(...);
extern "C" void DrawScoreBarBackgroundsAndNumbers(...);
extern "C" void UpdateArrangementPlayhead(...);

extern "C" void  UpdateSoundEditorFrame(void *a1)
{
  UpdateArrangementPlayhead(a1);
  DrawScoreBarBackgroundsAndNumbers(
    a1,
    *((u32 *)a1 + 33427),
    *((u32 *)a1 + 33428),
    *((u32 *)a1 + 33429),
    *((u32 *)a1 + 33430),
    *((u32 *)a1 + 33431),
    *((u32 *)a1 + 33432));
  ((VirtualInterface0 *)((char *)a1 + 56))->invoke(*(u32 *)((char *)a1 + *(u32 *)(*(u32 *)a1 - 12) + 28));
  DrawNextMessageGlyph(a1);
  IncrementCounter(a1, 1);
}

