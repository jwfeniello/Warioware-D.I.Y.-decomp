/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sakeiSearchForRecordsFreeData main_02077d74_usa_typed
#define sakeiGetMyRecordsFreeData main_02077e4c_usa_typed
#define sakeiGetSpecificRecordsFreeData main_02077f54_usa_typed
#define sakeSetGame main_02076540_usa_typed
#define sakeiFreeOutputRecords target_02077b48
#define strcpy target_020ab428
/* NAMES END */
/* GameSpy sake: freeing the records a request returned, and the game's
 * identity. */
#include "wwdiy/net_stack.h"

extern void sakeiFreeOutputRecords();
extern void strcpy();

/* Frees the output of each kind of request that returns records. */
void sakeiSearchForRecordsFreeData(SakeRequest *request)
{
  SakeRecordsOutput *output;
  SakeSearchForRecordsInput *input;

  output = (SakeRecordsOutput *)request->output;
  input = (SakeSearchForRecordsInput *)request->input;
  if ( output != 0 )
    sakeiFreeOutputRecords(input->fieldCount, output->recordCount, output->records);
}

void sakeiGetMyRecordsFreeData(SakeRequest *request)
{
  SakeRecordsOutput *output;
  SakeGetMyRecordsInput *input;

  output = (SakeRecordsOutput *)request->output;
  input = (SakeGetMyRecordsInput *)request->input;
  if ( output != 0 )
    sakeiFreeOutputRecords(input->fieldCount, output->recordCount, output->records);
}

void sakeiGetSpecificRecordsFreeData(SakeRequest *request)
{
  SakeRecordsOutput *output;
  SakeGetSpecificRecordsInput *input;

  output = (SakeRecordsOutput *)request->output;
  input = (SakeGetSpecificRecordsInput *)request->input;
  if ( output != 0 )
    sakeiFreeOutputRecords(input->fieldCount, output->recordCount, output->records);
}

/* Tells sake which game this is; needed before any request. */
void sakeSetGame(SakeState *sake, char *gameName, int gameId, char *secretKey)
{
  strcpy(sake->gameName, gameName);
  strcpy(sake->secretKey, secretKey);
  sake->gameId = gameId;
  sake->isGameAuthenticated = 1;
}
