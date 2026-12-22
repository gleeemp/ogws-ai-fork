#ifndef METROTRK_GAMEDEV_MW_CRITICAL_SECTION_GC_H
#define METROTRK_GAMEDEV_MW_CRITICAL_SECTION_GC_H
#include <types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct MWCriticalSection {
    u32 interrupt; // at 0x0
} MWCriticalSection;

void MWInitializeCriticalSection(MWCriticalSection* section);
void MWEnterCriticalSection(MWCriticalSection* section);
void MWExitCriticalSection(MWCriticalSection* section);

#ifdef __cplusplus
}
#endif
#endif
