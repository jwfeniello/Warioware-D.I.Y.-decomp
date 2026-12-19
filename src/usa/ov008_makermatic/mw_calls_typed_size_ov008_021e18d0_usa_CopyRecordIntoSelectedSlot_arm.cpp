/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyMakerSlot ov008_021e18d0_usa_CopyRecordIntoSelectedSlot
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define ShowButtonStateAndPlaySound target_02037bd4
#define MIi_CpuCopyFast target_020955c4
#define SetMakerSlotEntry target_0202a3dc
#define SetMotionReverse target_0200ee2c
#define StartMotionDelay target_0200f274
#define PlaySoundEffect target_02005ba4
#define GetCreationSize target_0202d410
#define GetMakerSlotEntry target_0202a3f0
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
extern u8 gSaveManager[], gSaveManagerHigh[];
void ShowButtonStateAndPlaySound(MakerMatic *, MakerMaticSprite *, int, int, int),
    MIi_CpuCopyFast(u8 *, u8 *, unsigned), SetMakerSlotEntry(u8 *, int, int, int),
    SetMotionReverse(MakerMaticSprite *, int), StartMotionDelay(SceneList *, int),
    PlaySoundEffect(u8 *, int);
unsigned GetCreationSize(int);
short GetMakerSlotEntry(u8 *, int, int);
}
#define HIGH_DIRTY 0xb08               /* SaveManagerHigh.dirty (wwdiy/save.h) */
#define MAKERMATIC_COPY_FRAMES 9

/* Press handler of the copy-here button: copies the copy source slot's
 * creation and its slot entry (SaveRecord.groupPairSlots) to the chosen
 * slot, marks the save dirty, and after 9 frames ends copy mode
 * (MAKERMATIC_CB_COPY_END_B). */
extern "C" void CopyMakerSlot(MakerMatic *scene, MakerMaticSprite *button) {
  ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
  u8 *source = scene->slotData[scene->copySource];
  u8 *target = scene->slotData[gMakerMaticSlot];
  MIi_CpuCopyFast(source, target, GetCreationSize(gMakerMaticKind));
  SetMakerSlotEntry(
      gSaveManager, gMakerMaticKind, gMakerMaticSlot,
      GetMakerSlotEntry(gSaveManager, gMakerMaticKind, scene->copySource));
  gSaveManagerHigh[HIGH_DIRTY] = 1;
  SetMotionReverse(&scene->slotButtons[MAKERMATIC_SLOT_COPY_HERE], 0);
  MAKERMATIC_WIDGET0_ACTIVE_BYTE(scene) &= ~MAKERMATIC_ACTIVE_BIT;
  scene->base.control.flags |= SCENE_CONTROL_LOCKED;
  StartMotionDelay(&scene->base.control, MAKERMATIC_COPY_FRAMES);
  MAKERMATIC_SET_CALLBACK(scene->base.control.done, MAKERMATIC_CB_COPY_END_B);
  PlaySoundEffect(scene->sounds[0], MAKERMATIC_SOUND_STORED);
}
