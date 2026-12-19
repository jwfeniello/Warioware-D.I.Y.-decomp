/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadGraphicsEditorResourceSet ov017_021e48c8_usa_LoadGraphicsEditorResourceSet
#define SetRomDirectory target_0200136c
#define LoadGraphicsEditorResourceSet_data_0220313c target_0220313c
#define str_Common_ov017 target_022054d4
#define FreeHeapLocked target_0200274c
#define NNS_G2dFontInitAuto target_02089fc4
#define LoadFile target_02001304
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern char str_Common_ov017[]; /* passed to SetRomDirectory */
extern const char *LoadGraphicsEditorResourceSet_data_0220313c[][3]; /* font file names per font set */
void SetRomDirectory(const char *), FreeHeapLocked(void *),
    NNS_G2dFontInitAuto(GraphicsFont *, void *);
void *LoadFile(const char *, int);
}

/* Loads the three fonts of the current font set: for each, frees the old
 * file, loads LoadGraphicsEditorResourceSet_data_0220313c[fontSet][i] and initialises the font on it. */
extern "C" void LoadGraphicsEditorResourceSet(GraphicsEditor *editor) {
  SetRomDirectory(str_Common_ov017);
  for (int i = 0; i < 3; ++i) {
    if (editor->fontFiles[i]) {
      FreeHeapLocked(editor->fontFiles[i]);
      editor->fontFiles[i] = 0;
    }
    editor->fontFiles[i] = LoadFile(LoadGraphicsEditorResourceSet_data_0220313c[editor->fontSet][i], 0);
    NNS_G2dFontInitAuto(&editor->fonts[i], editor->fontFiles[i]);
  }
}
