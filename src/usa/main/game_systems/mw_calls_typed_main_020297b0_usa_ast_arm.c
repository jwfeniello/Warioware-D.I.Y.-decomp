/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CollectUnlockedItems main_020297b0_usa_ast
#define AddCollectedItem target_0202a6d0
#define CountObtainedItems target_02029f0c
#define CountObtainedRowItems target_02029f40
/* NAMES END */
#include "wwdiy/save.h"

int AddCollectedItem(SaveRecord *save, int item, int ignoreLimit);
int CountObtainedItems(SaveRecord *save, int kind);
int CountObtainedRowItems(SaveRecord *save, int kind, int row);

/* The per-kind lifetime counters (SaveRecord.creationsShipped). */
#define games() (save->creationsShipped.words[SAVE_KIND_GAME])
#define comics() (save->creationsShipped.words[SAVE_KIND_COMIC])

/* Adds every collection item (1-60) whose condition holds, through
 * AddCollectedItem with the daily limit on: most need a number of games
 * (creationsShipped[0]), some a number of days played or comics, a few a
 * menu entry or a flag of the save. */
void CollectUnlockedItems(SaveRecord *save)
{
  if (save->stageState[1] != 0)
    AddCollectedItem(save, 59, 0);
  if (save->progressFlags[7] != 0)
    AddCollectedItem(save, 60, 0);
  if (save->gameMakerOpen != 0)
    AddCollectedItem(save, 1, 0);
  if (save->gameMakerOpen != 0)
    AddCollectedItem(save, 2, 0);
  if (save->gameMakerOpen != 0 && (save->dayCount >= 2))
    AddCollectedItem(save, 3, 0);
  if (games() >= 1)
    AddCollectedItem(save, 4, 0);
  if (games() >= 1)
    AddCollectedItem(save, 5, 0);
  if (games() >= 2)
    AddCollectedItem(save, 6, 0);
  if (games() >= 3)
    AddCollectedItem(save, 7, 0);
  if (games() >= 1)
    AddCollectedItem(save, 8, 0);
  if (games() >= 4)
    AddCollectedItem(save, 9, 0);
  if (games() >= 4)
    AddCollectedItem(save, 10, 0);
  if (save->gameMakerOpen != 0 && (save->dayCount >= 3))
    AddCollectedItem(save, 11, 0);
  if (games() >= 5)
    AddCollectedItem(save, 12, 0);
  if (save->lessonStepsDone[0][2] >= 9)
    AddCollectedItem(save, 13, 0);
  if (save->comicMakerOpen != 0)
    AddCollectedItem(save, 14, 0);
  if (CountObtainedRowItems(save, 1, 2) >= 2)
    AddCollectedItem(save, 15, 0);
  if (save->techniqueStatus[12] == 3)
    AddCollectedItem(save, 16, 0);
  if (save->gameMakerOpen != 0 && (save->dayCount >= 4))
    AddCollectedItem(save, 17, 0);
  if (games() >= 5)
    AddCollectedItem(save, 18, 0);
  if (save->techniqueStatus[19] == 3)
    AddCollectedItem(save, 19, 0);
  if (games() >= 6)
    AddCollectedItem(save, 20, 0);
  if (save->flags & SAVE_FLAG_COUNTER_REWARDS)
    AddCollectedItem(save, 21, 0);
  if (comics() >= 2)
    AddCollectedItem(save, 22, 0);
  if ((save->flags & SAVE_FLAG_COUNTER_REWARDS) && (games() >= 6))
    AddCollectedItem(save, 23, 0);
  if (games() >= 7)
    AddCollectedItem(save, 24, 0);
  if (games() >= 7)
    AddCollectedItem(save, 25, 0);
  if (save->gameMakerOpen != 0 && (save->dayCount >= 5))
    AddCollectedItem(save, 26, 0);
  if (games() >= 8)
    AddCollectedItem(save, 27, 0);
  if (games() >= 9)
    AddCollectedItem(save, 28, 0);
  if (games() >= 10)
    AddCollectedItem(save, 29, 0);
  if (games() >= 10)
    AddCollectedItem(save, 30, 0);
  if (games() >= 10)
    AddCollectedItem(save, 31, 0);
  if (games() >= 11)
    AddCollectedItem(save, 32, 0);
  if (games() >= 12)
    AddCollectedItem(save, 33, 0);
  if (comics() >= 4)
    AddCollectedItem(save, 34, 0);
  if ((save->flags & SAVE_FLAG_COUNTER_REWARDS) && (games() >= 12))
    AddCollectedItem(save, 35, 0);
  if (games() >= 13)
    AddCollectedItem(save, 36, 0);
  if (games() >= 13)
    AddCollectedItem(save, 37, 0);
  if (games() >= 14)
    AddCollectedItem(save, 38, 0);
  if (games() >= 15)
    AddCollectedItem(save, 39, 0);
  if (games() >= 15)
    AddCollectedItem(save, 40, 0);
  if (games() >= 16)
    AddCollectedItem(save, 41, 0);
  if (games() >= 17)
    AddCollectedItem(save, 42, 0);
  if (games() >= 18)
    AddCollectedItem(save, 43, 0);
  if (games() >= 19)
    AddCollectedItem(save, 44, 0);
  if (games() >= 20)
    AddCollectedItem(save, 45, 0);
  if (comics() >= 10)
    AddCollectedItem(save, 46, 0);
  if (games() >= 21)
    AddCollectedItem(save, 47, 0);
  if ((save->flags & SAVE_FLAG_COUNTER_REWARDS) && (games() >= 22))
    AddCollectedItem(save, 48, 0);
  if (CountObtainedItems(save, 0) >= 90)
    AddCollectedItem(save, 49, 0);
  if (games() >= 23)
    AddCollectedItem(save, 50, 0);
  if (games() >= 24)
    AddCollectedItem(save, 51, 0);
  if ((save->dayCount >= 6) && (games() >= 25))
    AddCollectedItem(save, 52, 0);
  if (CountObtainedItems(save, 1) >= 30)
    AddCollectedItem(save, 53, 0);
  if (games() >= 27)
    AddCollectedItem(save, 54, 0);
  if ((save->dayCount >= 6) && (save->recordMakerOpen != 0))
    AddCollectedItem(save, 55, 0);
  if (games() >= 30)
    AddCollectedItem(save, 56, 0);
  if ((save->flags & SAVE_FLAG_COUNTER_REWARDS) && (games() >= 35))
    AddCollectedItem(save, 57, 0);
  if (games() < 40)
    return;
  AddCollectedItem(save, 58, 0);
}

