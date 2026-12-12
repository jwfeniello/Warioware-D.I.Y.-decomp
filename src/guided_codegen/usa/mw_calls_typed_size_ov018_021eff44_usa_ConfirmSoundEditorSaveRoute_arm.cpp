/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmSoundEditorSaveRoute ov018_021eff44_usa_ConfirmSoundEditorSaveRoute
#define gMusicSong target_021a2c1c
#define ShowControlWithParams target_02012198
#define SetBgLayersVisibility_021f4430 target_021f4430
#define CopySoundRecord target_02031e70
#define MemCopyAsm target_020956d8
#define ClearAndInitTrackData target_02031ebc
#define RestartControlAnimation target_0200f274
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Binding)();
extern "C" {
extern Action target_0220a244[];
extern u8 target_021a2b75, target_021a2b6b, *target_021a2bf8, *gMusicSong,
    target_021a5d24[];
extern int target_021a2be4, target_021a2bf4, target_021a2c9c, target_021a2bfc,
    target_021a2c20, target_021a2c08;
void ShowControlWithParams(u8 *, int, int, int, int), SetBgLayersVisibility_021f4430(u8 *, int),
    MemCopyAsm(u8 *, u8 *, int), CopySoundRecord(u8 *, u8 *, int, int),
    ClearAndInitTrackData(u8 *), RestartControlAnimation(u8 *, int);
}

/* Three outcomes. If target_021a2b75 is set, or else editor +0x1c9e4 is set,
 * shows control +0x1bc84 with callback 59 (or 13), clears bit 0x80 of
 * editor +0xa854, sets the background layers and copies target_021a2bf4
 * into target_021a2be4 (or target_021a2c9c). Otherwise copies the song at
 * target_021a2bf8 (saved by BeginSoundSelection) into the editor at
 * +0x1c9e8 and sets editor +0x209e8, calls CopySoundRecord(target_021a2bf8,
 * gMusicSong, target_021a2bf4, target_021a2bfc), makes target_021a2bf8 the
 * gMusicSong again, restores target_021a2c20 from target_021a2c08, clears
 * target_021a2b6b, reinitialises the track data and installs callback 27. */
extern "C" void ConfirmSoundEditorSaveRoute(u8 *editor) {
  if (target_021a2b75) {
    ShowControlWithParams(editor + 0x1bc84, 2, 16, 1, 1);
    *(Binding *)(editor + 0x1bd38) = static_cast<Binding>(target_0220a244[59]);
    editor[0xa854] &= ~128;
    SetBgLayersVisibility_021f4430(editor, 16);
    target_021a2be4 = target_021a2bf4;
    return;
  }
  if (editor[0x1c9e4]) {
    ShowControlWithParams(editor + 0x1bc84, 2, 16, 1, 1);
    *(Binding *)(editor + 0x1bd38) = static_cast<Binding>(target_0220a244[13]);
    editor[0xa854] &= ~128;
    SetBgLayersVisibility_021f4430(editor, 16);
    target_021a2c9c = target_021a2bf4;
    return;
  }
  MemCopyAsm(target_021a2bf8, editor + 0x1c9e8, sizeof(MusicSong));
  editor[0x209e8] = 1;
  CopySoundRecord(target_021a2bf8, gMusicSong, target_021a2bf4,
                  target_021a2bfc);
  target_021a2c20 = target_021a2c08;
  gMusicSong = target_021a2bf8;
  target_021a2b6b = 0;
  ClearAndInitTrackData(target_021a5d24);
  RestartControlAnimation(editor + 56, 32);
  *(Binding *)(editor + 0xec) = static_cast<Binding>(target_0220a244[27]);
  ShowControlWithParams(editor + 0x1bc84, 2, 16, 1, 1);
}
