/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSoundPlayer main_02005b54_usa_call
#define DestructSoundPlayer main_02005b70_usa_call
#define StopSoundPlayer main_02005be0_usa_call
#define ConstructStreamBuffer main_02005ca0_usa_body
#define StopMusic main_02005f8c_usa_call
#define ClearSoundHeap main_02006014_usa_call
#define StopStreamEffect main_020061c8_usa_call
#define DestructSoundSystem main_02006bfc_usa_call
#define ConstructBackupDevice main_02006c98_usa_body
#define ConstructFontSet main_020077e8_usa
#define DestructFontSet main_02007808_usa_call
#define FreeFontSet main_02007894_usa_call
#define ConstructPalette main_02007930_usa_body
#define DestructPalette main_0200794c_usa_call
#define DeletePalette main_0200796c_usa_call
#define AllocPalette main_02007994_usa_call
#define FreePalette main_020079c0_usa_call
#define LoadPaletteData main_02007a08_usa_call
#define CopyPalette main_02007a24_usa_call
#define CopyPaletteRange main_02007a40_usa_call
#define FreeHeapLocked target_0200274c
#define GetSoundHeap target_02006248
#define gPaletteVtable target_020bffac
#define NNS_SndHandleInit target_0208c33c
#define NNS_SndPlayerStopSeq target_0208c230
#define NNS_SndHandleReleaseSeq target_0208c348
#define gBackupDevice target_0219f920
#define AllocWithFlags target_02002730
#define OperatorDelete_02002878 target_02002878
#define NNS_SndHeapClear target_0208dbbc
#define NNS_SndCaptureSetOutputEffectCallback target_0208f148
#define RetryCardOperation target_020076b4
#define MIi_CpuCopy16 target_020954f0
/* NAMES END */
#include "wwdiy/scene.h"
#include "wwdiy/system.h"

void *AllocWithFlags(unsigned int size, int clear);
void FreeHeapLocked(void *block);
void OperatorDelete_02002878(void *block);
void NNS_SndHandleInit(void *handle);                  /* probably NNS_SndHandleInit */
void NNS_SndPlayerStopSeq(void *handle, int fadeFrames); /* stops what the handle plays */
void NNS_SndHandleReleaseSeq(void *handle);
void NNS_SndHeapClear(void *heap);
void *GetSoundHeap(SoundSystem *sound, int heap);
void NNS_SndCaptureSetOutputEffectCallback(void *callback, void *argument); /* the sound stream's effect */
int RetryCardOperation(BackupDevice *device);
void MIi_CpuCopy16(const void *source, void *dest, int size);
extern BackupDevice gBackupDevice;

/* ---- Sound players: the handle a screen plays its effects with ---- */

typedef struct SoundPlayer {
  int handle;                      /* an NNSSndHandle */
  unsigned char playing;           /* 0x4 PlaySoundOnce has played its sound */
} SoundPlayer;

/* The constructor. */
SoundPlayer *ConstructSoundPlayer(SoundPlayer *player)
{
  NNS_SndHandleInit(player);
  player->playing = 0;
  return player;
}

/* The destructor: lets go of the sound, which plays on. */
SoundPlayer *DestructSoundPlayer(SoundPlayer *player)
{
  NNS_SndHandleReleaseSeq(player);
  return player;
}

/* Fades the player's sound out in `fadeFrames` frames (0 at once) and lets
 * PlaySoundOnce play again. */
void StopSoundPlayer(SoundPlayer *player, int fadeFrames)
{
  NNS_SndPlayerStopSeq(player, fadeFrames);
  player->playing = 0;
}

/* ---- The sound system ---- */

/* The memory of the sound stream: 4 KB on a 32-byte boundary somewhere in a
 * slightly larger block (SoundSystem.unknownD4008; `aligned` is its
 * streamBuffer field, which InitSoundStreamHeapAndThread passes to the
 * stream with the size 0x1000). */
#define STREAM_BUFFER_SIZE 0x1000
#define STREAM_BUFFER_ALIGN 32
typedef struct StreamBuffer {
  unsigned char memory[STREAM_BUFFER_SIZE + STREAM_BUFFER_ALIGN];
  unsigned int aligned;            /* 0x1020 */
} StreamBuffer;

/* Its constructor: finds the boundary. */
StreamBuffer *ConstructStreamBuffer(StreamBuffer *buffer)
{
  buffer->aligned = ((unsigned int)buffer->memory + STREAM_BUFFER_ALIGN - 1) & ~(STREAM_BUFFER_ALIGN - 1);
  return buffer;
}

/* Fades the music out in `fadeFrames` frames and allows the next
 * PlayMusicOnce. */
void StopMusic(SoundSystem *sound, int fadeFrames)
{
  NNS_SndPlayerStopSeq(sound->musicHandle, fadeFrames);
  sound->musicStarted = 0;
}

/* Empties sound heap `heap` (GetSoundHeap). Looks at the save chip first, as
 * everything does that uses the game card's bus. */
void ClearSoundHeap(SoundSystem *sound, int heap)
{
  if (GetSoundHeap(sound, heap) != 0) {
    RetryCardOperation(&gBackupDevice);
    NNS_SndHeapClear(GetSoundHeap(sound, heap));
  }
}

/* Turns the stream effect off (SetStreamEffect) and frees its work area. */
void StopStreamEffect(SoundSystem *sound)
{
  NNS_SndCaptureSetOutputEffectCallback(0, 0);
  sound->effect.samples = 0;
  sound->effect.rate = 0;
  if (sound->effectBuffer != 0) {
    FreeHeapLocked(sound->effectBuffer);
    sound->effectBuffer = 0;
  }
}

/* The destructor of gSound: lets go of the music. */
SoundSystem *DestructSoundSystem(SoundSystem *sound)
{
  NNS_SndHandleReleaseSeq(sound->musicHandle);
  return sound;
}

/* ---- The save chip ---- */

/* The constructor of gBackupDevice: not ready until its start-up has read the
 * card's header. */
BackupDevice *ConstructBackupDevice(BackupDevice *device)
{
  device->lockId = 0;
  device->ready = 0;
  device->busy = 0;
  return device;
}

/* ---- The fonts ---- */

#define FONT_FILES 6
/* The object LoadFonts fills; only the loaded files are used here. */
typedef struct FontSet {
  void *files[FONT_FILES];
} FontSet;
void target_02007894(FontSet *set);            /* FreeFontSet, below */

/* The constructor: no files loaded. */
void ConstructFontSet(FontSet *set)
{
  set->files[0] = 0;
  set->files[1] = 0;
  set->files[2] = 0;
  set->files[3] = 0;
  set->files[4] = 0;
  set->files[5] = 0;
}

/* The destructor. */
FontSet *DestructFontSet(FontSet *set)
{
  target_02007894(set);
  return set;
}

/* Frees the font files. */
void FreeFontSet(FontSet *set)
{
  if (set->files[0] != 0) {
    FreeHeapLocked(set->files[0]);
    set->files[0] = 0;
  }
  if (set->files[1] != 0) {
    FreeHeapLocked(set->files[1]);
    set->files[1] = 0;
  }
  if (set->files[2] != 0) {
    FreeHeapLocked(set->files[2]);
    set->files[2] = 0;
  }
  if (set->files[3] != 0) {
    FreeHeapLocked(set->files[3]);
    set->files[3] = 0;
  }
  if (set->files[4] != 0) {
    FreeHeapLocked(set->files[4]);
    set->files[4] = 0;
  }
  if (set->files[5] != 0) {
    FreeHeapLocked(set->files[5]);
    set->files[5] = 0;
  }
}

/* ---- Palette buffers (C++ class CPlt by its type info) ---- */

/* PaletteBuffer (wwdiy/scene.h) with its vtable and the size of `colors`. */
typedef struct Palette {
  void *vtable;
  unsigned char *colors;           /* 0x4 on the heap, null for none */
  unsigned short size;             /* 0x8 bytes */
} Palette;
extern void *gPaletteVtable[];    /* its vtable: the two destructors */
void target_020079c0(Palette *palette);        /* FreePalette, below */
void target_02007a08(Palette *palette, int destOffset, const unsigned char *colors, int sourceOffset,
                     int size);                /* LoadPaletteData, below */

/* The constructor: no colours. */
void ConstructPalette(Palette *palette)
{
  palette->vtable = gPaletteVtable;
  palette->colors = 0;
  palette->size = 0;
}

/* The destructor. */
Palette *DestructPalette(Palette *palette)
{
  palette->vtable = gPaletteVtable;
  target_020079c0(palette);
  return palette;
}

/* The deleting destructor. */
Palette *DeletePalette(Palette *palette)
{
  palette->vtable = gPaletteVtable;
  target_020079c0(palette);
  OperatorDelete_02002878(palette);
  return palette;
}

/* Gives the palette new memory for `count` colours; their values are not
 * set. */
void AllocPalette(Palette *palette, short count)
{
  target_020079c0(palette);
  palette->size = count * sizeof(unsigned short);
  palette->colors = AllocWithFlags(palette->size, 0);
}

/* Frees its colours. */
void FreePalette(Palette *palette)
{
  if (palette->colors != 0) {
    FreeHeapLocked(palette->colors);
    palette->colors = 0;
  }
  palette->size = 0;
}

/* Copies `size` bytes of colours, from byte `sourceOffset` of `colors` to
 * byte `destOffset` of the palette. */
void LoadPaletteData(Palette *palette, int destOffset, const unsigned char *colors, int sourceOffset,
                     int size)
{
  MIi_CpuCopy16(colors + sourceOffset, palette->colors + destOffset, size);
}

/* The same from another palette: all of it... */
void CopyPalette(Palette *palette, int destOffset, Palette *source)
{
  target_02007a08(palette, destOffset, source->colors, 0, source->size);
}

/* ... or a part. */
void CopyPaletteRange(Palette *palette, int destOffset, Palette *source, int sourceOffset,
                             int size)
{
  target_02007a08(palette, destOffset, source->colors, sourceOffset, size);
}
