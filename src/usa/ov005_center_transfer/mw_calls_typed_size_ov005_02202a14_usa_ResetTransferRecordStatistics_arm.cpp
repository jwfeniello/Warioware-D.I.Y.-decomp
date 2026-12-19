/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StampReceivedCreation ov005_02202a14_usa_ResetTransferRecordStatistics
#define GetReceiveBuffer target_02202904
#define GetLatestDate target_0202d3c4
#define SetCreationHeaderChecksum target_0202d8dc
#define SetCreationBodyChecksum target_0202d914
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
CreationHeader *GetReceiveBuffer(CenterScene *, int kind, int);
int GetLatestDate();
void SetCreationHeaderChecksum(CreationHeader *), SetCreationBodyChecksum(CreationHeader *);
}
#define MAX_COPIES 999

/* Makes a received creation this save's: one more copy passed on, the day it
 * came, no sales or scores yet, and new checksums. */
extern "C" void StampReceivedCreation(CenterScene *scene, int kind) {
  CreationHeader *creation = GetReceiveBuffer(scene, kind, 0);
  if (creation->copies < MAX_COPIES)
    ++creation->copies;
  for (int i = 0; i < 3; i++)
    creation->unusedBestScores[i] = 0;
  creation->addedDay = GetLatestDate();
  for (int i = 0; i < 12; i++)
    creation->weeklySales[i] = 0;
  SetCreationHeaderChecksum(creation);
  SetCreationBodyChecksum(creation);
}
