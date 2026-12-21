#include "wwdiy/widget.h"
typedef unsigned char u8;
extern "C" {
void *LoadFile(const char *, int), *AllocWithFlags(unsigned, int);
void FreeHeapLocked(void *), MI_UncompressLZ8(const void *, void *),
    MIi_CpuCopyFast(const void *, void *, unsigned),
    NNS_G2dGetUnpackedCharacterData(void *, CharFileData **), CopyOamUpload(OamUpload *, const OamUpload *);
}

/* Loads an NCGR file (LZ-compressed when `compressed` is set) and queues
 * it for OBJ VRAM at byte `offset` of each engine in `target`; the upload
 * runs after the next VBlank (ApplyOamAndFlushImageUploads), which also
 * frees the file. A full queue (OAM_MAX_UPLOADS) drops the request and
 * keeps the file. */
extern "C" void QueueObjCharFile(OamSystem *system, int target, const char *path,
                                      int offset, u8 compressed) {
  void *file = LoadFile(path, 0);
  if (compressed) {
    void *unpacked = AllocWithFlags(*(unsigned *)file >> 8, 0);
    MI_UncompressLZ8(file, unpacked);
    if (file)
      FreeHeapLocked(file);
    file = unpacked;
  }
  CharFileData *data = 0;
  NNS_G2dGetUnpackedCharacterData(file, &data);
  if (system->uploadCount < OAM_MAX_UPLOADS) {
    OamUpload upload;
    upload.target = target;
    upload.offset = offset;
    upload.file = file;
    upload.data = data;
    CopyOamUpload(&system->uploads[system->uploadCount++], &upload);
  }
}
