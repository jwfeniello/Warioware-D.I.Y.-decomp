/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteCardPages main_02002efc_usa_WriteCardPages
#define WriteCardCommand target_02002c8c
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* DMA control: enabled, started by the card, 32-bit units, fixed
 * destination, one word a request. */
#define DMA_TO_CARD 0xAE400001u
#define PAGE_PARTS 4               /* 512-byte parts of a 2 KB page */
extern "C" int WriteCardCommand(u32, u32);

/* Sends the 2 KB at `src` to the card for the page at `address` (command
 * 0x81, the address in 256-byte units, 8-aligned), as four 512-byte
 * parts, by the CPU (`channel` -1) or by DMA channel `channel`. Returns 0
 * when a command cannot be sent, else 1. */
extern "C" int WriteCardPages(unsigned address, const u32 *src, int channel, unsigned flags) {
  DmaRegisters *dma;
  u16 page;
  if (channel == -1) {
    for (page = 0; page < PAGE_PARTS; ++page) {
      if (!WriteCardCommand(CARD_CMD_PROGRAM_PAGE | ((address >> 8) & 0xfffff8), 0))
        return 0;
      CARD_CONTROL = flags | CARD_CONTROL_START_WRITE;
      for (u16 i = 0; i < CARD_PAGE_WORDS; ++i) {
        while (!(CARD_CONTROL & CARD_CONTROL_READY)) {
        }
        CARD_DATA = *src++;
      }
      while (CARD_CONTROL & CARD_CONTROL_BUSY) {
      }
    }
  } else {
    page = 0;
    dma = DMA_REGISTERS + channel;
    for (; page < PAGE_PARTS; ++page) {
      dma->control = 0;
      dma->source = (unsigned)(src + page * CARD_PAGE_WORDS);
      dma->destination = CARD_DATA_ADDRESS;
      dma->control = DMA_TO_CARD;
      if (!WriteCardCommand(CARD_CMD_PROGRAM_PAGE | ((address >> 8) & 0xfffff8), 0))
        return 0;
      CARD_CONTROL = flags | CARD_CONTROL_START_WRITE;
      while (CARD_CONTROL & CARD_CONTROL_BUSY) {
      }
    }
    dma->control = 0;
  }
  return 1;
}
