// Behaviour-equivalent tier: the golf draw manager's constructor, written from
// the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPSports/RPGolScene/RPGolDrawManager.h>

extern "C" {
extern char lbl_803C78E8[];
extern RPGolDrawManager* lbl_804BF870;

void fn_801AE1B4(RPGrpModelManager* pManager, u8 index, void* p1, void* p2,
                 void* p3, void* p4);
void fn_80294C08(void* pObj);
void fn_80294AE8(RPGolDrawManager* pObj);
}

/**
 * @brief Creates the global draw manager object
 */
extern "C" void fn_80295184(void) {
    RPGolDrawManager* pObj =
        (RPGolDrawManager*)::operator new(sizeof(RPGolDrawManager));

    if (pObj != NULL) {
        new (pObj) RP_DEBUG_STUB_1();
        *(void**)pObj = lbl_803C78E8;
        fn_80294C08(pObj);

        RPGrpModelManager* pManager = RPGrpModelManager::GetCurrent();
        fn_801AE1B4(pManager, 0, (void*)0x2F, (void*)1, NULL, NULL);
        fn_801AE1B4(pManager, 4, NULL, (void*)1, NULL, NULL);
        fn_801AE1B4(pManager, 1, NULL, (void*)1, NULL, NULL);
        fn_801AE1B4(pManager, 2, NULL, (void*)1, NULL, NULL);
        fn_801AE1B4(pManager, 3, NULL, (void*)1, NULL, NULL);

        fn_80294AE8(pObj);

        pObj->mUnk18 = 0xFF;
        pObj->mUnk1C = 0xFF;
        pObj->mUnk20 = 1;
    }

    lbl_804BF870 = pObj;
}
