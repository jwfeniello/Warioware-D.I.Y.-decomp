/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadGraphicsEditorResourceSet ov017_021e48c8_usa_LoadGraphicsEditorResourceSet
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define NNS_G2dFontInitAuto target_02089fc4
#define LoadFile target_02001304
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern char target_022054d4[]; /* passed to LoadTwoResources */
extern const char *target_0220313c[][3]; /* font file names per font set */
void LoadTwoResources(const char *), FreeHeapLocked(void *),
    NNS_G2dFontInitAuto(GraphicsFont *, void *);
void *LoadFile(const char *, int);
}

/* Loads the three fonts of the current font set: for each, frees the old
 * file, loads target_0220313c[fontSet][i] and initialises the font on it. */
extern "C" void LoadGraphicsEditorResourceSet(GraphicsEditor *editor) {
  LoadTwoResources(target_022054d4);
  for (int i = 0; i < 3; ++i) {
    if (editor->fontFiles[i]) {
      FreeHeapLocked(editor->fontFiles[i]);
      editor->fontFiles[i] = 0;
    }
    editor->fontFiles[i] = LoadFile(target_0220313c[editor->fontSet][i], 0);
    NNS_G2dFontInitAuto(&editor->fonts[i], editor->fontFiles[i]);
  }
}
