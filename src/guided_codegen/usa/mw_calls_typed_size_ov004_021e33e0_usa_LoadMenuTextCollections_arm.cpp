/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCompanyMessages ov004_021e33e0_usa_LoadMenuTextCollections
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define gTechniquePageCounts target_021ea6dc
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern u8 gMessageBank[];
extern const u8 gTechniquePageCounts[];     /* hint pages per technique */
u8 *GetMessageString(u8 *, int);
}

#define TEXT(array) ((u8 **)(array))
/* The message ranges of the tables (bank 8, MesgCompanyW.bmg). */
#define FIRST_JOB_NAME COMPANY_MESSAGE(0x21)
#define FIRST_JOB_DESCRIPTION COMPANY_MESSAGE(0x01)
#define JOB_MESSAGES 30            /* more than COMPANY_JOBS: see below */

/* Fills the scene's message tables from bank 8: lesson titles and
 * descriptions (alternate messages from 0x18A), the steps of the three
 * game lessons, the job names and descriptions, and per technique its
 * name, goal, problem, object label, hint pages (split by the page counts
 * at data_ov004_021ea6dc), game name and object name. The job loops write
 * JOB_MESSAGES entries into 16-entry tables, so entries 16-29 land in the
 * next table and are overwritten by the later loops. */
extern "C" void LoadCompanyMessages(CompanyScene *s) {
  int id, i;
  {
    for (id = COMPANY_MESSAGE(0x18A), i = 0; id <= COMPANY_MESSAGE(0x18E); id += 2, ++i) {
      TEXT(s->lessonDescriptions)[i] = GetMessageString(gMessageBank, id);
    }
  }
  {
    for (id = COMPANY_MESSAGE(0x18B), i = 0; id <= COMPANY_MESSAGE(0x18F); id += 2, ++i) {
      TEXT(s->lessonTitles)[i] = GetMessageString(gMessageBank, id);
    }
  }
  {
    for (id = COMPANY_MESSAGE(0x172), i = 0; id <= COMPANY_MESSAGE(0x177); id += 1, ++i) {
      TEXT(s->lesson0Steps)[i] = GetMessageString(gMessageBank, id);
    }
  }
  {
    for (id = COMPANY_MESSAGE(0x178), i = 0; id <= COMPANY_MESSAGE(0x17F); id += 1, ++i) {
      TEXT(s->lesson1Steps)[i] = GetMessageString(gMessageBank, id);
    }
  }
  {
    for (id = COMPANY_MESSAGE(0x180), i = 0; id <= COMPANY_MESSAGE(0x187); id += 1, ++i) {
      TEXT(s->lesson2Steps)[i] = GetMessageString(gMessageBank, id);
    }
  }
  {
    for (id = FIRST_JOB_NAME, i = 0; id <= FIRST_JOB_NAME + JOB_MESSAGES - 1; id += 1, ++i) {
      TEXT(s->jobNames)[i] = GetMessageString(gMessageBank, id);
    }
  }
  {
    for (id = FIRST_JOB_DESCRIPTION, i = 0; id <= FIRST_JOB_DESCRIPTION + JOB_MESSAGES - 1; id += 1, ++i) {
      TEXT(s->jobDescriptions)[i] = GetMessageString(gMessageBank, id);
    }
  }
  {
    for (id = COMPANY_MESSAGE(0x107), i = 0; id <= COMPANY_MESSAGE(0x126); id += 1, ++i) {
      TEXT(s->techniqueNames)[i] = GetMessageString(gMessageBank, id);
    }
  }
  {
    for (id = COMPANY_MESSAGE(0xE7), i = 0; id <= COMPANY_MESSAGE(0x106); id += 1, ++i) {
      TEXT(s->techniqueGoals)[i] = GetMessageString(gMessageBank, id);
    }
  }
  {
    for (id = COMPANY_MESSAGE(0x5F), i = 0; id <= COMPANY_MESSAGE(0x7E); id += 1, ++i) {
      TEXT(s->techniqueProblems)[i] = GetMessageString(gMessageBank, id);
    }
  }
  {
    for (id = COMPANY_MESSAGE(0x3F), i = 0; id <= COMPANY_MESSAGE(0x5E); id += 1, ++i) {
      TEXT(s->techniqueObjects)[i] = GetMessageString(gMessageBank, id);
    }
  }
  {
    i = 0;
    int technique = 0;
    for (id = COMPANY_MESSAGE(0x7F); id <= COMPANY_MESSAGE(0xE1); ++id) {
      ((u8 * (*)[COMPANY_HINT_PAGES])(s->techniqueHints))[technique][i] =
          GetMessageString(gMessageBank, id);
      ++i;
      if (i >= gTechniquePageCounts[technique]) {
        i = 0;
        ++technique;
      }
    }
  }
  {
    for (id = COMPANY_MESSAGE(0x147), i = 0; id <= COMPANY_MESSAGE(0x166); id += 1, ++i) {
      TEXT(s->gameNames)[i] = GetMessageString(gMessageBank, id);
    }
  }
  {
    for (id = COMPANY_MESSAGE(0x127), i = 0; id <= COMPANY_MESSAGE(0x146); id += 1, ++i) {
      TEXT(s->objectNames)[i] = GetMessageString(gMessageBank, id);
    }
  }
}
