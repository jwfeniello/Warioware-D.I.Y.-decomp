/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorObjectOrder ov019_021f1108_usa_RefreshEditorObjectOrder
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define CountActiveMicrogameObjects target_020313b4
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;
struct ButtonFlags {
  unsigned char unused : 6, selected : 1, remaining : 1;
};
extern "C" {
extern u8 target_021cad24[];
int CountActiveMicrogameObjects(u8 *);
void MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int), PlaySoundEffect(u8 *, int);
}

extern "C" void RefreshEditorObjectOrder(u8 *editor,
                                                            u8 *widget) {
  if (!((ButtonFlags *)(widget + 33))->selected ||
      *(int *)(editor + 0x2b768) != widget[188])
    return;
  int count = CountActiveMicrogameObjects(*(u8 **)(target_021cad24 + 0xb2c));
  for (int i = 0; i < count; i++) {
    int id = *(signed char *)(editor + 0x2b74d + i);
    int row = i + (15 - count) / 2;
    int x = (short)(row * 11 + 54);
    int y = (short)(135 - row * 5);
    if (id == *(int *)(editor + 0x2b768)) {
      MoveWidgetToAbsolutePositionAlt(editor + 0x21828 + id * 368, x, y, 8, 4);
      MoveWidgetToAbsolutePositionAlt(editor + 0x22db8, x, y, 8, 4);
      editor[0x22e96] = i + 1;
    }
    u8 rank = i + 1;
    u8 *entry = editor + id * 368;
    entry[137478] = rank;
    entry[149838] = rank;
    entry[144318] = rank;
    entry[155358] = rank;
  }
  PlaySoundEffect(editor + 0x29d8, 213);
}
