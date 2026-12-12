/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSoundEditorFrame ov018_021ed404_usa_idavirtual
#define DrawNextMessageGlyph target_02039198
#define IncrementCounter target_02039d4c
#define DrawScoreBarBackgroundsAndNumbers target_021f5ba4
#define UpdateArrangementPlayhead target_021f635c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

/* The widget list object at 0x38 (vtable38); slot 3 of its vtable takes the
 * frame time. */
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

/* Frame update of the arrangement scene: moves the playhead, redraws the
 * bar backgrounds and numbers with the six words at 0x20A4C-0x20A60,
 * updates the widget list at 0x38 with the frame time (a word of the
 * virtual base, found through the vtable's offset at -12, +0x1C), draws
 * the next message glyph and counts the frame. */
extern "C" void UpdateSoundEditorFrame(ArrangementScene *scene)
{
  UpdateArrangementPlayhead(scene);
  DrawScoreBarBackgroundsAndNumbers(
    scene,
    scene->barDrawArgs[0],
    scene->barDrawArgs[1],
    scene->barDrawArgs[2],
    scene->barDrawArgs[3],
    scene->barDrawArgs[4],
    scene->barDrawArgs[5]);
  ((VirtualInterface0 *)&scene->vtable38)->invoke(*(u32 *)((char *)scene + *(u32 *)(*(u32 *)scene - 12) + 28));
  DrawNextMessageGlyph(scene);
  IncrementCounter(scene, 1);
}
