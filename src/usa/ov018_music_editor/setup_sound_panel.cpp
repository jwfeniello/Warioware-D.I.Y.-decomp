#include "generated/ov018_sound_panel.h"
#include "wwdiy/music_editor.h"
extern "C" {
void StartDisplayFade(u8 *, int, int, int, int),
    FadeArrangementVoices(ArrangementScene *, int);
}

/* Shows the list control with table handler 65, clears bit 7 of
 * listA834's flags and calls FadeArrangementVoices(16), as the
 * other handlers that open the list control do. */
extern "C" void SetupSoundPanel(ArrangementScene *scene) {
  StartDisplayFade(scene->listControl, 2, 16, 1, 1);
  MemberCallbackRecord p = {gArrangementCallbacks[65].functionAddress,
                            gArrangementCallbacks[65].encodedThisAdjustment - 112};
  *(MemberCallbackRecord *)&((MusicListControl *)scene->listControl)->callback = p;
  scene->listA834.flags &= ~0x80;
  FadeArrangementVoices(scene, 16);
}
