/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveTransferChanges ov005_021f8284_usa_SaveTransferChanges
#define gSaveManagerHigh target_021cad24
#define gSaveManager target_021a2d24
#define CommitTransferAndSave target_02200088
#define CommitSaveWithWorkerSync target_0202c25c
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_GetByte31F8 target_02026428
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_021a2b5f, target_021a2b65, gSaveManagerHigh[],
    gSaveManager[];
void CommitTransferAndSave(u8 *), CommitSaveWithWorkerSync(u8 *);
int GetTransferContext_020263b8(), Transfer_GetByte31F8(int);
}

extern "C" void SaveTransferChanges(u8 *s) {
  int slot = GetTransferContext_020263b8();
  if (target_021a2b5f || target_021a2b65 || Transfer_GetByte31F8(slot)) {
    target_021a2b5f = 0;
    target_021a2b65 = 0;
    CommitTransferAndSave(s);
    gSaveManagerHigh[0xb08] = 1;
    if (gSaveManagerHigh[0xb08])
      CommitSaveWithWorkerSync(gSaveManager);
  }
}
