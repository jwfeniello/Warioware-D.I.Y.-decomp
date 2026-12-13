/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ValidateLoadedCreation main_0202d79c_usa_register_locals
#define MemFill32 target_02095568
#define FreeHeapLocked target_0200274c
#define ComputeRecordChecksum target_0202d8dc
#define ComputeSaveRecordChecksum target_0202d914
#define RebuildObjectOrder target_0202e804
#define InitGameSongPatterns target_020304f0
#define InitBlankRecord target_02031ebc
#define MemCopy32 target_020955c4
#define AllocWithFlags target_02002730
#define IsCreationHeaderChecksumValid target_0202d95c
#define IsCreationBodyChecksumValid target_0202d9d4
#define IsValidArchiveHeader target_0202da58
/* NAMES END */
#include "wwdiy/save.h"

typedef int s32;

#define PACKED_SIZE(creation) (((CreationHeader *)(creation))->packedSize)

/* Old-style declarations, as generated; the arguments are not checked. */
FreeHeapLocked();
ComputeRecordChecksum();
ComputeSaveRecordChecksum();
RebuildObjectOrder();
InitGameSongPatterns();
InitBlankRecord();
MemFill32();                     /* (value, destination, size) */
MemCopy32();                     /* (source, destination, size) */
target_02095860();  /* probably MI_UncompressLZ8(source, destination) */
s32 AllocWithFlags();
s32 IsCreationHeaderChecksumValid();    /* header checksum (CreationHeader.headerChecksum) */
s32 IsCreationBodyChecksumValid(); /* body checksum (CreationHeader.bodyChecksum) */
s32 IsValidArchiveHeader();

/* Checks a creation of SaveKind `kind` just read into `creation`. A bad
 * header checksum or header clears the 0x100-byte header. A packed body
 * (packedSize nonzero) is unpacked in place, through `scratch` or a
 * temporary heap block. A bad body checksum resets the creation to an empty
 * one of its kind; a good game gets its object order rebuilt and both
 * checksums recomputed. */
void ValidateLoadedCreation(void *creation, s32 kind, s32 scratch) {
  s32 workBuffer;
  s32 packedSize;

  if ((IsCreationHeaderChecksumValid(creation, scratch) == 0) ||
      (IsValidArchiveHeader(creation) == 0)) {
    MemFill32(0, creation, SAVE_HEADER_SIZE);
    return;
  }
  packedSize = PACKED_SIZE(creation);
  if (packedSize != 0) {
    workBuffer = scratch;
    if (scratch == 0) {
      workBuffer = AllocWithFlags(packedSize - SAVE_HEADER_SIZE, 0);
    }
    /* Move the packed body out, then unpack it back behind the header. */
    MemCopy32(creation + SAVE_HEADER_SIZE, workBuffer, packedSize - SAVE_HEADER_SIZE);
    target_02095860(workBuffer, creation + SAVE_HEADER_SIZE);
    if (scratch == 0) {
      FreeHeapLocked(workBuffer);
    }
    PACKED_SIZE(creation) = 0;
  }
  if (IsCreationBodyChecksumValid(creation, scratch) == 0) {
    switch (kind) {
    case SAVE_KIND_GAME:
      MemFill32(0, creation, 0x10000);
      InitGameSongPatterns(creation);
      return;
    case SAVE_KIND_RECORD:
      InitBlankRecord(creation);
      return;
    case SAVE_KIND_COMIC:
      MemFill32(0, creation, 0x3800);
      return;
    }
  } else {
    /* A switch: `else if (kind == SAVE_KIND_GAME)` compiles differently. */
    switch (kind) {
    case SAVE_KIND_COMIC:
    case SAVE_KIND_RECORD:
      goto finished;
    case SAVE_KIND_GAME:
      RebuildObjectOrder(creation);
      ComputeRecordChecksum(creation);
      ComputeSaveRecordChecksum(creation);
      return;
    default:
      break;
    }
  }
finished:
  return;
}
