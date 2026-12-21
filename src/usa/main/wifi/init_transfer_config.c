#include "wwdiy/transfer_calls.h"

void MemClear(void *memory, unsigned size);

#define gEmptyString gTransferEmptyString
#define gEmptyWideString gTransferEmptyName
extern const char gEmptyString[];
extern const unsigned short gEmptyWideString[];

/* The default settings of the worker; the Center fills in its own memory
 * functions, ids and keys. */
TransferConfig *InitTransferConfig(TransferConfig *config)
{
  config->allocate = 0;
  config->release = 0;
  config->threadPriority = 16;
  config->mode = TRANSFER_MODE_LOGIN;
  config->friendCapacity = 0;
  config->friendDataSize = 0;
  config->gameCode = 0;
  config->productId = 0;
  config->gameName = gEmptyString;
  config->secretKey = gEmptyString;
  MemClear(&config->name, sizeof(config->name));
  config->dmaNo = 3;
  config->sslPriority = 20;
  config->ndGameCode = 0;
  config->ndPassword = 0;
  config->storageGameId = 0;
  config->unknown6C = 0;
  SetTransferConfigName(config, gEmptyWideString);
  return config;
}
