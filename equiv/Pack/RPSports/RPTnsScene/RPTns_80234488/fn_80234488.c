#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80234488.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80233BF4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80227C3C.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022F1EC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802385EC.h>

// Behaviour-equivalent tier: the tennis scene manager's constructor. It builds
// the five node containers and fills the manager's 29-entry node table, then
// allocates the scene state and the three match objects it keeps alongside it.

// Declarations of functions defined in other units
extern "C" void __ct__15RP_DEBUG_STUB_2Fv(void* pObj);
extern "C" void __ct__11Unk803C46C0Fv(void* pObj);
extern "C" void* fn_80228164(void* pObj);
extern "C" void* fn_80230EDC(void* pObj);
extern "C" void* fn_8023180C(void* pObj);
extern "C" Unk803C48D0* fn_80238980(Unk803C48D0* pObj);

// Declarations of data defined in other units
extern "C" u8 lbl_803C46D0[];
extern "C" u8 lbl_803C46E0[];
extern "C" u8 lbl_803C46F0[];
extern "C" u8 lbl_803C4700[];
extern "C" u8 lbl_803C4710[];
extern "C" u8 lbl_803C4720[];
extern "C" u8 lbl_803C472C[];
extern "C" u8 lbl_803C4738[];
extern "C" u8 lbl_803C4744[];
extern "C" u8 lbl_803C4750[];
extern "C" u8 lbl_803C475C[];
extern "C" u8 lbl_803C4768[];
extern "C" u8 lbl_803C4778[];
extern "C" u8 lbl_803C4788[];
extern "C" u8 lbl_803C4798[];
extern "C" u8 lbl_803C47A8[];
extern "C" u8 lbl_803C47B8[];
extern "C" u8 lbl_803C47C8[];
extern "C" u8 lbl_803C47D8[];
extern "C" u8 lbl_803C47E8[];
extern "C" u8 lbl_803C47F8[];
extern "C" u8 lbl_803C4808[];
extern "C" u8 lbl_803C4818[];
extern "C" u8 lbl_803C4828[];
extern "C" u8 lbl_803C4838[];
extern "C" u8 lbl_803C4848[];
extern "C" u8 lbl_803C4858[];
extern "C" u8 lbl_803C4868[];
extern "C" u8 lbl_803C4878[];
extern "C" u8 lbl_803C4888[];
extern "C" u8 lbl_803C48F0[];
extern "C" u8 lbl_803C4900[];
extern "C" u8 lbl_803C4910[];
extern "C" u8 lbl_803C4920[];
extern "C" u8 lbl_803C4930[];

//! Scene manager layout, as this constructor fills it
struct TnsSceneMgr {
    void* mpVtable;              // at 0x0
    Unk803C46C0* mpNodes[29];    // at 0x4
    char unk78[0x178 - 0x78];    // at 0x78
    Unk80227C3C* mpScene;        // at 0x178
    char unk17C[0x180 - 0x17C];  // at 0x17C
    Unk803C45E0* mpUnk180;       // at 0x180
    Unk803C4638* mpUnk184;       // at 0x184
    Unk803C48D0* mpMatch;        // at 0x188
    Unk80227C3C* mpSceneAgain;   // at 0x18C
    char unk190[0x194 - 0x190];  // at 0x190
    Unk803C45E0* mpUnk194;       // at 0x194
    Unk803C4638* mpUnk198;       // at 0x198
    Unk803C48D0* mpMatchAgain;   // at 0x19C
    Unk80227C3C* mpSceneAgain2;  // at 0x1A0
    Unk803C4750* mpNodesA4;      // at 0x1A4
    Unk803C4744* mpNodesA8;      // at 0x1A8
    Unk803C4738* mpNodesAC;      // at 0x1AC
    Unk803C472C* mpNodesB0;      // at 0x1B0
    Unk803C4720* mpNodesB4;      // at 0x1B4
};

//! Order the manager's node table is filled in, split into two tables
static const u8 sNodeOrderLo[16] = {
    24, 25, 27, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12,
};
static const u8 sNodeOrderHi[13] = {
    13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 26, 28,
};

//! Constructs one node of a container and installs its vtable
static inline void ConstructNode(Unk803C46C0* pNode, void* pVtable) {
    __ct__11Unk803C46C0Fv(pNode);
    *(void**)pNode = pVtable;
}

extern "C" u8* fn_80234488(u8* pRaw) {
    TnsSceneMgr* pThis = (TnsSceneMgr*)pRaw;

    __ct__15RP_DEBUG_STUB_2Fv(pThis);
    *(void**)pThis = lbl_803C475C;

    Unk803C4750* p1 = (Unk803C4750*)::operator new(0x1C);
    if (p1 != NULL) {
        __ct__15RP_DEBUG_STUB_2Fv(p1);
        *(void**)p1 = lbl_803C4750;
        ConstructNode(&p1->mUnk4, lbl_803C4888);
        ConstructNode(&p1->mUnk8, lbl_803C4878);
        ConstructNode(&p1->mUnkC, lbl_803C4868);
        ConstructNode(&p1->mUnk10, lbl_803C4858);
        ConstructNode(&p1->mUnk14, lbl_803C4848);
        ConstructNode(&p1->mUnk18, lbl_803C4838);
    }
    pThis->mpNodesA4 = p1;

    Unk803C4744* p2 = (Unk803C4744*)::operator new(0x24);
    if (p2 != NULL) {
        __ct__15RP_DEBUG_STUB_2Fv(p2);
        *(void**)p2 = lbl_803C4744;
        ConstructNode(&p2->mUnk4, lbl_803C4828);
        ConstructNode(&p2->mUnk8, lbl_803C4818);
        ConstructNode(&p2->mUnkC, lbl_803C4808);
        ConstructNode(&p2->mUnk10, lbl_803C47F8);
        ConstructNode(&p2->mUnk14, lbl_803C47E8);
        ConstructNode(&p2->mUnk18, lbl_803C47D8);
        ConstructNode(&p2->mUnk1C, lbl_803C47C8);
        ConstructNode(&p2->mUnk20, lbl_803C47B8);
    }
    pThis->mpNodesA8 = p2;

    Unk803C4738* p3 = (Unk803C4738*)::operator new(0x18);
    if (p3 != NULL) {
        __ct__15RP_DEBUG_STUB_2Fv(p3);
        *(void**)p3 = lbl_803C4738;
        ConstructNode(&p3->mUnk4, lbl_803C4710);
        ConstructNode(&p3->mUnk8, lbl_803C4700);
        ConstructNode(&p3->mUnkC, lbl_803C46F0);
        ConstructNode(&p3->mUnk10, lbl_803C46E0);
        ConstructNode(&p3->mUnk14, lbl_803C46D0);
    }
    pThis->mpNodesAC = p3;

    Unk803C472C* p4 = (Unk803C472C*)::operator new(0x18);
    if (p4 != NULL) {
        __ct__15RP_DEBUG_STUB_2Fv(p4);
        *(void**)p4 = lbl_803C472C;
        ConstructNode(&p4->mUnk4, lbl_803C47A8);
        ConstructNode(&p4->mUnk8, lbl_803C4798);
        ConstructNode(&p4->mUnkC, lbl_803C4788);
        ConstructNode(&p4->mUnk10, lbl_803C4778);
        ConstructNode(&p4->mUnk14, lbl_803C4768);
    }
    pThis->mpNodesB0 = p4;

    Unk803C4720* p5 = (Unk803C4720*)::operator new(0x18);
    if (p5 != NULL) {
        __ct__15RP_DEBUG_STUB_2Fv(p5);
        *(void**)p5 = lbl_803C4720;
        ConstructNode(&p5->mUnk4, lbl_803C4930);
        ConstructNode(&p5->mUnk8, lbl_803C4920);
        ConstructNode(&p5->mUnkC, lbl_803C4910);
        ConstructNode(&p5->mUnk10, lbl_803C4900);
        ConstructNode(&p5->mUnk14, lbl_803C48F0);
    }
    Unk803C46C0* pNodePtrs[29];
    pNodePtrs[0] = &p1->mUnk4;
    pNodePtrs[1] = &p1->mUnk8;
    pNodePtrs[2] = &p1->mUnkC;
    pNodePtrs[3] = &p1->mUnk10;
    pNodePtrs[4] = &p1->mUnk14;
    pNodePtrs[5] = &p1->mUnk18;
    pNodePtrs[6] = &p2->mUnk4;
    pNodePtrs[7] = &p2->mUnk8;
    pNodePtrs[8] = &p2->mUnkC;
    pNodePtrs[9] = &p2->mUnk10;
    pNodePtrs[10] = &p2->mUnk14;
    pNodePtrs[11] = &p2->mUnk18;
    pNodePtrs[12] = &p2->mUnk1C;
    pNodePtrs[13] = &p2->mUnk20;
    pNodePtrs[14] = &p3->mUnk4;
    pNodePtrs[15] = &p3->mUnk8;
    pNodePtrs[16] = &p3->mUnkC;
    pNodePtrs[17] = &p3->mUnk10;
    pNodePtrs[18] = &p3->mUnk14;
    pNodePtrs[19] = &p4->mUnk4;
    pNodePtrs[20] = &p4->mUnk8;
    pNodePtrs[21] = &p4->mUnkC;
    pNodePtrs[22] = &p4->mUnk10;
    pNodePtrs[23] = &p4->mUnk14;
    pNodePtrs[24] = &p5->mUnk4;
    pNodePtrs[25] = &p5->mUnk8;
    pNodePtrs[26] = &p5->mUnkC;
    pNodePtrs[27] = &p5->mUnk10;
    pNodePtrs[28] = &p5->mUnk14;

    s32 i;
    for (i = 0; i < 2; i++) {
        u8 index = sNodeOrderLo[i];
        pThis->mpNodes[index] = pNodePtrs[index];
    }
    pThis->mpNodesB4 = p5;
    for (i = 2; i < 29; i++) {
        u8 index = i < 16 ? sNodeOrderLo[i] : sNodeOrderHi[i - 16];
        pThis->mpNodes[index] = pNodePtrs[index];
    }
    Unk80227C3C* pScene = (Unk80227C3C*)::operator new(0xB4);
    if (pScene != NULL) {
        pScene = (Unk80227C3C*)fn_80228164(pScene);
    }
    pThis->mpScene = pScene;

    Unk803C45E0* p7 = (Unk803C45E0*)::operator new(0x58);
    if (p7 != NULL) {
        p7 = (Unk803C45E0*)fn_80230EDC(p7);
    }
    pThis->mpUnk180 = p7;

    Unk803C4638* p8 = (Unk803C4638*)::operator new(0x50);
    if (p8 != NULL) {
        p8 = (Unk803C4638*)fn_8023180C(p8);
    }
    pThis->mpUnk184 = p8;

    Unk803C48D0* pMatch = (Unk803C48D0*)::operator new(0x4C);
    if (pMatch != NULL) {
        pMatch = fn_80238980(pMatch);
    }

    pThis->mpMatch = pMatch;
    pThis->mpSceneAgain = pScene;
    pThis->mpUnk194 = p7;
    pThis->mpUnk198 = p8;
    pThis->mpMatchAgain = pMatch;
    pThis->mpSceneAgain2 = pScene;

    return pRaw;
}
