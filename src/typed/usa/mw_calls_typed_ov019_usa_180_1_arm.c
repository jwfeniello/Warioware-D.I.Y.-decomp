/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetEditorDragCursor ov019_022011e0_usa_typed
#define SetAnimationActive target_0200ee2c
#define LoadEditorBufferedTilemap target_021f825c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern void SetAnimationActive();
extern void LoadEditorBufferedTilemap();

void  ResetEditorDragCursor(void *a1, int a2)
{
  SetAnimationActive((char *)a1 + 3204, 0);
  *((u8 *)a1 + 12100) &= ~1u;
  *((u8 *)a1 + 14308) &= ~1u;
  *((u8 *)a1 + 15044) &= ~1u;
  *((u8 *)a1 + 15412) &= ~1u;
  *((u8 *)a1 + 15780) &= ~1u;
  *((u8 *)a1 + 16148) &= ~1u;
  *((u8 *)a1 + 14676) &= ~1u;
  *((u16 *)a1 + 64281) = 128;
  *((u16 *)a1 + 64282) = 96;
  LoadEditorBufferedTilemap((int)a1, a2);
}

