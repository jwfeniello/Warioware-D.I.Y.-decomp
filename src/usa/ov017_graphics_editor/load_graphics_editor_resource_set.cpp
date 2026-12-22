typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_system.h"

extern "C" {
extern char str_Common_ov017[]; /* passed to SetRomDirectory */
extern const char *LoadGraphicsEditorResourceSet_data_0220313c[][3]; /* font file names per font set */
void SetRomDirectory(const char *), NNS_G2dFontInitAuto(GraphicsFont *, void *);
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
