// The game card, at the register level: the SDK's CARD library sends the
// card's own commands (B7 page read, B8 chip ID) through ROMCTRL and reads
// the data with the CPU or a card-timed DMA. Data comes from the ROM image.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ds.h"

extern u8 io_shadow[];
#define IO ((u32)(uintptr_t)io_shadow)
u8 *rom;
u32 rom_size;
const u32 card_chip_id = 0x00000fc2;

static u8 buffer[0x4000];
static u32 buffer_len, buffer_pos;
static int dma_channel = -1;
unsigned card_page_reads;  // page reads so far (frame pacing, timing logs)
// WWDIY_CARDTRACE=1 logs commands other than page reads, 2 everything.
static int card_trace(void) {
    static int t = -1;
    if (t < 0) { const char *e = getenv("WWDIY_CARDTRACE"); t = e ? (e[0] == '2' ? 2 : 1) : 0; }
    return t;
}

int card_load(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) return 0;
    fseek(f, 0, SEEK_END);
    rom_size = (u32)ftell(f);
    fseek(f, 0, SEEK_SET);
    rom = (u8 *)malloc(rom_size);
    if (fread(rom, 1, rom_size, f) != rom_size) { fclose(f); return 0; }
    fclose(f);
    return 1;
}

static void finish(void) {
    u32 ctrl = DS32(IO + 0x1a4) & ~0x80800000u;
    DS32(IO + 0x1a4) = ctrl;
    if (DS16(IO + 0x1a0) & 0x4000) io_raise_irq(1u << 19);
}

static void transfer_dma(void) {
    u32 base = IO + 0xb0 + dma_channel * 12;
    u32 dst = DS32(base + 4), cnt = DS32(base + 8);
    if (card_trace() == 2)
        port_log("card xfer dst %08x cnt %08x len %u first %08x cmd %02x", dst, cnt, buffer_len, *(u32 *)buffer, DS8(IO + 0x1a8));
    for (u32 i = 0; i + 4 <= buffer_len; i += 4) {
        DS32(dst) = *(u32 *)(buffer + i);
        if ((cnt >> 21 & 3) != 2) dst += 4;
    }
    buffer_pos = buffer_len;
    if (!(cnt & (1u << 25))) DS32(base + 8) = cnt & ~0x80000000u;
    if (cnt & (1u << 30)) io_raise_irq(0x100u << dma_channel);
    dma_channel = -1;
    finish();
}

// ---- the writable NAND area (where D.I.Y. keeps its save) ----
// Commands as in melonDS's retail NAND cart: B2 opens a 128 KB window on the
// save area, B7 then reads through it; 85 enables writing, 81 sends data (to
// a 2 KB page buffer), 82 commits the page, 84 discards it, 8B returns to
// ROM reads, D6 reads the status (bit 5 ready, bit 4 write enabled).
extern const char *port_rom_path;
static u32 nand_base, nand_window, nand_status = 0x20, nand_page, nand_fill;
static int nand_written;
static u8 nand_buffer[0x800];
static char save_path[512];
static u8 write_cmd[8];
static int writing;

void card_init_nand(void) {
    nand_base = (u32)*(u16 *)(rom + 0x96) << 17;
    if (!nand_base || nand_base >= rom_size) return;
    // WWDIY_SAVE names the save file instead; "-" runs without one (a
    // repeatable run: nothing is read, nothing written).
    const char *env = getenv("WWDIY_SAVE");
    if (env && !strcmp(env, "-")) return;
    if (env) snprintf(save_path, sizeof save_path, "%s", env);
    else {
        snprintf(save_path, sizeof save_path, "%s", port_rom_path);
        char *dot = strrchr(save_path, '.');
        strcpy(dot ? dot : save_path + strlen(save_path), ".sav");
    }
    FILE *f = fopen(save_path, "rb");
    if (f) {
        size_t n = fread(rom + nand_base, 1, rom_size - nand_base, f);
        fclose(f);
        fprintf(stderr, "save: %s (%u bytes)\n", save_path, (u32)n);
    }
}

// The save area for host-side tools (mio.c): its bytes as the game reads
// them, and a write-back of a changed range to the save file.
u8 *card_save_area(u32 *size) {
    if (!nand_base || nand_base >= rom_size) { *size = 0; return 0; }
    *size = rom_size - nand_base;
    return rom + nand_base;
}

int card_save_store(u32 offset, u32 len) {
    if (!nand_base || offset + len > rom_size - nand_base) return 0;
    if (!save_path[0]) return 1;  // WWDIY_SAVE=-: memory only
    FILE *f = fopen(save_path, "r+b");
    if (!f) f = fopen(save_path, "w+b");
    if (!f) return 0;
    fseek(f, 0, SEEK_END);
    long have = ftell(f);
    if (have < (long)offset) {
        fseek(f, have, SEEK_SET);
        fwrite(rom + nand_base + have, 1, (size_t)((long)offset - have), f);
    }
    fseek(f, (long)offset, SEEK_SET);
    size_t n = fwrite(rom + nand_base + offset, 1, len, f);
    fclose(f);
    return n == len;
}

static void nand_commit(void) {
    if (!nand_page || !nand_written || nand_page < nand_base || nand_page + 0x800 > rom_size) return;
    memcpy(rom + nand_page, nand_buffer, 0x800);
    if (!save_path[0]) return;
    FILE *f = fopen(save_path, "r+b");
    if (!f) f = fopen(save_path, "w+b");
    if (!f) return;
    // The save file mirrors the whole area from its start; extend it as needed.
    fseek(f, 0, SEEK_END);
    long have = ftell(f), need = (long)(nand_page - nand_base);
    if (have < need) {
        fseek(f, 0, SEEK_SET);
        fwrite(rom + nand_base, 1, (size_t)need, f);
    }
    fseek(f, need, SEEK_SET);
    fwrite(nand_buffer, 1, 0x800, f);
    fclose(f);
}

void card_control_write(void) {
    u32 ctrl = DS32(IO + 0x1a4);
    u8 cmd[8];
    for (int i = 0; i < 8; ++i) cmd[i] = DS8(IO + 0x1a8 + i);
    u32 blocks = ctrl >> 24 & 7;
    u32 addr = (u32)cmd[1] << 24 | cmd[2] << 16 | cmd[3] << 8 | cmd[4];
    buffer_len = blocks == 0 ? 0 : blocks == 7 ? 4 : 0x100u << blocks;
    buffer_pos = 0;
    writing = 0;
    if (card_trace() && (cmd[0] != 0xb7 || card_trace() == 2)) port_log("card cmd %02x %08x ctrl %08x window %08x status %02x", cmd[0], addr, ctrl, nand_window, nand_status);
    switch (cmd[0]) {
    case 0xb7:
        ++card_page_reads;
        if (nand_window) addr = nand_window + (addr & 0x1ffff);
        else if (addr < 0x8000) addr = 0x8000 + (addr & 0x1ff);
        for (u32 i = 0; i < buffer_len; ++i) buffer[i] = addr + i < rom_size ? rom[addr + i] : 0xff;
        break;
    case 0xb8:
        for (u32 i = 0; i < buffer_len; i += 4) memcpy(buffer + i, &card_chip_id, 4);
        break;
    case 0xb2:
        nand_window = (u32)cmd[1] << 24 | (u32)(cmd[2] & 0xfe) << 16;
        break;
    case 0x8b:
        nand_window = 0;
        break;
    case 0x85:
        if (nand_window) { nand_status |= 0x10; nand_written = 0; nand_page = 0; nand_fill = 0; }
        break;
    case 0x84:
        nand_page = 0; nand_written = 0; nand_fill = 0;
        break;
    case 0x82:
        nand_commit();
        nand_page = 0; nand_written = 0; nand_fill = 0;
        nand_status &= ~0x10u;
        break;
    case 0x81:  // data goes to the card: the CPU writes it to 0x04100010
        if ((nand_status & 0x10) && nand_window && !nand_page) nand_page = addr & ~0x7ffu;
        memcpy(write_cmd, cmd, 8);
        writing = 1;
        break;
    case 0xd6:
        for (u32 i = 0; i < buffer_len; ++i) buffer[i] = (u8)nand_status;
        break;
    default:
        memset(buffer, 0, buffer_len);
        break;
    }
    if (!buffer_len) { finish(); return; }
    DS32(IO + 0x1a4) = ctrl | 0x00800000u;  // data ready / room for data
    if (!writing && dma_channel >= 0) transfer_dma();
}

// A word the CPU sends to the card (command 81).
void card_write_data(u32 w) {
    if (!writing || buffer_pos + 4 > buffer_len) return;
    if (nand_page && nand_fill + 4 <= 0x800) { memcpy(nand_buffer + nand_fill, &w, 4); nand_fill += 4; nand_written = 1; }
    buffer_pos += 4;
    if (buffer_pos >= buffer_len) { writing = 0; finish(); }
}

void card_dma_start(int channel) {
    dma_channel = channel;
    if (card_trace() == 2)
        port_log("card dma %d dst %08x ctrl %08x pos %u len %u", channel, DS32(IO + 0xb0 + channel * 12 + 4), DS32(IO + 0x1a4), buffer_pos, buffer_len);
    if ((DS32(IO + 0x1a4) & 0x80000000u) && buffer_pos < buffer_len) transfer_dma();
}

u32 card_read_data(void) {
    if (writing) return 0;
    u32 w = 0;
    if (buffer_pos + 4 <= buffer_len) {
        memcpy(&w, buffer + buffer_pos, 4);
        buffer_pos += 4;
        if (buffer_pos >= buffer_len) finish();
    }
    return w;
}

// ---- CARDi_ReadCard (the SDK's CPU page read) ----
// The SDK polls ROMCTRL and reads the data port word by word: about 270 I/O
// faults per 512-byte page, several seconds for a microgame's data. This is
// the same loop on the emulated card directly (card_rom.c, NITRO SDK 2.0).
#define HLE_FN(name) hle_##name
enum { CARD_COMMON = 0x021d67c0, CC_SRC = 0x1c, CC_DST = 0x20, CC_LEN = 0x24 };  // cardi_common
enum { RS_CTRL = 4, RS_CACHE_PAGE = 8, RS_CACHE_BUF = 0x20 };                   // CARDRomStat

void HLE_FN(CARDi_ReadCard)(u32 p) {
    for (;;) {
        u32 src = DS32(CARD_COMMON + CC_SRC) & ~511u, dst;
        if (src != DS32(CARD_COMMON + CC_SRC) || (DS32(CARD_COMMON + CC_DST) & 3) || DS32(CARD_COMMON + CC_LEN) < 512) {
            dst = p + RS_CACHE_BUF;
            DS32(p + RS_CACHE_PAGE) = src;
        } else {
            dst = DS32(CARD_COMMON + CC_DST);
        }
        // CARDi_SetRomOp(0xB7000000 | src >> 8, src << 24), then start.
        u32 cmd1 = 0xb7000000u | src >> 8, cmd2 = src << 24;
        DS8(IO + 0x1a1) = 0xc0;
        for (int i = 0; i < 4; ++i) {
            DS8(IO + 0x1a8 + i) = (u8)(cmd1 >> (24 - 8 * i));
            DS8(IO + 0x1ac + i) = (u8)(cmd2 >> (24 - 8 * i));
        }
        DS32(IO + 0x1a4) = DS32(p + RS_CTRL);
        card_control_write();
        for (u32 pos = 0;;) {
            u32 ctrl = DS32(IO + 0x1a4);
            if (ctrl & 0x00800000u) {
                u32 data = card_read_data();
                if (pos < 512) { DS32(dst + pos) = data; pos += 4; }
            }
            if (!(ctrl & 0x80000000u)) break;
        }
        if (dst == DS32(CARD_COMMON + CC_DST)) {  // CARDi_OnReadPageDirect
            DS32(CARD_COMMON + CC_SRC) += 512;
            DS32(CARD_COMMON + CC_DST) += 512;
            DS32(CARD_COMMON + CC_LEN) -= 512;
            if (!DS32(CARD_COMMON + CC_LEN)) break;
        } else if (!((u32 (*)(u32))port_native(0x0209d49c))(p)) {  // CARDi_ReadFromCache
            break;
        }
    }
}
