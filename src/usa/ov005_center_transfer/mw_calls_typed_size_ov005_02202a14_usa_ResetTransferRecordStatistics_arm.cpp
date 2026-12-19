/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StampReceivedCreation ov005_02202a14_usa_ResetTransferRecordStatistics
#define GetTransferBuffer_02202904 target_02202904
#define GetLatestDate target_0202d3c4
#define SetCreationHeaderChecksum target_0202d8dc
#define SetCreationBodyChecksum target_0202d914
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
u8 *GetTransferBuffer_02202904(u8 *, int, int);
int GetLatestDate();
void SetCreationHeaderChecksum(u8 *), SetCreationBodyChecksum(u8 *);
}

extern "C" void StampReceivedCreation(u8 *s,
                                                                 int index) {
  u8 *r = GetTransferBuffer_02202904(s, index, 0);
  if (*(u16 *)(r + 0xd8) < 999)
    ++*(u16 *)(r + 0xd8);
  for (int i = 0; i < 3; i++)
    ((u16 *)(r + 0xc8))[i] = 0;
  *(u16 *)(r + 0xac) = GetLatestDate();
  for (int i = 0; i < 12; i++)
    ((u16 *)(r + 0xb0))[i] = 0;
  SetCreationHeaderChecksum(r);
  SetCreationBodyChecksum(r);
}
