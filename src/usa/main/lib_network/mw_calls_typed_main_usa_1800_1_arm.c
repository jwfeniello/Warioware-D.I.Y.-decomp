/* SSL: end of a connection; NNS_G2d: setting up a font. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CPSi_SslShutdown main_02082b30_usa_typed
#define NNS_G2dFontInitUTF16 main_02089ff4_usa_typed
#define NNSi_G2dSplitCharUTF16 target_0208bdbc
#define NNSi_G2dGetUnpackedFont target_0208bb2c
#define CPSi_TcpWrite2Raw target_0207e57c
#define make_ciphertext target_020817bc
/* NAMES END */
#include "wwdiy/net_stack.h"

extern int NNSi_G2dGetUnpackedFont();
extern unsigned int CPSi_TcpWrite2Raw();
extern unsigned int make_ciphertext();
extern int NNSi_G2dSplitCharUTF16();

/* Tells the other side that no more data comes (the warning "close notify")
 * if the connection was up. */
void CPSi_SslShutdown(CpsSocket *socket)
{
  SslConnection *connection;
  unsigned int length;
  unsigned char record[28];

  connection = socket->ssl;
  if ( connection->state == SSL_STATE_CONNECTED )
  {
    record[0] = SSL_RECORD_ALERT;
    record[1] = 3;
    record[2] = 0;
    record[3] = 0;
    record[4] = 2;
    record[5] = 1;
    record[6] = 0;
    length = make_ciphertext(connection, record);
    CPSi_TcpWrite2Raw((int)record, length, 0, 0, socket);
  }
  connection->state = SSL_STATE_START;
}

/* A font and the function that takes the next character from a string. */
typedef struct Font
{
  void *resource;
  int (*nextCharacter)();
} Font;

/* Sets up a font from its file, for strings of 16-bit characters. Returns the
 * function that reads them, left over in the register. */
int NNS_G2dFontInitUTF16(Font *font, void *file)
{
  NNSi_G2dGetUnpackedFont(file, &font->resource);
  font->nextCharacter = NNSi_G2dSplitCharUTF16;
  return (int)NNSi_G2dSplitCharUTF16;
}
