#ifndef WWDIY_MUSIC_ACCESS_H
#define WWDIY_MUSIC_ACCESS_H

// A music pattern with the member functions some of the game's code reads it
// through. They were inline in the original: the registers the compiler
// picks for a note's address (step + pattern, then the row) only come out
// right when the access is made by an inlined member function; the same
// expression written out, or in a function that takes the pattern as an
// argument, gives others.

#include "wwdiy/music.h"

#pragma always_inline on

struct PatternAccess : MusicPattern {
  // The note slot of a melodic track or the drum of a drum row at a step,
  // or MUSIC_NO_NOTE.
  int Note(int track, int step) const { return notes[track][step]; }
  int Drum(int row, int step) const { return drums[row][step]; }
};

#endif
