/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LayoutMenuPanelByMode main_02041bbc_usa_context
#define LayoutTextControlTilemap target_02041be4
#define LayoutMenuPanelBackground target_02042078
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

 LayoutTextControlTilemap();
 LayoutMenuPanelBackground();

void LayoutMenuPanelByMode(s32 arg0, s32 arg1) {
    switch (arg1) {
    case 0:
        LayoutTextControlTilemap((void *) arg0);
        return;
    case 1:
        LayoutMenuPanelBackground((void *) arg0);
        return;
    }
}

