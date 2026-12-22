#include <types.h>

// The record's first word is a header the copy leaves alone: words 1..61 move as one block,
// and the byte at 0xF8 is a separate field.
struct Record {
    u32 header;
    u32 words[61];
    u8 tail;
};

extern "C" void fn_80326D1C(Record* pDst, Record* pSrc) {
    for (s32 i = 0; i < 61; i++) {
        pDst->words[i] = pSrc->words[i];
    }
    pDst->tail = pSrc->tail;
}
