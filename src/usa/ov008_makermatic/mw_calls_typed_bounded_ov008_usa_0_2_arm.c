/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenMakerRenameEntry ov008_021e1cc4_usa_typed_bounded
#define gSaveManagerHigh target_021cad24
#define OpenMakerNameEntry target_021e1a78
#define EnableButtonAndRefresh target_0200e47c
#define SetKeyboardText target_0203b350
/* NAMES END */
#include "wwdiy/makermatic.h"

extern unsigned char gSaveManagerHigh[];
extern void EnableButtonAndRefresh();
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
  EnableButtonAndRefresh(&scene->keyboard.okButton);
}
