/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopySoundPattern ov018_021f719c_usa_CopySoundPattern
/* NAMES END */

typedef unsigned char u8;
struct SoundPattern {
  signed char notes[4][32], effects[4][32];
  u8 channels[5], settings[5], values[5], padding, flags;
};
extern "C" void CopySoundPattern(u8 *editor,
                                                    SoundPattern *source,
                                                    SoundPattern *dest) {
  for (int beat = 0; beat < 32; ++beat) {
    for (int track = 0; track < 4; ++track)
      dest->notes[track][beat] = source->notes[track][beat];
    for (int track = 0; track < 4; ++track)
      dest->effects[track][beat] = source->effects[track][beat];
  }
  for (int ch = 0; ch < 5; ++ch) {
    dest->channels[ch] = source->channels[ch];
    dest->settings[ch] = source->settings[ch];
    dest->values[ch] = source->values[ch];
  }
  dest->flags = source->flags;
}
