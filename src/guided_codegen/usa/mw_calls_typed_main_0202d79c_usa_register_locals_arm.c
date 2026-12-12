/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadAndValidateSaveRecord main_0202d79c_usa_register_locals
#define MemFill32 target_02095568
#define FreeHeapLocked target_0200274c
#define ComputeRecordChecksum target_0202d8dc
#define ComputeSaveRecordChecksum target_0202d914
#define RebuildObjectOrder target_0202e804
#define InitBothTrackEntries target_020304f0
#define ClearAndInitTrackData target_02031ebc
#define MemCopy32 target_020955c4
#define RegisterGraphicsResourceData target_02095860
#define AllocWithFlags target_02002730
#define ValidateRecordChecksum target_0202d95c
#define CopySaveRecordWithChecksum target_0202d9d4
#define IsValidArchiveHeader target_0202da58
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset)                                  \
  (*(pointer_type)((u8 *)(base) + (offset)))

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
FreeHeapLocked();
ComputeRecordChecksum();
ComputeSaveRecordChecksum();
RebuildObjectOrder();
InitBothTrackEntries();
ClearAndInitTrackData();
MemFill32();
MemCopy32();
RegisterGraphicsResourceData();
s32 AllocWithFlags();
s32 ValidateRecordChecksum();
s32 CopySaveRecordWithChecksum();
s32 IsValidArchiveHeader();
void LoadAndValidateSaveRecord(void *buffer, s32 mode, s32 scratch) {
  register s32 workBuffer;
  register s32 packedSize;

  if ((ValidateRecordChecksum(buffer, scratch) == 0) ||
      (IsValidArchiveHeader(buffer) == 0)) {
    MemFill32(0, buffer, 0x100);
    return;
  }
  packedSize = VOL_FIELD(buffer, s32 *, 4);
  if (packedSize != 0) {
    workBuffer = scratch;
    if (scratch == 0) {
      workBuffer = AllocWithFlags(packedSize - 0x100, 0);
    }
    MemCopy32(buffer + 0x100, workBuffer, packedSize - 0x100);
    RegisterGraphicsResourceData(workBuffer, buffer + 0x100);
    if (scratch == 0) {
      FreeHeapLocked(workBuffer);
    }
    VOL_FIELD(buffer, s32 *, 4) = 0;
  }
  if (CopySaveRecordWithChecksum(buffer, scratch) == 0) {
    switch (mode) {
    case 0:
      MemFill32(0, buffer, 0x10000);
      InitBothTrackEntries(buffer);
      return;
    case 1:
      ClearAndInitTrackData(buffer);
      return;
    case 2:
      MemFill32(0, buffer, 0x3800);
      return;
    }
  } else {
    switch (mode) {
    case 2:
    case 1:
      goto finished;
    case 0:
      RebuildObjectOrder(buffer);
      ComputeRecordChecksum(buffer);
      ComputeSaveRecordChecksum(buffer);
      return;
    default:
      break;
    }
  }
finished:
  return;
}
