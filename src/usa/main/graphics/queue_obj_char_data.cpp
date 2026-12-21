#include "wwdiy/widget.h"
typedef unsigned char u8;
extern "C" {
void *LoadFile(const char *, int), *AllocWithFlags(unsigned, int);
void FreeHeapLocked(void *), MI_UncompressLZ8(const void *, void *),
    MIi_CpuCopyFast(const void *, void *, unsigned),
    NNS_G2dGetUnpackedCharacterData(void *, CharFileData **), CopyOamUpload(OamUpload *, const OamUpload *);
}

/* LoadSceneResourceFile for character data already in memory: unpacks
 * it (LZ) or copies it (its size is the file header's third word) into a
 * new block, which the queue frees after the upload. */
extern "C" void QueueObjCharData(OamSystem *system, int target, const unsigned *source,
                                        int offset, u8 compressed) {
  void *file;
  if (compressed) {
    file = AllocWithFlags(*source >> 8, 0);
    MI_UncompressLZ8(source, file);
  } else {
    unsigned size = source[2];
    file = AllocWithFlags(size, 0);
    MIi_CpuCopyFast(source, file, size);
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
