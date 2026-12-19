/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FIFOAddRear main_02072ce4_usa_body
#define FIFOGetFirst main_02072d18_usa_body
#define FIFOClear main_02072db8_usa
#define ParseSingleICMPReply main_02073338_usa_call
#define TimeoutOldQueries main_020734d4_usa_call
#define SBQueryEngineAddQueryKey main_02073604_usa_body
#define SBServerFree main_020736fc_usa_call
#define SBServerGetPublicInetAddress main_020738a0_usa_call
#define SBServerGetPublicQueryPort main_020738a8_usa_body
#define SBServerGetPublicQueryPortNBO main_020738cc_usa_call
#define SBServerGetPrivateInetAddress main_020738ec_usa
#define SBServerGetPrivateQueryPort main_020738f4_usa_body
#define SBServerSetNext main_02073918_usa
#define SBServerGetNext main_02073920_usa
#define KeyValFree main_02073f18_usa_call
#define SBServerGetPing main_02073f70_usa
#define SBServerSetFlags main_02074024_usa
#define SBServerSetPrivateAddr main_0207402c_usa
#define SBServerSetICMPIP main_02074038_usa
#define SBServerSetState main_02074040_usa
#define SBServerGetState main_02074048_usa
#define ServerBrowserFree main_0207406c_usa_call
#define ServerBrowserLimitUpdateA main_020741c0_usa_call
#define ServerBrowserThink main_02074294_usa_call
#define gsifree target_0205122c
#define SBReleaseStr target_0207458c
#define TableFree target_0204fc98
#define current_time target_02050664
#define SBEngineCleanup target_020730b0
#define ServerBrowserBeginUpdate2 target_02074090
#define SBServerListCleanup target_02074e7c
#define SBListThink target_0207648c
#define SBQueryEngineThink target_020735a4
/* NAMES END */
/* GameSpy serverbrowsing: queues of the query engine, the fields of a
 * server, and the calls of the server browser. */
#include "wwdiy/net_stack.h"

/* The build resolves calls by address, so a call to a function of this very
 * file goes through these names. */
#define CallFIFOGetFirst target_02072d18

extern int TableFree();
extern u32 current_time();
extern int gsifree();
extern int SBEngineCleanup();
extern int ServerBrowserBeginUpdate2();
extern int SBReleaseStr();
extern int SBServerListCleanup();
extern int SBListThink();
extern int SBQueryEngineThink();
extern int CallFIFOGetFirst();

/* Appends a server to a queue. */
SBServerFifo *FIFOAddRear(SBServerFifo *fifo, SBServer *server)
{
  SBServer *last;

  last = fifo->last;
  if ( last != 0 )
    last->next = server;
  fifo->last = server;
  server->next = 0;
  if ( fifo->first == 0 )
    fifo->first = server;
  ++fifo->count;
  return fifo;
}

/* Takes the first server out of a queue; NULL when it is empty. */
SBServer *FIFOGetFirst(SBServerFifo *fifo)
{
  SBServer *server;
  SBServer *next;

  server = fifo->first;
  if ( fifo->first != 0 )
  {
    next = server->next;
    fifo->first = next;
    if ( next == 0 )
      fifo->last = 0;
    --fifo->count;
  }
  return server;
}

/* Empties a queue. */
void FIFOClear(SBServerFifo *fifo)
{
    fifo->last = 0;
    fifo->first = 0;
    fifo->count = 0;
}

/* Ping replies are not used on the DS. */
u32 ParseSingleICMPReply(void)
{
    return 1u;
}

/* Gives up on the servers that have not answered for 2.5 seconds. The state
 * bits go to the flags byte: this is how retail does it, probably a slip. */
unsigned int TimeoutOldQueries(SBQueryEngine *engine)
{
  unsigned int result;
  SBServer *server;
  unsigned int now;
  int ping;

  result = current_time(engine);
  server = engine->queryList.first;
  now = result;
  if ( server != 0 )
  {
    ping = SB_QUERY_TIMEOUT_MS;
    do
    {
      result = server->updateTime + SB_QUERY_TIMEOUT_MS;
      if ( now <= result )
        break;
      server->flags |= SB_STATE_QUERY_FAILED;
      engine->queryList.first->updateTime = ping;
      engine->queryList.first->flags &= (u8)~(SB_STATE_PENDING_BASIC_QUERY | SB_STATE_PENDING_FULL_QUERY |
                                              SB_STATE_PENDING_ICMP_QUERY);
      engine->callback(engine, SB_ENGINE_UPDATE_FAILED, engine->queryList.first, engine->instance);
      result = (unsigned int)CallFIFOGetFirst(&engine->queryList);
      server = engine->queryList.first;
    }
    while ( server != 0 );
  }
  return result;
}

/* Adds one of the registered keys to those asked of every server, 20 at
 * most. (The return value is what the register happens to hold.) */
int SBQueryEngineAddQueryKey(SBQueryEngine *engine, char keyId)
{
  int count;

  count = engine->serverKeyCount;
  if ( count < SB_MAX_QUERY_KEYS )
  {
    engine->serverKeyCount = count + 1;
    engine = (SBQueryEngine *)((u8 *)engine + count);
    engine->serverKeys[0] = keyId;
  }
  return (int)engine;
}

/* Frees the server an entry of the server array points at. */
int SBServerFree(SBServer **entry)
{
  SBServer *server;

  server = *entry;
  TableFree((*entry)->keyValues);
  server->keyValues = 0;
  return gsifree(server);
}

/* Field access; the "NBO" port stays in network byte order. */
u32 SBServerGetPublicInetAddress(SBServer *server)
{
    return server->publicIp;
}

u32 SBServerGetPublicQueryPort(SBServer *server)
{
    u32 port = server->publicPort;
    return (u16)((((s32)port >> 8) & 0xffu) | ((port << 8) & 0xff00u));
}

u32 SBServerGetPublicQueryPortNBO(SBServer *server)
{
    return server->publicPort;
}

u32 SBServerGetPrivateInetAddress(SBServer *server)
{
    return server->privateIp;
}

u32 SBServerGetPrivateQueryPort(SBServer *server)
{
    u32 port = server->privatePort;
    return (u16)((((s32)port >> 8) & 0xffu) | ((port << 8) & 0xff00u));
}

void SBServerSetNext(SBServer *server, SBServer *next)
{
    server->next = next;
}

SBServer *SBServerGetNext(SBServer *server)
{
    return server->next;
}

/* Frees a key and its value; both are shared strings. */
int KeyValFree(SBKeyValuePair *pair)
{
  SBReleaseStr(0, pair->key);
  return SBReleaseStr(0, pair->value);
}

/* Milliseconds the server took to answer. */
u32 SBServerGetPing(SBServer *server)
{
    return server->updateTime;
}

void SBServerSetFlags(SBServer *server, u32 flags)
{
    server->flags = flags;
}

void SBServerSetPrivateAddr(SBServer *server, u32 ip, u32 port)
{
    server->privateIp = ip;
    server->privatePort = port;
}

void SBServerSetICMPIP(SBServer *server, u32 ip)
{
    server->icmpIp = ip;
}

void SBServerSetState(SBServer *server, u32 state)
{
    server->state = state;
}

u32 SBServerGetState(SBServer *server)
{
    return server->state;
}

/* Ends and frees a server browser. */
int ServerBrowserFree(SBServerBrowser *browser)
{
  SBServerListCleanup(&browser->list);
  SBEngineCleanup(&browser->engine);
  return gsifree(browser);
}

/* Asks the master server for at most `maxServers` games that match `filter`,
 * with the given basic keys. */
int ServerBrowserLimitUpdateA(SBServerBrowser *browser, int async, int disconnectOnComplete, u8 *basicFields,
                         int basicFieldCount, char *filter, int maxServers)
{
  return ServerBrowserBeginUpdate2(browser, async, disconnectOnComplete, basicFields, basicFieldCount, filter,
                                   SB_OPTION_LIMIT_RESULT_COUNT, maxServers);
}

/* Per-frame work of a server browser. */
int ServerBrowserThink(SBServerBrowser *browser)
{
  SBQueryEngineThink(&browser->engine);
  return SBListThink(&browser->list);
}
