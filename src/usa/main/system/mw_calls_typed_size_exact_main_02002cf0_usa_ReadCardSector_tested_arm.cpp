/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadCardSector main_02002cf0_usa_ReadCardSector
#define WriteCardCommand target_02002c8c
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* DMA control: enabled, started by the card, 32-bit units, fixed source,
 * one word a request. */
#define DMA_FROM_CARD 0xAF000001u
extern "C" int WriteCardCommand(u32, u32);
#pragma always_inline on

/* Reads the 128 words of a sector from the card data port into `dst`, by
 * the alignment of `dst`. */
static inline void ReadBytes(u8 *dst) {
  for (int i = 0; i < CARD_PAGE_WORDS; ++i) {
    while (!(CARD_CONTROL & CARD_CONTROL_READY)) {
    }
    u32 word = CARD_DATA;
    dst[0] = word;
    dst[1] = word >> 8;
    dst[2] = word >> 16;
    dst[3] = word >> 24;
    dst += 4;
  }
}

/* The same when `dst` is even. */
static inline void ReadHalves(u16 *dst) {
  for (int i = 0; i < CARD_PAGE_WORDS; ++i) {
    while (!(CARD_CONTROL & CARD_CONTROL_READY)) {
    }
    u32 word = CARD_DATA;
    *dst++ = word;
    *dst++ = word >> 16;
  }
}

/* The same when `dst` is on a word boundary. */
static inline void ReadWords(u32 *dst) {
  for (int i = 0; i < CARD_PAGE_WORDS; ++i) {
    while (!(CARD_CONTROL & CARD_CONTROL_READY)) {
    }
    *dst++ = CARD_DATA;
  }
}

/* Reads the 512-byte sector that holds card address `address` into `dst`
 * with command 0xB7, by the CPU (`channel` -1) or by DMA channel
 * `channel`. `flags` are or-ed into the card control word
 * (CardNandState.commandFlags). Returns 0 when the command cannot be
 * sent, else 1. */
extern "C" int ReadCardSector(unsigned address, u8 *dst, int channel, unsigned flags) {
  u32 sector = address >> 9;
  if (channel == -1) {
    if (!WriteCardCommand(sector << 1 | CARD_CMD_READ_DATA, 0))
      return 0;
    CARD_CONTROL = flags | CARD_CONTROL_START_READ;
    if ((unsigned)dst & 1)
      ReadBytes(dst);
    else if ((unsigned)dst & 2)
      ReadHalves((u16 *)dst);
    else
      ReadWords((u32 *)dst);
    while (CARD_CONTROL & CARD_CONTROL_BUSY) {
    }
  } else {
    DmaRegisters *dma = DMA_REGISTERS + channel;
    dma->control = 0;
    dma->source = CARD_DATA_ADDRESS;
    dma->destination = (unsigned)dst;
    dma->control = DMA_FROM_CARD;
    if (!WriteCardCommand(sector << 1 | CARD_CMD_READ_DATA, 0))
      return 0;
    CARD_CONTROL = flags | CARD_CONTROL_START_READ_DMA;
    while (CARD_CONTROL & CARD_CONTROL_BUSY) {
    }
    dma->control = 0;
  }
  return 1;
}
