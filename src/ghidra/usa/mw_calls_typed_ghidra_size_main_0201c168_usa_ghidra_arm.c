/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseChannelEntriesById main_0201c168_usa_ghidra
#define UpdateChannelRecordQueue_0201bfc8 target_0201bfc8
/* NAMES END */
typedef unsigned int u32;

typedef unsigned int uint;
typedef unsigned char byte;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned short undefined2;
#define true 1
#define false 0
extern void UpdateChannelRecordQueue_0201bfc8();

void ReleaseChannelEntriesById(undefined *arg0,int arg1)

{
  undefined *arg1_00;
  uint uVar1;
  bool bVar2;
  
  do {
    bVar2 = false;
    for (uVar1 = 0; uVar1 < *(uint *)(arg0 + 0x8ac); uVar1 = uVar1 + 1) {
      arg1_00 = *(undefined **)(arg0 + uVar1 * 4 + 0x7ac);
      bVar2 = (uint)(byte)arg1_00[0x10] == arg1;
      if (bVar2) {
        *(undefined2 *)(arg1_00 + 0x14) = 0;
        UpdateChannelRecordQueue_0201bfc8(arg0,arg1_00);
        break;
      }
    }
    if (!bVar2) {
      return;
    }
  } while( true );
}

