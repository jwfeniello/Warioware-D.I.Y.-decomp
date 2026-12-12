/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSlotPendingCallback main_0202453c_usa_backend
#define MemClearWrapper target_02020b8c
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;
extern void MemClearWrapper();

void SetSlotPendingCallback(int arg0, undefined *arg1, char * slot_2)

{

  
  if (slot_2 == (char *)0x0) {
    MemClearWrapper(0x1679);
  }
  if (*slot_2 == '\0') {
    MemClearWrapper(0x167a);
  }
  if (slot_2[0x1041] != '\0') {
    MemClearWrapper(0x167b);
  }
  slot_2[0x1041] = '\x01';
  *(int *)(slot_2 + 0x1044) = arg0;
  return;
}

