/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitCenterTransferConfig ov005_021e0bbc_usa_InitializeUoreSettings
#define AllocateSceneMemory target_02027ae0
#define FreeSceneMemory target_02027b5c
#define InitCenterTransferConfig_data_020b7b48 target_020b7b48
#define InitCenterTransferConfig_data_020b7b4c target_020b7b4c
#define InitCenterTransferConfig_data_020b7b50 target_020b7b50
#define InitCenterTransferConfig_data_020b7b54 target_020b7b54
#define InitCenterTransferConfig_data_020b7b58 target_020b7b58
#define SetTransferConfigName target_02020c24
/* NAMES END */
#include "wwdiy/transfer_worker.h"
typedef int (*HeapCallback)(int);
#define CENTER_GAME_CODE 0x554f5245 /* "UORE", the game's code */
extern "C" {
int AllocateSceneMemory(int), FreeSceneMemory(int);
extern const int InitCenterTransferConfig_data_020b7b48, InitCenterTransferConfig_data_020b7b4c, InitCenterTransferConfig_data_020b7b50, InitCenterTransferConfig_data_020b7b54, InitCenterTransferConfig_data_020b7b58;
void SetTransferConfigName(TransferConfig *config, int name);
}

/* The Center's settings for the Nintendo Wi-Fi Connection worker: 50
 * friends, the game's code and keys. The sizes and the field names come
 * from TransferConfig. */
extern "C" void InitCenterTransferConfig(TransferConfig *config) {
  *(HeapCallback *)&config->unknown0 = AllocateSceneMemory;
  *(HeapCallback *)&config->unknown4 = FreeSceneMemory;
  config->threadPriority = 19;
  config->mode = TRANSFER_MODE_LOGIN;
  config->friendCapacity = 50;
  config->gameCode = CENTER_GAME_CODE;
  config->productId = 0x2c68;
  config->gameName = (const void *)InitCenterTransferConfig_data_020b7b48;
  config->secretKey = (const void *)InitCenterTransferConfig_data_020b7b4c;
  SetTransferConfigName(config, InitCenterTransferConfig_data_020b7b50);
  config->dmaNo = 1;
  config->sslPriority = 20;
  config->ndGameCode = (char *)InitCenterTransferConfig_data_020b7b54;
  config->ndPassword = (char *)InitCenterTransferConfig_data_020b7b58;
  config->unknown68 = 0x802;
  config->unknown6C = 0;
}
