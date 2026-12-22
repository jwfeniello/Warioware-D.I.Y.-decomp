#include "wwdiy/makermatic.h"
#include "wwdiy/decls/main_graphics.h"

extern unsigned char gSaveManagerHigh[];
extern void SetKeyboardText();
extern void OpenMakerNameEntry();

#define HIGH_WRITE_RECORD 0xb2c        /* SaveManagerHigh.writeRecord (wwdiy/save.h) */
#define CREATION_TITLE 28              /* RecordFile.title of wwdiy/record_player.h */
#define CREATION_TITLE_END 52

/* Opens the name entry on an existing creation's title
 * (MAKERMATIC_CB_EDIT_TITLE): as OpenMakerNameEntry, then loads the title
 * of the creation in writeRecord into the keyboard and enables its OK
 * button. */
void OpenMakerRenameEntry(MakerMatic *scene)
{
  void *title;

  OpenMakerNameEntry(scene);
  title = (void *)((*(unsigned int *)(gSaveManagerHigh + HIGH_WRITE_RECORD)) + CREATION_TITLE);
  *(unsigned char *)((*(unsigned int *)(gSaveManagerHigh + HIGH_WRITE_RECORD)) + CREATION_TITLE_END) = 0;
  SetKeyboardText(&scene->keyboard, title);
  JumpObjectMotionToStart(&scene->keyboard.okButton);
}
