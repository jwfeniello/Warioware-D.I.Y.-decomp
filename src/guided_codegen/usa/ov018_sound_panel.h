#ifndef OV018_SOUND_PANEL_H
#define OV018_SOUND_PANEL_H

typedef unsigned char u8;
union SoundPoint {
  struct {
    int x, y;
  };
  int xy[2];
};
extern "C" SoundPoint target_0220a244[];

#endif
