/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteChecksummedSaveBlock main_0202c45c_usa_typed
#define ReadCartridgeBackupData target_020071f8
#define ByteChecksum target_0202d3e8
#define ToggleSaveBlockBank target_0202c408
/* NAMES END */
typedef unsigned int u32;

extern int ReadCartridgeBackupData();
extern unsigned int ByteChecksum();
extern void ToggleSaveBlockBank();

void  WriteChecksummedSaveBlock(int a1, int a2, unsigned int *a3, unsigned int a4)
{
  int v8; 

  ToggleSaveBlockBank((void *)a1, a2);
  v8 = *(char *)(a1 + a2 + 24);
  *a3 = ByteChecksum((int)(a3 + 1), a4);
  ReadCartridgeBackupData(((void *)0x219F920u), ((v8 + 2 * a2) << 16) + 0x20000, (int *)a3, a4 + 4);
}

