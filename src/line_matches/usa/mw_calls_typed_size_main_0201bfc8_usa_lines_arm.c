/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateChannelRecordQueue_0201bfc8 main_0201bfc8_usa_lines
#define SetRecordAndSize target_0201b79c_a2
#define FindChannelSlotById target_0201bf60_a2
#define ClearChannelRecord target_0201b554_a2
#define CopyChannelRecord target_020196a0_a2
#define ReleaseChannelSlotByPointer target_02019b7c_a2
#define EnqueueChannelRecord target_0201b9c4_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned char uchar;
typedef int bool;
#define true 1
#define false 0
extern s32 SetRecordAndSize(u32 *, s32);
extern s32 FindChannelSlotById(s32, s32);
extern u32 ClearChannelRecord(u32, u32);
extern void * CopyChannelRecord(void *, u8 *);
extern void ReleaseChannelSlotByPointer(void *, void *);
extern void EnqueueChannelRecord(s32, u8 *);

void UpdateChannelRecordQueue_0201bfc8(int *arg0,void *arg1)

{
  bool bVar1;
  uint *arg0_00;
  uint uVar2;
  bool bVar3;
  uchar auStack_30 [24];
  
  bVar1 = false;
  bVar3 = *(u16 *)((int)arg1 + 0x14) != 0;
  if (arg0[0x22b] != 0) {
    if (bVar3) {
      CopyChannelRecord(auStack_30,arg1);
    }
    arg0_00 = (uint *)FindChannelSlotById((int)arg0,(int)arg1);
    if (arg0_00 != (uint *)0x0) {
      ReleaseChannelSlotByPointer(arg0,arg0_00);
      SetRecordAndSize(arg0_00,0);
    }
    for (uVar2 = 0; uVar2 < arg0[0x22b] - 1U; uVar2 = uVar2 + 1) {
      if ((bVar1) || ((void *)arg0[uVar2 + 0x1eb] == arg1)) {
        bVar1 = true;
        arg0[uVar2 + 0x1eb] = arg0[uVar2 + 0x1ec];
      }
    }
    arg0[0x22b] = arg0[0x22b] - 1U;
    ClearChannelRecord((uint)arg0,(uint)arg1);
    if (bVar3) {
      EnqueueChannelRecord((int)arg0,auStack_30);
    }
  }
  return;
}

