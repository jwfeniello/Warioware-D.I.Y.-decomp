/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gti2SendAppReliable main_0206e100_usa_typed
#define gti2SendReject main_0206e358_usa_typed
#define gti2ConnectionCommunicationError main_0206cad4_usa_typed
#define gti2SendServerChallenge main_0206e1dc_usa_typed
#define gti2SendClientChallenge main_0206e174_usa_typed
#define gti2BufferWriteData target_0206b974
#define gti2BeginReliableMessage target_0206dfc4
#define gti2EndReliableMessage target_0206e0b8
#define gti2ConnectionError target_0206ca40
/* NAMES END */
typedef unsigned int u32;

extern int gti2ConnectionError();
extern int gti2BeginReliableMessage();
extern int gti2EndReliableMessage();
extern void gti2BufferWriteData();

int  gti2SendAppReliable(void *a1, int a2, int a3)
{
  int v7; 

  if ( gti2BeginReliableMessage(a1, 0, a3 + 7, &v7) == 0 )
    return 0;
  if ( v7 != 0 )
    return 1;
  gti2BufferWriteData((char *)a1 + 80, (int *)a2, a3);
  return gti2EndReliableMessage(a1) != 0;
}

int  gti2SendReject(void *a1, int *a2, int a3)
{
  int v7; 

  if ( gti2BeginReliableMessage(a1, 5u, a3 + 7 + *(u32 *)(*((u32 *)a1 + 2) + 68), &v7) == 0 )
    return 0;
  if ( v7 != 0 )
    return 1;
  gti2BufferWriteData((char *)a1 + 80, a2, a3);
  return gti2EndReliableMessage(a1) != 0;
}

void  gti2ConnectionCommunicationError(void *a1)
{
  gti2ConnectionError(a1, 7, 2);
}

int  gti2SendServerChallenge(void *a1, int *a2, int *a3)
{
  int v7; 

  if ( gti2BeginReliableMessage(a1, 2u, *(u32 *)(*((u32 *)a1 + 2) + 68) + 71, &v7) == 0 )
    return 0;
  if ( v7 != 0 )
    return 1;
  gti2BufferWriteData((char *)a1 + 80, a2, 32);
  gti2BufferWriteData((char *)a1 + 80, a3, 32);
  if ( gti2EndReliableMessage(a1) == 0 )
    return 0;
  *((u32 *)a1 + 35) = *((u32 *)a1 + 34);
  return 1;
}

int  gti2SendClientChallenge(void *a1, int a2)
{
  int v5; 

  if ( gti2BeginReliableMessage(a1, 1u, *(u32 *)(*((u32 *)a1 + 2) + 68) + 39, &v5) == 0 )
    return 0;
  if ( v5 != 0 )
    return 1;
  gti2BufferWriteData((char *)a1 + 80, (int *)a2, 32);
  return gti2EndReliableMessage(a1) != 0;
}

