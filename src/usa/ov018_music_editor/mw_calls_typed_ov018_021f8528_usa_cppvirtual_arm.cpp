/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseSongGeneratorPanel ov018_021f8528_usa_cppvirtual
#define ReleaseTileBuffer target_02008dec
/* NAMES END */
#include "wwdiy/music_editor.h"

/* The panel seen as a C++ object, for its tenth virtual function. */
struct PanelObject {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual int method_9(...);
};
extern "C" void ReleaseTileBuffer(...);

/* Cleanup of the song generator panel (its offsets, not the arrangement
 * scene's): calls its virtual function 9, releases the tilemap's buffer
 * and clears the generator's table pointers. */
extern "C" void ReleaseSongGeneratorPanel(SongGeneratorPanel *panel)
{
  ((PanelObject *)panel)->method_9();
  ReleaseTileBuffer(panel->tilemap);
  panel->chordTable = 0;
  panel->melodyRhythmTable = 0;
  panel->bassRhythmTable = 0;
  panel->drumTable = 0;
  panel->phraseTable = 0;
  panel->melodyPresets = 0;
  panel->bassPresets = 0;
  panel->rhythmPresets = 0;
}
