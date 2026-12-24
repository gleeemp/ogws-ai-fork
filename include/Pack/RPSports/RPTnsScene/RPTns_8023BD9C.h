#ifndef RP_SPORTS_TNS_8023BD9C_H
#define RP_SPORTS_TNS_8023BD9C_H
#include <Pack/types_pack.h>

/**
 * @brief Sports Pack context, as seen by this unit
 *
 * TODO(fork): placeholder name and layout; every unit of the directory reaches
 * a different part of the context. This unit only walks its scene at 0x28 and
 * the record at 0x34 of that scene, which holds the model at 0xC.
 */
struct Unk8023A7D4Scene;
class Unk803C43E4; // see RPTns_8022C4A4.h

struct Unk8023A7D4Context {
    char unk00[0x1C - 0x0];       // at 0x0
    Unk803C43E4* mpUnk1C;         // at 0x1C
    char unk20[0x28 - 0x20];      // at 0x20
    Unk8023A7D4Scene* mpScene;    // at 0x28
    void* mpUnk2C;                // at 0x2C
};

struct Unk8023A7D4Record;
struct Unk8023A7D4Scene {
    char unk00[0x34 - 0x0];        // at 0x0
    Unk8023A7D4Record* mpRecord;   // at 0x34
};

struct Unk8023A7D4Record {
    char unk00[0xC - 0x0]; // at 0x0
    void* mpModel;         // at 0xC
};
/**
 * @brief 12-byte row copied verbatim
 */
struct Unk8023AE4CRow {
    u32 words[3];
};

#endif
