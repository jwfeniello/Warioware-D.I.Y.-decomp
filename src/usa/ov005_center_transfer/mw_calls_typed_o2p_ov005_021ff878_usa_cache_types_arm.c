/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueTransferProfileName ov005_021ff878_usa_cache_types
#define QueueTransferChannelRequest target_021ff5e0
#define QueueTransferChannelItem target_021ff694
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;

extern u8 target_021a2d5f[];
extern u8 target_02204fa0[];
extern void QueueTransferChannelRequest();
extern void QueueTransferChannelItem();

void QueueTransferProfileName(undefined *arg0)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = *(int *)(arg0 + 0x39fac);
  uVar1 = 0;
  do {
    *(undefined1 *)(iVar2 + uVar1) = *(undefined1 *)(uVar1 + ((u32)target_021a2d5f));
    uVar1 = uVar1 + 1;
  } while (uVar1 < 0x13);
  *(undefined1 *)(*(int *)(arg0 + 0x39fac) + 0x12) = (*(unsigned char *)(target_02204fa0+0x2));
  QueueTransferChannelRequest(arg0,0,*(undefined **)(arg0 + 0x39fac),0x20);
  QueueTransferChannelItem(arg0,0,*(int *)(arg0 + 0x39fb0),0x20);
  return;
}
