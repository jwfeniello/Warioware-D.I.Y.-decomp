/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetNextLessonFile main_0204d1ec_usa_typed_bounded
#define gTutorialScript target_021cc990
/* NAMES END */
#include "wwdiy/event_script.h"

extern EventScriptState gTutorialScript;

/* The script file of the lesson after the one that runs, -1 when it was the
 * last of its series: the game lessons are files 0-5 (TutG1_1-6), 6-13
 * (TutG2_1-8) and 14-21 (TutG3_1-8). SetEventNextLesson gets it. */
int GetNextLessonFile()
{
  int next;

  switch (gTutorialScript.file) {
  case 0:
    next = 1;
    break;
  case 1:
    next = 2;
    break;
  case 2:
    next = 3;
    break;
  case 3:
    next = 4;
    break;
  case 4:
    next = 5;
    break;
  case 6:
    next = 7;
    break;
  case 7:
    next = 8;
    break;
  case 8:
    next = 9;
    break;
  case 9:
    next = 10;
    break;
  case 10:
    next = 11;
    break;
  case 11:
    next = 12;
    break;
  case 12:
    next = 13;
    break;
  case 14:
    next = 15;
    break;
  case 15:
    next = 16;
    break;
  case 16:
    next = 17;
    break;
  case 17:
    next = 18;
    break;
  case 18:
    next = 19;
    break;
  case 19:
    next = 20;
    break;
  case 20:
    next = 21;
    break;
  default:
    next = -1;
    break;
  }
  return next;
}
