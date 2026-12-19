/* SSL: sending data. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CPSi_SslWrite2 main_020829fc_usa_ast
#define MI_CpuCopy8 target_020956d8
#define gCpsFree target_021cdb84
#define make_ciphertext target_020817bc
#define gCpsAlloc target_021cdb58
#define CPSi_TcpWrite2Raw target_0207e57c
/* NAMES END */
#include "wwdiy/net_stack.h"

int MI_CpuCopy8();
extern int (*gCpsFree)(u8 *);
extern u32 make_ciphertext();
extern u8 *(*gCpsAlloc)(u32);
u32 CPSi_TcpWrite2Raw();

/* Space for the checksum after the data. */
#define SSL_MAC_SPACE 20

/* Sends two pieces of data as one stream, cut into records of 0xB4F bytes at
 * most. Returns the number of bytes sent: less than all if the memory or the
 * connection gives out. */
s32 CPSi_SslWrite2(u8 *data1, u32 length1, u8 *data2, s32 length2, CpsSocket *socket)
{
  SslConnection *connection;
  s32 sent;
  u8 *record;
  s32 rest;
  s32 size;
  s32 size1;
  u32 recordLength;
  u32 size2;

  connection = socket->ssl;
  rest = length1 + length2;
  sent = 0;
  do
  {
    if (rest > SSL_MAX_WRITE)
    {
      size = SSL_MAX_WRITE;
    }
    else
    {
      size = rest;
    }

    record = gCpsAlloc(size + SSL_HEADER_SIZE + SSL_MAC_SPACE);
    if (record == 0)
      break;
    if (length1 >= (u32)size)
    {
      size1 = size;
    }
    else
    {
      size1 = (s32)length1;
    }
    size2 = size - size1;
    MI_CpuCopy8(data1, record + SSL_HEADER_SIZE, (u32)size1);
    data1 = &data1[size1];
    length1 -= size1;
    MI_CpuCopy8(data2, &(record + SSL_HEADER_SIZE)[size1], size2);
    record[0] = SSL_RECORD_APPLICATION_DATA;
    record[1] = 3;
    record[2] = 0;
    record[3] = size >> 8;
    data2 = &data2[size2];
    record[4] = size;
    recordLength = make_ciphertext(connection, record);
    if (CPSi_TcpWrite2Raw(record, recordLength, 0, 0, socket) < recordLength)
    {
      size = 0;
    }
    gCpsFree(record);
    rest -= size;
    sent += size;
  } while ((rest != 0) && (size != 0));
  return sent;
}
