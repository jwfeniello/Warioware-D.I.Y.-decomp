/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CompleteChannelRequestWithCopy main_0201fe10_usa_lines
#define MemCopyWrapper target_0201856c
#define CompleteChannelRequest target_0201c3f8
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;

typedef int bool;
typedef unsigned char undefined;
extern void MemCopyWrapper();
extern void CompleteChannelRequest();

void CompleteChannelRequestWithCopy(undefined *arg0,undefined *arg1)

{
  u16 sVar1;
  
  sVar1 = *(short *)(arg1 + 2);
  if (sVar1 != 0) {
    if (sVar1 != 10 && sVar1 != 0xf) {
      MemCopyWrapper(0x217a);
    }
    CompleteChannelRequest(*(undefined **)(arg0 + 0x1750),*(int *)(arg1 + 0x20),'\x01');
    return;
  }
  if (*(u16 *)(arg1 + 8) != 0x14) {
    MemCopyWrapper(0x2185);
  }
  if (*(u16 *)(arg1 + 0xe) != 0) {
    MemCopyWrapper(0x2186);
  }
  CompleteChannelRequest(*(undefined **)(arg0 + 0x1750),*(int *)(arg1 + 0x20),'\0');
  return;
}

