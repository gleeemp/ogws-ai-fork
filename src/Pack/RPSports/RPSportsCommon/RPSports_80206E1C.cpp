#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSports/RPSportsCommon/Unk80206A70.h>

// Declarations of functions defined in other units
extern "C" void fn_80206A30(void* pObj, int freeFlag);
extern "C" void fn_80206AAC(void* pObj, int arg);
extern "C" void fn_80206A70(void* pObj, int arg, int arg2);extern "C" void fn_80206AE8(Unk80206A70* pObj);
extern "C" void fn_80206CA8(Unk80206A70* pOut, void* pSrc, s32 index);
extern "C" s32 fn_80206670(Unk80206A70* pA, Unk80206A70* pB,
                           Unk80206A70* pOut);
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize,
                              u32 count);
extern "C" void __construct_array(void* pArray, void* pCtor, void* pDtor,
                                  u32 elemSize, u32 count);
extern "C" void* __register_global_object(void* pObj, void* pDtor,
                                          void* pPara);
// Extern Data
/**
 * @brief Key-frame table read by fn_80206CA8, 15 entries of 0xBC bytes
 *
 * TODO(fork): placeholder name; RPSportsLytReplay.cpp declares the same
 * object locally as Unk80206CA8Src with one entry, the size fn_802086DC
 * destroys here is five. It belongs in one header.
 */
struct Unk80206CA8Src {
    s32 field_0x0;          // at 0x0
    s32 field_0x4;          // at 0x4
    Unk80206A70 entries[5]; // at 0x8
};

extern "C" Unk80206CA8Src lbl_804A54FC[15];

// 0xB4 byte head object, followed by the fifteen 0xBC byte groups
extern "C" u8 lbl_804A5448[];

/**
 * @brief Destroys the array at offset 0x8 and optionally frees the object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802086DC(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __destroy_arr(static_cast<u8*>(pObj) + 0x8, (void*)fn_80206A30, 0x24, 5);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Initializes the fifteen lookup groups of lbl_804A54FC
 *
 * Every group is a 0x8 byte head (kind and a zero) over five 0x24 byte entries
 * built by fn_80206AE8; four temporaries hold the values the entries take.
 */
// TODO(fork): 89.89% scheduling: register allocation and load/store interleave over the straight-line body; retail hoists the temp loads into r14-r27 and keeps head/group pointers in r28/r30.
extern "C" void fn_80206EEC(void) {
    u8* pHead = lbl_804A5448;
    u8* pGroups = pHead + 0xB4;
    u32 tmp0[9];  // r1 + 0x854
    u32 tmp1[9];  // r1 + 0x830
    u32 tmp2[9];  // r1 + 0x80c
    u32 tmp3[9];  // r1 + 0x7e8
    u32 tmp4[9];  // r1 + 0x7c4
    u32 tmp5[9];  // r1 + 0x7a0
    u32 tmp6[9];  // r1 + 0x77c
    u32 tmp7[9];  // r1 + 0x758
    u32 tmp8[9];  // r1 + 0x734
    u32 tmp9[9];  // r1 + 0x710
    u32 tmp10[9];  // r1 + 0x6ec
    u32 tmp11[9];  // r1 + 0x6c8
    u32 tmp12[9];  // r1 + 0x6a4
    u32 tmp13[9];  // r1 + 0x680
    u32 tmp14[9];  // r1 + 0x65c
    u32 tmp15[9];  // r1 + 0x638
    u32 tmp16[9];  // r1 + 0x614
    u32 tmp17[9];  // r1 + 0x5f0
    u32 tmp18[9];  // r1 + 0x5cc
    u32 tmp19[9];  // r1 + 0x5a8
    u32 tmp20[9];  // r1 + 0x584
    u32 tmp21[9];  // r1 + 0x560
    u32 tmp22[9];  // r1 + 0x53c
    u32 tmp23[9];  // r1 + 0x518
    u32 tmp24[9];  // r1 + 0x4f4
    u32 tmp25[9];  // r1 + 0x4d0
    u32 tmp26[9];  // r1 + 0x4ac
    u32 tmp27[9];  // r1 + 0x488
    u32 tmp28[9];  // r1 + 0x464
    u32 tmp29[9];  // r1 + 0x440
    u32 tmp30[9];  // r1 + 0x41c
    u32 tmp31[9];  // r1 + 0x3f8
    u32 tmp32[9];  // r1 + 0x3d4
    u32 tmp33[9];  // r1 + 0x3b0
    u32 tmp34[9];  // r1 + 0x38c
    u32 tmp35[9];  // r1 + 0x368
    u32 tmp36[9];  // r1 + 0x344
    u32 tmp37[9];  // r1 + 0x320
    u32 tmp38[9];  // r1 + 0x2fc
    u32 tmp39[9];  // r1 + 0x2d8
    u32 tmp40[9];  // r1 + 0x2b4
    u32 tmp41[9];  // r1 + 0x290
    u32 tmp42[9];  // r1 + 0x26c
    u32 tmp43[9];  // r1 + 0x248
    u32 tmp44[9];  // r1 + 0x224
    u32 tmp45[9];  // r1 + 0x200
    u32 tmp46[9];  // r1 + 0x1dc
    u32 tmp47[9];  // r1 + 0x1b8
    u32 tmp48[9];  // r1 + 0x194
    u32 tmp49[9];  // r1 + 0x170
    u32 tmp50[9];  // r1 + 0x14c
    u32 tmp51[9];  // r1 + 0x128
    u32 tmp52[9];  // r1 + 0x104
    u32 tmp53[9];  // r1 + 0xe0
    u32 tmp54[9];  // r1 + 0xbc
    u32 tmp55[9];  // r1 + 0x98
    u32 tmp56[9];  // r1 + 0x74
    u32 tmp57[9];  // r1 + 0x50
    u32 tmp58[9];  // r1 + 0x2c
    u32 tmp59[9];  // r1 + 0x8

    fn_80206AAC(tmp0, 0x50);
    fn_80206AAC(tmp1, 0x32);
    fn_80206AAC(tmp2, 0x19);
    fn_80206AAC(tmp3, 0xc);
    *(u32*)(pHead + 0xb4) = 0x1;
    *(u32*)(pGroups + 0x4) = 0x0;
    __construct_array((void*)(pGroups + 0x8), (void*)fn_80206AE8, (void*)fn_80206A30, 0x24, 0x5);
    *(u32*)(pGroups + 0x34) = tmp3[2];
    *(u32*)(pGroups + 0x30) = tmp3[1];
    *(u32*)(pGroups + 0x58) = tmp2[2];
    *(u32*)(pGroups + 0x7c) = tmp1[2];
    *(u32*)(pGroups + 0xa0) = tmp0[2];
    *(u32*)(pGroups + 0x3c) = tmp3[4];
    *(u32*)(pGroups + 0x40) = tmp3[5];
    *(u32*)(pGroups + 0x44) = tmp3[6];
    *(u32*)(pGroups + 0x48) = tmp3[7];
    *(u32*)(pGroups + 0x4c) = tmp3[8];
    *(u32*)(pGroups + 0x60) = tmp2[4];
    *(u32*)(pGroups + 0x64) = tmp2[5];
    *(u32*)(pGroups + 0x68) = tmp2[6];
    *(u32*)(pGroups + 0x6c) = tmp2[7];
    *(u32*)(pGroups + 0x70) = tmp2[8];
    *(u32*)(pGroups + 0x84) = tmp1[4];
    *(u32*)(pGroups + 0x88) = tmp1[5];
    *(u32*)(pGroups + 0x8c) = tmp1[6];
    *(u32*)(pGroups + 0x90) = tmp1[7];
    *(u32*)(pGroups + 0x94) = tmp1[8];
    *(u32*)(pGroups + 0xa8) = tmp0[4];
    *(u32*)(pGroups + 0xac) = tmp0[5];
    *(u32*)(pGroups + 0xb0) = tmp0[6];
    *(u32*)(pGroups + 0xb4) = tmp0[7];
    *(u32*)(pGroups + 0xb8) = tmp0[8];
    *(u32*)(pGroups + 0x30) = *(u32*)(pGroups + 0x0);
    *(u32*)(pGroups + 0x34) = 0x0;
    *(u32*)(pGroups + 0x38) = *(u32*)(pGroups + 0x4);
    *(u32*)(pGroups + 0x54) = *(u32*)(pGroups + 0x0);
    *(u32*)(pGroups + 0x58) = 0x0;
    *(u32*)(pGroups + 0x5c) = *(u32*)(pGroups + 0x4);
    *(u32*)(pGroups + 0x78) = *(u32*)(pGroups + 0x0);
    *(u32*)(pGroups + 0x7c) = 0x0;
    *(u32*)(pGroups + 0x80) = *(u32*)(pGroups + 0x4);
    *(u32*)(pGroups + 0x9c) = *(u32*)(pGroups + 0x0);
    *(u32*)(pGroups + 0xa0) = 0x0;
    *(u32*)(pGroups + 0xa4) = *(u32*)(pGroups + 0x4);
    fn_80206A30(tmp3, -0x1);
    fn_80206A30(tmp2, -0x1);
    fn_80206A30(tmp1, -0x1);
    fn_80206A30(tmp0, -0x1);
    __register_global_object((void*)(pGroups + 0x0), (void*)fn_802086DC, (void*)(pGroups - 0xb4));
    fn_80206AAC(tmp4, 0x32);
    fn_80206AAC(tmp5, 0x1e);
    fn_80206AAC(tmp6, 0xf);
    fn_80206AAC(tmp7, 0x7);
    *(u32*)(pGroups + 0x178) = 0x1;
    *(u32*)(pGroups + 0x17c) = 0x1;
    __construct_array((void*)(pGroups + 0xc4), (void*)fn_80206AE8, (void*)fn_80206A30, 0x24, 0x5);
    *(u32*)(pGroups + 0x1ac) = tmp7[2];
    *(u32*)(pGroups + 0x1d0) = tmp6[2];
    *(u32*)(pGroups + 0x1f4) = tmp5[2];
    *(u32*)(pGroups + 0x218) = tmp4[2];
    *(u32*)(pGroups + 0x1b4) = tmp7[4];
    *(u32*)(pGroups + 0x1b8) = tmp7[5];
    *(u32*)(pGroups + 0x1bc) = tmp7[6];
    *(u32*)(pGroups + 0x1c0) = tmp7[7];
    *(u32*)(pGroups + 0x1c4) = tmp7[8];
    *(u32*)(pGroups + 0x1d8) = tmp6[4];
    *(u32*)(pGroups + 0x1dc) = tmp6[5];
    *(u32*)(pGroups + 0x1e0) = tmp6[6];
    *(u32*)(pGroups + 0x1e4) = tmp6[7];
    *(u32*)(pGroups + 0x1e8) = tmp6[8];
    *(u32*)(pGroups + 0x1fc) = tmp5[4];
    *(u32*)(pGroups + 0x200) = tmp5[5];
    *(u32*)(pGroups + 0x204) = tmp5[6];
    *(u32*)(pGroups + 0x208) = tmp5[7];
    *(u32*)(pGroups + 0x20c) = tmp5[8];
    *(u32*)(pGroups + 0x220) = tmp4[4];
    *(u32*)(pGroups + 0x224) = tmp4[5];
    *(u32*)(pGroups + 0x228) = tmp4[6];
    *(u32*)(pGroups + 0x22c) = tmp4[7];
    *(u32*)(pGroups + 0x230) = tmp4[8];
    *(u32*)(pGroups + 0x1a8) = *(u32*)(pGroups + 0x178);
    *(u32*)(pGroups + 0x1ac) = 0x0;
    *(u32*)(pGroups + 0x1b0) = *(u32*)(pGroups + 0x17c);
    *(u32*)(pGroups + 0x1cc) = *(u32*)(pGroups + 0x178);
    *(u32*)(pGroups + 0x1d0) = 0x0;
    *(u32*)(pGroups + 0x1d4) = *(u32*)(pGroups + 0x17c);
    *(u32*)(pGroups + 0x1f0) = *(u32*)(pGroups + 0x178);
    *(u32*)(pGroups + 0x1f4) = 0x0;
    *(u32*)(pGroups + 0x1f8) = *(u32*)(pGroups + 0x17c);
    *(u32*)(pGroups + 0x214) = *(u32*)(pGroups + 0x178);
    *(u32*)(pGroups + 0x218) = 0x0;
    *(u32*)(pGroups + 0x21c) = *(u32*)(pGroups + 0x17c);
    fn_80206A30(tmp7, -0x1);
    fn_80206A30(tmp6, -0x1);
    fn_80206A30(tmp5, -0x1);
    fn_80206A30(tmp4, -0x1);
    __register_global_object((void*)(pGroups + 0xbc), (void*)fn_802086DC, (void*)(pGroups - 0xa8));
    fn_80206AAC(tmp8, 0x28);
    fn_80206AAC(tmp9, 0x14);
    fn_80206AAC(tmp10, 0xa);
    fn_80206AAC(tmp11, 0x5);
    *(u32*)(pGroups + 0x2f0) = 0x1;
    *(u32*)(pGroups + 0x2f4) = 0x2;
    __construct_array((void*)(pGroups + 0x180), (void*)fn_80206AE8, (void*)fn_80206A30, 0x24, 0x5);
    *(u32*)(pGroups + 0x324) = tmp11[2];
    *(u32*)(pGroups + 0x348) = tmp10[2];
    *(u32*)(pGroups + 0x36c) = tmp9[2];
    *(u32*)(pGroups + 0x390) = tmp8[2];
    *(u32*)(pGroups + 0x32c) = tmp11[4];
    *(u32*)(pGroups + 0x330) = tmp11[5];
    *(u32*)(pGroups + 0x334) = tmp11[6];
    *(u32*)(pGroups + 0x338) = tmp11[7];
    *(u32*)(pGroups + 0x33c) = tmp11[8];
    *(u32*)(pGroups + 0x350) = tmp10[4];
    *(u32*)(pGroups + 0x354) = tmp10[5];
    *(u32*)(pGroups + 0x358) = tmp10[6];
    *(u32*)(pGroups + 0x35c) = tmp10[7];
    *(u32*)(pGroups + 0x360) = tmp10[8];
    *(u32*)(pGroups + 0x374) = tmp9[4];
    *(u32*)(pGroups + 0x378) = tmp9[5];
    *(u32*)(pGroups + 0x37c) = tmp9[6];
    *(u32*)(pGroups + 0x380) = tmp9[7];
    *(u32*)(pGroups + 0x384) = tmp9[8];
    *(u32*)(pGroups + 0x398) = tmp8[4];
    *(u32*)(pGroups + 0x39c) = tmp8[5];
    *(u32*)(pGroups + 0x3a0) = tmp8[6];
    *(u32*)(pGroups + 0x3a4) = tmp8[7];
    *(u32*)(pGroups + 0x3a8) = tmp8[8];
    *(u32*)(pGroups + 0x320) = *(u32*)(pGroups + 0x2f0);
    *(u32*)(pGroups + 0x324) = 0x0;
    *(u32*)(pGroups + 0x328) = *(u32*)(pGroups + 0x2f4);
    *(u32*)(pGroups + 0x344) = *(u32*)(pGroups + 0x2f0);
    *(u32*)(pGroups + 0x348) = 0x0;
    *(u32*)(pGroups + 0x34c) = *(u32*)(pGroups + 0x2f4);
    *(u32*)(pGroups + 0x368) = *(u32*)(pGroups + 0x2f0);
    *(u32*)(pGroups + 0x36c) = 0x0;
    *(u32*)(pGroups + 0x370) = *(u32*)(pGroups + 0x2f4);
    *(u32*)(pGroups + 0x38c) = *(u32*)(pGroups + 0x2f0);
    *(u32*)(pGroups + 0x390) = 0x0;
    *(u32*)(pGroups + 0x394) = *(u32*)(pGroups + 0x2f4);
    fn_80206A30(tmp11, -0x1);
    fn_80206A30(tmp10, -0x1);
    fn_80206A30(tmp9, -0x1);
    fn_80206A30(tmp8, -0x1);
    __register_global_object((void*)(pGroups + 0x178), (void*)fn_802086DC, (void*)(pGroups - 0x9c));
    fn_80206A70(tmp12, 0xa, 0x6bd);
    fn_80206A70(tmp13, 0xa, 0x0);
    fn_80206A70(tmp14, 0x8, 0x0);
    fn_80206A70(tmp15, 0x5, 0x0);
    *(u32*)(pGroups + 0x468) = 0x0;
    *(u32*)(pGroups + 0x46c) = 0x0;
    __construct_array((void*)(pGroups + 0x23c), (void*)fn_80206AE8, (void*)fn_80206A30, 0x24, 0x5);
    *(u32*)(pGroups + 0x49c) = tmp15[2];
    *(u32*)(pGroups + 0x4c0) = tmp14[2];
    *(u32*)(pGroups + 0x4e4) = tmp13[2];
    *(u32*)(pGroups + 0x508) = tmp12[2];
    *(u32*)(pGroups + 0x4a4) = tmp15[4];
    *(u32*)(pGroups + 0x4a8) = tmp15[5];
    *(u32*)(pGroups + 0x4ac) = tmp15[6];
    *(u32*)(pGroups + 0x4b0) = tmp15[7];
    *(u32*)(pGroups + 0x4b4) = tmp15[8];
    *(u32*)(pGroups + 0x4c8) = tmp14[4];
    *(u32*)(pGroups + 0x4cc) = tmp14[5];
    *(u32*)(pGroups + 0x4d0) = tmp14[6];
    *(u32*)(pGroups + 0x4d4) = tmp14[7];
    *(u32*)(pGroups + 0x4d8) = tmp14[8];
    *(u32*)(pGroups + 0x4ec) = tmp13[4];
    *(u32*)(pGroups + 0x4f0) = tmp13[5];
    *(u32*)(pGroups + 0x4f4) = tmp13[6];
    *(u32*)(pGroups + 0x4f8) = tmp13[7];
    *(u32*)(pGroups + 0x4fc) = tmp13[8];
    *(u32*)(pGroups + 0x510) = tmp12[4];
    *(u32*)(pGroups + 0x514) = tmp12[5];
    *(u32*)(pGroups + 0x518) = tmp12[6];
    *(u32*)(pGroups + 0x51c) = tmp12[7];
    *(u32*)(pGroups + 0x520) = tmp12[8];
    *(u32*)(pGroups + 0x498) = *(u32*)(pGroups + 0x468);
    *(u32*)(pGroups + 0x49c) = 0x0;
    *(u32*)(pGroups + 0x4a0) = *(u32*)(pGroups + 0x46c);
    *(u32*)(pGroups + 0x4bc) = *(u32*)(pGroups + 0x468);
    *(u32*)(pGroups + 0x4c0) = 0x0;
    *(u32*)(pGroups + 0x4c4) = *(u32*)(pGroups + 0x46c);
    *(u32*)(pGroups + 0x4e0) = *(u32*)(pGroups + 0x468);
    *(u32*)(pGroups + 0x4e4) = 0x0;
    *(u32*)(pGroups + 0x4e8) = *(u32*)(pGroups + 0x46c);
    *(u32*)(pGroups + 0x504) = *(u32*)(pGroups + 0x468);
    *(u32*)(pGroups + 0x508) = 0x0;
    *(u32*)(pGroups + 0x50c) = *(u32*)(pGroups + 0x46c);
    fn_80206A30(tmp15, -0x1);
    fn_80206A30(tmp14, -0x1);
    fn_80206A30(tmp13, -0x1);
    fn_80206A30(tmp12, -0x1);
    __register_global_object((void*)(pGroups + 0x234), (void*)fn_802086DC, (void*)(pGroups - 0x90));
    fn_80206AAC(tmp16, 0x41);
    fn_80206AAC(tmp17, 0x37);
    fn_80206AAC(tmp18, 0x28);
    fn_80206AAC(tmp19, 0x19);
    *(u32*)(pGroups + 0x5e0) = 0x0;
    *(u32*)(pGroups + 0x5e4) = 0x1;
    __construct_array((void*)(pGroups + 0x2f8), (void*)fn_80206AE8, (void*)fn_80206A30, 0x24, 0x5);
    *(u32*)(pGroups + 0x614) = tmp19[2];
    *(u32*)(pGroups + 0x638) = tmp18[2];
    *(u32*)(pGroups + 0x65c) = tmp17[2];
    *(u32*)(pGroups + 0x680) = tmp16[2];
    *(u32*)(pGroups + 0x61c) = tmp19[4];
    *(u32*)(pGroups + 0x620) = tmp19[5];
    *(u32*)(pGroups + 0x624) = tmp19[6];
    *(u32*)(pGroups + 0x628) = tmp19[7];
    *(u32*)(pGroups + 0x62c) = tmp19[8];
    *(u32*)(pGroups + 0x640) = tmp18[4];
    *(u32*)(pGroups + 0x644) = tmp18[5];
    *(u32*)(pGroups + 0x648) = tmp18[6];
    *(u32*)(pGroups + 0x64c) = tmp18[7];
    *(u32*)(pGroups + 0x650) = tmp18[8];
    *(u32*)(pGroups + 0x664) = tmp17[4];
    *(u32*)(pGroups + 0x668) = tmp17[5];
    *(u32*)(pGroups + 0x66c) = tmp17[6];
    *(u32*)(pGroups + 0x670) = tmp17[7];
    *(u32*)(pGroups + 0x674) = tmp17[8];
    *(u32*)(pGroups + 0x688) = tmp16[4];
    *(u32*)(pGroups + 0x68c) = tmp16[5];
    *(u32*)(pGroups + 0x690) = tmp16[6];
    *(u32*)(pGroups + 0x694) = tmp16[7];
    *(u32*)(pGroups + 0x698) = tmp16[8];
    *(u32*)(pGroups + 0x610) = *(u32*)(pGroups + 0x5e0);
    *(u32*)(pGroups + 0x614) = 0x0;
    *(u32*)(pGroups + 0x618) = *(u32*)(pGroups + 0x5e4);
    *(u32*)(pGroups + 0x634) = *(u32*)(pGroups + 0x5e0);
    *(u32*)(pGroups + 0x638) = 0x0;
    *(u32*)(pGroups + 0x63c) = *(u32*)(pGroups + 0x5e4);
    *(u32*)(pGroups + 0x658) = *(u32*)(pGroups + 0x5e0);
    *(u32*)(pGroups + 0x65c) = 0x0;
    *(u32*)(pGroups + 0x660) = *(u32*)(pGroups + 0x5e4);
    *(u32*)(pGroups + 0x67c) = *(u32*)(pGroups + 0x5e0);
    *(u32*)(pGroups + 0x680) = 0x0;
    *(u32*)(pGroups + 0x684) = *(u32*)(pGroups + 0x5e4);
    fn_80206A30(tmp19, -0x1);
    fn_80206A30(tmp18, -0x1);
    fn_80206A30(tmp17, -0x1);
    fn_80206A30(tmp16, -0x1);
    __register_global_object((void*)(pGroups + 0x2f0), (void*)fn_802086DC, (void*)(pGroups - 0x84));
    fn_80206AAC(tmp20, 0x1e);
    fn_80206AAC(tmp21, 0x1b);
    fn_80206AAC(tmp22, 0x14);
    fn_80206AAC(tmp23, 0xf);
    *(u32*)(pGroups + 0x758) = 0x0;
    *(u32*)(pGroups + 0x75c) = 0x2;
    __construct_array((void*)(pGroups + 0x3b4), (void*)fn_80206AE8, (void*)fn_80206A30, 0x24, 0x5);
    *(u32*)(pGroups + 0x78c) = tmp23[2];
    *(u32*)(pGroups + 0x7b0) = tmp22[2];
    *(u32*)(pGroups + 0x7d4) = tmp21[2];
    *(u32*)(pGroups + 0x7f8) = tmp20[2];
    *(u32*)(pGroups + 0x794) = tmp23[4];
    *(u32*)(pGroups + 0x798) = tmp23[5];
    *(u32*)(pGroups + 0x79c) = tmp23[6];
    *(u32*)(pGroups + 0x7a0) = tmp23[7];
    *(u32*)(pGroups + 0x7a4) = tmp23[8];
    *(u32*)(pGroups + 0x7b8) = tmp22[4];
    *(u32*)(pGroups + 0x7bc) = tmp22[5];
    *(u32*)(pGroups + 0x7c0) = tmp22[6];
    *(u32*)(pGroups + 0x7c4) = tmp22[7];
    *(u32*)(pGroups + 0x7c8) = tmp22[8];
    *(u32*)(pGroups + 0x7dc) = tmp21[4];
    *(u32*)(pGroups + 0x7e0) = tmp21[5];
    *(u32*)(pGroups + 0x7e4) = tmp21[6];
    *(u32*)(pGroups + 0x7e8) = tmp21[7];
    *(u32*)(pGroups + 0x7ec) = tmp21[8];
    *(u32*)(pGroups + 0x800) = tmp20[4];
    *(u32*)(pGroups + 0x804) = tmp20[5];
    *(u32*)(pGroups + 0x808) = tmp20[6];
    *(u32*)(pGroups + 0x80c) = tmp20[7];
    *(u32*)(pGroups + 0x810) = tmp20[8];
    *(u32*)(pGroups + 0x788) = *(u32*)(pGroups + 0x758);
    *(u32*)(pGroups + 0x78c) = 0x0;
    *(u32*)(pGroups + 0x790) = *(u32*)(pGroups + 0x75c);
    *(u32*)(pGroups + 0x7ac) = *(u32*)(pGroups + 0x758);
    *(u32*)(pGroups + 0x7b0) = 0x0;
    *(u32*)(pGroups + 0x7b4) = *(u32*)(pGroups + 0x75c);
    *(u32*)(pGroups + 0x7d0) = *(u32*)(pGroups + 0x758);
    *(u32*)(pGroups + 0x7d4) = 0x0;
    *(u32*)(pGroups + 0x7d8) = *(u32*)(pGroups + 0x75c);
    *(u32*)(pGroups + 0x7f4) = *(u32*)(pGroups + 0x758);
    *(u32*)(pGroups + 0x7f8) = 0x0;
    *(u32*)(pGroups + 0x7fc) = *(u32*)(pGroups + 0x75c);
    fn_80206A30(tmp23, -0x1);
    fn_80206A30(tmp22, -0x1);
    fn_80206A30(tmp21, -0x1);
    fn_80206A30(tmp20, -0x1);
    __register_global_object((void*)(pGroups + 0x3ac), (void*)fn_802086DC, (void*)(pGroups - 0x78));
    fn_80206AAC(tmp24, 0x14);
    fn_80206AAC(tmp25, 0x11);
    fn_80206AAC(tmp26, 0xc);
    fn_80206AAC(tmp27, 0x7);
    *(u32*)(pGroups + 0x8d4) = 0x0;
    *(u32*)(pGroups + 0x8d0) = 0x4;
    __construct_array((void*)(pGroups + 0x470), (void*)fn_80206AE8, (void*)fn_80206A30, 0x24, 0x5);
    *(u32*)(pGroups + 0x904) = tmp27[2];
    *(u32*)(pGroups + 0x928) = tmp26[2];
    *(u32*)(pGroups + 0x94c) = tmp25[2];
    *(u32*)(pGroups + 0x970) = tmp24[2];
    *(u32*)(pGroups + 0x90c) = tmp27[4];
    *(u32*)(pGroups + 0x910) = tmp27[5];
    *(u32*)(pGroups + 0x914) = tmp27[6];
    *(u32*)(pGroups + 0x918) = tmp27[7];
    *(u32*)(pGroups + 0x91c) = tmp27[8];
    *(u32*)(pGroups + 0x930) = tmp26[4];
    *(u32*)(pGroups + 0x934) = tmp26[5];
    *(u32*)(pGroups + 0x938) = tmp26[6];
    *(u32*)(pGroups + 0x93c) = tmp26[7];
    *(u32*)(pGroups + 0x940) = tmp26[8];
    *(u32*)(pGroups + 0x954) = tmp25[4];
    *(u32*)(pGroups + 0x958) = tmp25[5];
    *(u32*)(pGroups + 0x95c) = tmp25[6];
    *(u32*)(pGroups + 0x960) = tmp25[7];
    *(u32*)(pGroups + 0x964) = tmp25[8];
    *(u32*)(pGroups + 0x978) = tmp24[4];
    *(u32*)(pGroups + 0x97c) = tmp24[5];
    *(u32*)(pGroups + 0x980) = tmp24[6];
    *(u32*)(pGroups + 0x984) = tmp24[7];
    *(u32*)(pGroups + 0x988) = tmp24[8];
    *(u32*)(pGroups + 0x900) = *(u32*)(pGroups + 0x8d0);
    *(u32*)(pGroups + 0x904) = 0x0;
    *(u32*)(pGroups + 0x908) = *(u32*)(pGroups + 0x8d4);
    *(u32*)(pGroups + 0x924) = *(u32*)(pGroups + 0x8d0);
    *(u32*)(pGroups + 0x928) = 0x0;
    *(u32*)(pGroups + 0x92c) = *(u32*)(pGroups + 0x8d4);
    *(u32*)(pGroups + 0x948) = *(u32*)(pGroups + 0x8d0);
    *(u32*)(pGroups + 0x94c) = 0x0;
    *(u32*)(pGroups + 0x950) = *(u32*)(pGroups + 0x8d4);
    *(u32*)(pGroups + 0x96c) = *(u32*)(pGroups + 0x8d0);
    *(u32*)(pGroups + 0x970) = 0x0;
    *(u32*)(pGroups + 0x974) = *(u32*)(pGroups + 0x8d4);
    fn_80206A30(tmp27, -0x1);
    fn_80206A30(tmp26, -0x1);
    fn_80206A30(tmp25, -0x1);
    fn_80206A30(tmp24, -0x1);
    __register_global_object((void*)(pGroups + 0x468), (void*)fn_802086DC, (void*)(pGroups - 0x6c));
    fn_80206AAC(tmp28, 0x2bc);
    fn_80206AAC(tmp29, 0x258);
    fn_80206AAC(tmp30, 0x1f4);
    fn_80206AAC(tmp31, 0x1c2);
    *(u32*)(pGroups + 0xa48) = 0x4;
    *(u32*)(pGroups + 0xa4c) = 0x1;
    __construct_array((void*)(pGroups + 0x52c), (void*)fn_80206AE8, (void*)fn_80206A30, 0x24, 0x5);
    *(u32*)(pGroups + 0xa7c) = tmp31[2];
    *(u32*)(pGroups + 0xaa0) = tmp30[2];
    *(u32*)(pGroups + 0xac4) = tmp29[2];
    *(u32*)(pGroups + 0xae8) = tmp28[2];
    *(u32*)(pGroups + 0xa84) = tmp31[4];
    *(u32*)(pGroups + 0xa88) = tmp31[5];
    *(u32*)(pGroups + 0xa8c) = tmp31[6];
    *(u32*)(pGroups + 0xa90) = tmp31[7];
    *(u32*)(pGroups + 0xa94) = tmp31[8];
    *(u32*)(pGroups + 0xaa8) = tmp30[4];
    *(u32*)(pGroups + 0xaac) = tmp30[5];
    *(u32*)(pGroups + 0xab0) = tmp30[6];
    *(u32*)(pGroups + 0xab4) = tmp30[7];
    *(u32*)(pGroups + 0xab8) = tmp30[8];
    *(u32*)(pGroups + 0xacc) = tmp29[4];
    *(u32*)(pGroups + 0xad0) = tmp29[5];
    *(u32*)(pGroups + 0xad4) = tmp29[6];
    *(u32*)(pGroups + 0xad8) = tmp29[7];
    *(u32*)(pGroups + 0xadc) = tmp29[8];
    *(u32*)(pGroups + 0xaf0) = tmp28[4];
    *(u32*)(pGroups + 0xaf4) = tmp28[5];
    *(u32*)(pGroups + 0xaf8) = tmp28[6];
    *(u32*)(pGroups + 0xafc) = tmp28[7];
    *(u32*)(pGroups + 0xb00) = tmp28[8];
    *(u32*)(pGroups + 0xa78) = *(u32*)(pGroups + 0xa48);
    *(u32*)(pGroups + 0xa7c) = 0x0;
    *(u32*)(pGroups + 0xa80) = *(u32*)(pGroups + 0xa4c);
    *(u32*)(pGroups + 0xa9c) = *(u32*)(pGroups + 0xa48);
    *(u32*)(pGroups + 0xaa0) = 0x0;
    *(u32*)(pGroups + 0xaa4) = *(u32*)(pGroups + 0xa4c);
    *(u32*)(pGroups + 0xac0) = *(u32*)(pGroups + 0xa48);
    *(u32*)(pGroups + 0xac4) = 0x0;
    *(u32*)(pGroups + 0xac8) = *(u32*)(pGroups + 0xa4c);
    *(u32*)(pGroups + 0xae4) = *(u32*)(pGroups + 0xa48);
    *(u32*)(pGroups + 0xae8) = 0x0;
    *(u32*)(pGroups + 0xaec) = *(u32*)(pGroups + 0xa4c);
    fn_80206A30(tmp31, -0x1);
    fn_80206A30(tmp30, -0x1);
    fn_80206A30(tmp29, -0x1);
    fn_80206A30(tmp28, -0x1);
    __register_global_object((void*)(pGroups + 0x524), (void*)fn_802086DC, (void*)(pGroups - 0x60));
    fn_80206AAC(tmp32, 0x14);
    fn_80206AAC(tmp33, 0x11);
    fn_80206AAC(tmp34, 0xc);
    fn_80206AAC(tmp35, 0x7);
    *(u32*)(pGroups + 0xbc0) = 0x4;
    *(u32*)(pGroups + 0xbc4) = 0x2;
    __construct_array((void*)(pGroups + 0x5e8), (void*)fn_80206AE8, (void*)fn_80206A30, 0x24, 0x5);
    *(u32*)(pGroups + 0xbf4) = tmp35[2];
    *(u32*)(pGroups + 0xc18) = tmp34[2];
    *(u32*)(pGroups + 0xc3c) = tmp33[2];
    *(u32*)(pGroups + 0xc60) = tmp32[2];
    *(u32*)(pGroups + 0xbfc) = tmp35[4];
    *(u32*)(pGroups + 0xc00) = tmp35[5];
    *(u32*)(pGroups + 0xc04) = tmp35[6];
    *(u32*)(pGroups + 0xc08) = tmp35[7];
    *(u32*)(pGroups + 0xc0c) = tmp35[8];
    *(u32*)(pGroups + 0xc20) = tmp34[4];
    *(u32*)(pGroups + 0xc24) = tmp34[5];
    *(u32*)(pGroups + 0xc28) = tmp34[6];
    *(u32*)(pGroups + 0xc2c) = tmp34[7];
    *(u32*)(pGroups + 0xc30) = tmp34[8];
    *(u32*)(pGroups + 0xc44) = tmp33[4];
    *(u32*)(pGroups + 0xc48) = tmp33[5];
    *(u32*)(pGroups + 0xc4c) = tmp33[6];
    *(u32*)(pGroups + 0xc50) = tmp33[7];
    *(u32*)(pGroups + 0xc54) = tmp33[8];
    *(u32*)(pGroups + 0xc68) = tmp32[4];
    *(u32*)(pGroups + 0xc6c) = tmp32[5];
    *(u32*)(pGroups + 0xc70) = tmp32[6];
    *(u32*)(pGroups + 0xc74) = tmp32[7];
    *(u32*)(pGroups + 0xc78) = tmp32[8];
    *(u32*)(pGroups + 0xbf0) = *(u32*)(pGroups + 0xbc0);
    *(u32*)(pGroups + 0xbf4) = 0x0;
    *(u32*)(pGroups + 0xbf8) = *(u32*)(pGroups + 0xbc4);
    *(u32*)(pGroups + 0xc14) = *(u32*)(pGroups + 0xbc0);
    *(u32*)(pGroups + 0xc18) = 0x0;
    *(u32*)(pGroups + 0xc1c) = *(u32*)(pGroups + 0xbc4);
    *(u32*)(pGroups + 0xc38) = *(u32*)(pGroups + 0xbc0);
    *(u32*)(pGroups + 0xc3c) = 0x0;
    *(u32*)(pGroups + 0xc40) = *(u32*)(pGroups + 0xbc4);
    *(u32*)(pGroups + 0xc5c) = *(u32*)(pGroups + 0xbc0);
    *(u32*)(pGroups + 0xc60) = 0x0;
    *(u32*)(pGroups + 0xc64) = *(u32*)(pGroups + 0xbc4);
    fn_80206A30(tmp35, -0x1);
    fn_80206A30(tmp34, -0x1);
    fn_80206A30(tmp33, -0x1);
    fn_80206A30(tmp32, -0x1);
    __register_global_object((void*)(pGroups + 0x5e0), (void*)fn_802086DC, (void*)(pGroups - 0x54));
    fn_80206A70(tmp36, 0xa, 0x1);
    fn_80206A70(tmp37, 0xa, 0x0);
    fn_80206A70(tmp38, 0x7, 0x0);
    fn_80206A70(tmp39, 0x5, 0x0);
    *(u32*)(pGroups + 0xd38) = 0x2;
    *(u32*)(pGroups + 0xd3c) = 0x0;
    __construct_array((void*)(pGroups + 0x6a4), (void*)fn_80206AE8, (void*)fn_80206A30, 0x24, 0x5);
    *(u32*)(pGroups + 0xd6c) = tmp39[2];
    *(u32*)(pGroups + 0xd90) = tmp38[2];
    *(u32*)(pGroups + 0xdb4) = tmp37[2];
    *(u32*)(pGroups + 0xdd8) = tmp36[2];
    *(u32*)(pGroups + 0xd74) = tmp39[4];
    *(u32*)(pGroups + 0xd78) = tmp39[5];
    *(u32*)(pGroups + 0xd7c) = tmp39[6];
    *(u32*)(pGroups + 0xd80) = tmp39[7];
    *(u32*)(pGroups + 0xd84) = tmp39[8];
    *(u32*)(pGroups + 0xd98) = tmp38[4];
    *(u32*)(pGroups + 0xd9c) = tmp38[5];
    *(u32*)(pGroups + 0xda0) = tmp38[6];
    *(u32*)(pGroups + 0xda4) = tmp38[7];
    *(u32*)(pGroups + 0xda8) = tmp38[8];
    *(u32*)(pGroups + 0xdbc) = tmp37[4];
    *(u32*)(pGroups + 0xdc0) = tmp37[5];
    *(u32*)(pGroups + 0xdc4) = tmp37[6];
    *(u32*)(pGroups + 0xdc8) = tmp37[7];
    *(u32*)(pGroups + 0xdcc) = tmp37[8];
    *(u32*)(pGroups + 0xde0) = tmp36[4];
    *(u32*)(pGroups + 0xde4) = tmp36[5];
    *(u32*)(pGroups + 0xde8) = tmp36[6];
    *(u32*)(pGroups + 0xdec) = tmp36[7];
    *(u32*)(pGroups + 0xdf0) = tmp36[8];
    *(u32*)(pGroups + 0xd68) = *(u32*)(pGroups + 0xd38);
    *(u32*)(pGroups + 0xd6c) = 0x0;
    *(u32*)(pGroups + 0xd70) = *(u32*)(pGroups + 0xd3c);
    *(u32*)(pGroups + 0xd8c) = *(u32*)(pGroups + 0xd38);
    *(u32*)(pGroups + 0xd90) = 0x0;
    *(u32*)(pGroups + 0xd94) = *(u32*)(pGroups + 0xd3c);
    *(u32*)(pGroups + 0xdb0) = *(u32*)(pGroups + 0xd38);
    *(u32*)(pGroups + 0xdb4) = 0x0;
    *(u32*)(pGroups + 0xdb8) = *(u32*)(pGroups + 0xd3c);
    *(u32*)(pGroups + 0xdd4) = *(u32*)(pGroups + 0xd38);
    *(u32*)(pGroups + 0xdd8) = 0x0;
    *(u32*)(pGroups + 0xddc) = *(u32*)(pGroups + 0xd3c);
    fn_80206A30(tmp39, -0x1);
    fn_80206A30(tmp38, -0x1);
    fn_80206A30(tmp37, -0x1);
    fn_80206A30(tmp36, -0x1);
    __register_global_object((void*)(pGroups + 0x69c), (void*)fn_802086DC, (void*)(pGroups - 0x48));
    fn_80206AAC(tmp40, 0x7d0);
    fn_80206AAC(tmp41, 0x1388);
    fn_80206AAC(tmp42, 0x1d4c);
    fn_80206AAC(tmp43, 0x3a98);
    *(u32*)(pGroups + 0xeb0) = 0x2;
    *(u32*)(pGroups + 0xeb4) = 0x1;
    __construct_array((void*)(pGroups + 0x760), (void*)fn_80206AE8, (void*)fn_80206A30, 0x24, 0x5);
    *(u32*)(pGroups + 0xee4) = tmp43[2];
    *(u32*)(pGroups + 0xf08) = tmp42[2];
    *(u32*)(pGroups + 0xf2c) = tmp41[2];
    *(u32*)(pGroups + 0xf50) = tmp40[2];
    *(u32*)(pGroups + 0xeec) = tmp43[4];
    *(u32*)(pGroups + 0xef0) = tmp43[5];
    *(u32*)(pGroups + 0xef4) = tmp43[6];
    *(u32*)(pGroups + 0xef8) = tmp43[7];
    *(u32*)(pGroups + 0xefc) = tmp43[8];
    *(u32*)(pGroups + 0xf10) = tmp42[4];
    *(u32*)(pGroups + 0xf14) = tmp42[5];
    *(u32*)(pGroups + 0xf18) = tmp42[6];
    *(u32*)(pGroups + 0xf1c) = tmp42[7];
    *(u32*)(pGroups + 0xf20) = tmp42[8];
    *(u32*)(pGroups + 0xf34) = tmp41[4];
    *(u32*)(pGroups + 0xf38) = tmp41[5];
    *(u32*)(pGroups + 0xf3c) = tmp41[6];
    *(u32*)(pGroups + 0xf40) = tmp41[7];
    *(u32*)(pGroups + 0xf44) = tmp41[8];
    *(u32*)(pGroups + 0xf58) = tmp40[4];
    *(u32*)(pGroups + 0xf5c) = tmp40[5];
    *(u32*)(pGroups + 0xf60) = tmp40[6];
    *(u32*)(pGroups + 0xf64) = tmp40[7];
    *(u32*)(pGroups + 0xf68) = tmp40[8];
    *(u32*)(pGroups + 0xee0) = *(u32*)(pGroups + 0xeb0);
    *(u32*)(pGroups + 0xee4) = 0x0;
    *(u32*)(pGroups + 0xee8) = *(u32*)(pGroups + 0xeb4);
    *(u32*)(pGroups + 0xf04) = *(u32*)(pGroups + 0xeb0);
    *(u32*)(pGroups + 0xf08) = 0x0;
    *(u32*)(pGroups + 0xf0c) = *(u32*)(pGroups + 0xeb4);
    *(u32*)(pGroups + 0xf28) = *(u32*)(pGroups + 0xeb0);
    *(u32*)(pGroups + 0xf2c) = 0x0;
    *(u32*)(pGroups + 0xf30) = *(u32*)(pGroups + 0xeb4);
    *(u32*)(pGroups + 0xf4c) = *(u32*)(pGroups + 0xeb0);
    *(u32*)(pGroups + 0xf50) = 0x0;
    *(u32*)(pGroups + 0xf54) = *(u32*)(pGroups + 0xeb4);
    fn_80206A30(tmp43, -0x1);
    fn_80206A30(tmp42, -0x1);
    fn_80206A30(tmp41, -0x1);
    fn_80206A30(tmp40, -0x1);
    __register_global_object((void*)(pGroups + 0x758), (void*)fn_802086DC, (void*)(pGroups - 0x3c));
    fn_80206AAC(tmp44, 0x320);
    fn_80206AAC(tmp45, 0x258);
    fn_80206AAC(tmp46, 0x190);
    fn_80206AAC(tmp47, 0xc8);
    *(u32*)(pGroups + 0x1028) = 0x2;
    *(u32*)(pGroups + 0x102c) = 0x2;
    __construct_array((void*)(pGroups + 0x81c), (void*)fn_80206AE8, (void*)fn_80206A30, 0x24, 0x5);
    *(u32*)(pGroups + 0x105c) = tmp47[2];
    *(u32*)(pGroups + 0x1080) = tmp46[2];
    *(u32*)(pGroups + 0x10a4) = tmp45[2];
    *(u32*)(pGroups + 0x10c8) = tmp44[2];
    *(u32*)(pGroups + 0x1064) = tmp47[4];
    *(u32*)(pGroups + 0x1068) = tmp47[5];
    *(u32*)(pGroups + 0x106c) = tmp47[6];
    *(u32*)(pGroups + 0x1070) = tmp47[7];
    *(u32*)(pGroups + 0x1074) = tmp47[8];
    *(u32*)(pGroups + 0x1088) = tmp46[4];
    *(u32*)(pGroups + 0x108c) = tmp46[5];
    *(u32*)(pGroups + 0x1090) = tmp46[6];
    *(u32*)(pGroups + 0x1094) = tmp46[7];
    *(u32*)(pGroups + 0x1098) = tmp46[8];
    *(u32*)(pGroups + 0x10ac) = tmp45[4];
    *(u32*)(pGroups + 0x10b0) = tmp45[5];
    *(u32*)(pGroups + 0x10b4) = tmp45[6];
    *(u32*)(pGroups + 0x10b8) = tmp45[7];
    *(u32*)(pGroups + 0x10bc) = tmp45[8];
    *(u32*)(pGroups + 0x10d0) = tmp44[4];
    *(u32*)(pGroups + 0x10d4) = tmp44[5];
    *(u32*)(pGroups + 0x10d8) = tmp44[6];
    *(u32*)(pGroups + 0x10dc) = tmp44[7];
    *(u32*)(pGroups + 0x10e0) = tmp44[8];
    *(u32*)(pGroups + 0x1058) = *(u32*)(pGroups + 0x1028);
    *(u32*)(pGroups + 0x105c) = 0x0;
    *(u32*)(pGroups + 0x1060) = *(u32*)(pGroups + 0x102c);
    *(u32*)(pGroups + 0x107c) = *(u32*)(pGroups + 0x1028);
    *(u32*)(pGroups + 0x1080) = 0x0;
    *(u32*)(pGroups + 0x1084) = *(u32*)(pGroups + 0x102c);
    *(u32*)(pGroups + 0x10a0) = *(u32*)(pGroups + 0x1028);
    *(u32*)(pGroups + 0x10a4) = 0x0;
    *(u32*)(pGroups + 0x10a8) = *(u32*)(pGroups + 0x102c);
    *(u32*)(pGroups + 0x10c4) = *(u32*)(pGroups + 0x1028);
    *(u32*)(pGroups + 0x10c8) = 0x0;
    *(u32*)(pGroups + 0x10cc) = *(u32*)(pGroups + 0x102c);
    fn_80206A30(tmp47, -0x1);
    fn_80206A30(tmp46, -0x1);
    fn_80206A30(tmp45, -0x1);
    fn_80206A30(tmp44, -0x1);
    __register_global_object((void*)(pGroups + 0x814), (void*)fn_802086DC, (void*)(pGroups - 0x30));
    fn_80206AAC(tmp48, 0x28);
    fn_80206AAC(tmp49, 0x23);
    fn_80206AAC(tmp50, 0x1a);
    fn_80206AAC(tmp51, 0xf);
    *(u32*)(pGroups + 0x11a4) = 0x0;
    *(u32*)(pGroups + 0x11a0) = 0x3;
    __construct_array((void*)(pGroups + 0x8d8), (void*)fn_80206AE8, (void*)fn_80206A30, 0x24, 0x5);
    *(u32*)(pGroups + 0x11d4) = tmp51[2];
    *(u32*)(pGroups + 0x11f8) = tmp50[2];
    *(u32*)(pGroups + 0x121c) = tmp49[2];
    *(u32*)(pGroups + 0x1240) = tmp48[2];
    *(u32*)(pGroups + 0x11dc) = tmp51[4];
    *(u32*)(pGroups + 0x11e0) = tmp51[5];
    *(u32*)(pGroups + 0x11e4) = tmp51[6];
    *(u32*)(pGroups + 0x11e8) = tmp51[7];
    *(u32*)(pGroups + 0x11ec) = tmp51[8];
    *(u32*)(pGroups + 0x1200) = tmp50[4];
    *(u32*)(pGroups + 0x1204) = tmp50[5];
    *(u32*)(pGroups + 0x1208) = tmp50[6];
    *(u32*)(pGroups + 0x120c) = tmp50[7];
    *(u32*)(pGroups + 0x1210) = tmp50[8];
    *(u32*)(pGroups + 0x1224) = tmp49[4];
    *(u32*)(pGroups + 0x1228) = tmp49[5];
    *(u32*)(pGroups + 0x122c) = tmp49[6];
    *(u32*)(pGroups + 0x1230) = tmp49[7];
    *(u32*)(pGroups + 0x1234) = tmp49[8];
    *(u32*)(pGroups + 0x1248) = tmp48[4];
    *(u32*)(pGroups + 0x124c) = tmp48[5];
    *(u32*)(pGroups + 0x1250) = tmp48[6];
    *(u32*)(pGroups + 0x1254) = tmp48[7];
    *(u32*)(pGroups + 0x1258) = tmp48[8];
    *(u32*)(pGroups + 0x11d0) = *(u32*)(pGroups + 0x11a0);
    *(u32*)(pGroups + 0x11d4) = 0x0;
    *(u32*)(pGroups + 0x11d8) = *(u32*)(pGroups + 0x11a4);
    *(u32*)(pGroups + 0x11f4) = *(u32*)(pGroups + 0x11a0);
    *(u32*)(pGroups + 0x11f8) = 0x0;
    *(u32*)(pGroups + 0x11fc) = *(u32*)(pGroups + 0x11a4);
    *(u32*)(pGroups + 0x1218) = *(u32*)(pGroups + 0x11a0);
    *(u32*)(pGroups + 0x121c) = 0x0;
    *(u32*)(pGroups + 0x1220) = *(u32*)(pGroups + 0x11a4);
    *(u32*)(pGroups + 0x123c) = *(u32*)(pGroups + 0x11a0);
    *(u32*)(pGroups + 0x1240) = 0x0;
    *(u32*)(pGroups + 0x1244) = *(u32*)(pGroups + 0x11a4);
    fn_80206A30(tmp51, -0x1);
    fn_80206A30(tmp50, -0x1);
    fn_80206A30(tmp49, -0x1);
    fn_80206A30(tmp48, -0x1);
    __register_global_object((void*)(pGroups + 0x8d0), (void*)fn_802086DC, (void*)(pGroups - 0x24));
    fn_80206AAC(tmp52, 0x55);
    fn_80206AAC(tmp53, 0x50);
    fn_80206AAC(tmp54, 0x41);
    fn_80206AAC(tmp55, 0x32);
    *(u32*)(pGroups + 0x1318) = 0x3;
    *(u32*)(pGroups + 0x131c) = 0x1;
    __construct_array((void*)(pGroups + 0x994), (void*)fn_80206AE8, (void*)fn_80206A30, 0x24, 0x5);
    *(u32*)(pGroups + 0x134c) = tmp55[2];
    *(u32*)(pGroups + 0x1370) = tmp54[2];
    *(u32*)(pGroups + 0x1394) = tmp53[2];
    *(u32*)(pGroups + 0x13b8) = tmp52[2];
    *(u32*)(pGroups + 0x1354) = tmp55[4];
    *(u32*)(pGroups + 0x1358) = tmp55[5];
    *(u32*)(pGroups + 0x135c) = tmp55[6];
    *(u32*)(pGroups + 0x1360) = tmp55[7];
    *(u32*)(pGroups + 0x1364) = tmp55[8];
    *(u32*)(pGroups + 0x1378) = tmp54[4];
    *(u32*)(pGroups + 0x137c) = tmp54[5];
    *(u32*)(pGroups + 0x1380) = tmp54[6];
    *(u32*)(pGroups + 0x1384) = tmp54[7];
    *(u32*)(pGroups + 0x1388) = tmp54[8];
    *(u32*)(pGroups + 0x139c) = tmp53[4];
    *(u32*)(pGroups + 0x13a0) = tmp53[5];
    *(u32*)(pGroups + 0x13a4) = tmp53[6];
    *(u32*)(pGroups + 0x13a8) = tmp53[7];
    *(u32*)(pGroups + 0x13ac) = tmp53[8];
    *(u32*)(pGroups + 0x13c0) = tmp52[4];
    *(u32*)(pGroups + 0x13c4) = tmp52[5];
    *(u32*)(pGroups + 0x13c8) = tmp52[6];
    *(u32*)(pGroups + 0x13cc) = tmp52[7];
    *(u32*)(pGroups + 0x13d0) = tmp52[8];
    *(u32*)(pGroups + 0x1348) = *(u32*)(pGroups + 0x1318);
    *(u32*)(pGroups + 0x134c) = 0x0;
    *(u32*)(pGroups + 0x1350) = *(u32*)(pGroups + 0x131c);
    *(u32*)(pGroups + 0x136c) = *(u32*)(pGroups + 0x1318);
    *(u32*)(pGroups + 0x1370) = 0x0;
    *(u32*)(pGroups + 0x1374) = *(u32*)(pGroups + 0x131c);
    *(u32*)(pGroups + 0x1390) = *(u32*)(pGroups + 0x1318);
    *(u32*)(pGroups + 0x1394) = 0x0;
    *(u32*)(pGroups + 0x1398) = *(u32*)(pGroups + 0x131c);
    *(u32*)(pGroups + 0x13b4) = *(u32*)(pGroups + 0x1318);
    *(u32*)(pGroups + 0x13b8) = 0x0;
    *(u32*)(pGroups + 0x13bc) = *(u32*)(pGroups + 0x131c);
    fn_80206A30(tmp55, -0x1);
    fn_80206A30(tmp54, -0x1);
    fn_80206A30(tmp53, -0x1);
    fn_80206A30(tmp52, -0x1);
    __register_global_object((void*)(pGroups + 0x98c), (void*)fn_802086DC, (void*)(pGroups - 0x18));
    fn_80206AAC(tmp56, 0x46);
    fn_80206AAC(tmp57, 0x3c);
    fn_80206AAC(tmp58, 0x2d);
    fn_80206AAC(tmp59, 0x1e);
    *(u32*)(pGroups + 0x1490) = 0x3;
    *(u32*)(pGroups + 0x1494) = 0x2;
    __construct_array((void*)(pGroups + 0xa50), (void*)fn_80206AE8, (void*)fn_80206A30, 0x24, 0x5);
    *(u32*)(pGroups + 0x14c4) = tmp59[2];
    *(u32*)(pGroups + 0x14e8) = tmp58[2];
    *(u32*)(pGroups + 0x150c) = tmp57[2];
    *(u32*)(pGroups + 0x1530) = tmp56[2];
    *(u32*)(pGroups + 0x14cc) = tmp59[4];
    *(u32*)(pGroups + 0x14d0) = tmp59[5];
    *(u32*)(pGroups + 0x14d4) = tmp59[6];
    *(u32*)(pGroups + 0x14d8) = tmp59[7];
    *(u32*)(pGroups + 0x14dc) = tmp59[8];
    *(u32*)(pGroups + 0x14f0) = tmp58[4];
    *(u32*)(pGroups + 0x14f4) = tmp58[5];
    *(u32*)(pGroups + 0x14f8) = tmp58[6];
    *(u32*)(pGroups + 0x14fc) = tmp58[7];
    *(u32*)(pGroups + 0x1500) = tmp58[8];
    *(u32*)(pGroups + 0x1514) = tmp57[4];
    *(u32*)(pGroups + 0x1518) = tmp57[5];
    *(u32*)(pGroups + 0x151c) = tmp57[6];
    *(u32*)(pGroups + 0x1520) = tmp57[7];
    *(u32*)(pGroups + 0x1524) = tmp57[8];
    *(u32*)(pGroups + 0x1538) = tmp56[4];
    *(u32*)(pGroups + 0x153c) = tmp56[5];
    *(u32*)(pGroups + 0x1540) = tmp56[6];
    *(u32*)(pGroups + 0x1544) = tmp56[7];
    *(u32*)(pGroups + 0x1548) = tmp56[8];
    *(u32*)(pGroups + 0x14c0) = *(u32*)(pGroups + 0x1490);
    *(u32*)(pGroups + 0x14c4) = 0x0;
    *(u32*)(pGroups + 0x14c8) = *(u32*)(pGroups + 0x1494);
    *(u32*)(pGroups + 0x14e4) = *(u32*)(pGroups + 0x1490);
    *(u32*)(pGroups + 0x14e8) = 0x0;
    *(u32*)(pGroups + 0x14ec) = *(u32*)(pGroups + 0x1494);
    *(u32*)(pGroups + 0x1508) = *(u32*)(pGroups + 0x1490);
    *(u32*)(pGroups + 0x150c) = 0x0;
    *(u32*)(pGroups + 0x1510) = *(u32*)(pGroups + 0x1494);
    *(u32*)(pGroups + 0x152c) = *(u32*)(pGroups + 0x1490);
    *(u32*)(pGroups + 0x1530) = 0x0;
    *(u32*)(pGroups + 0x1534) = *(u32*)(pGroups + 0x1494);
    fn_80206A30(tmp59, -0x1);
    fn_80206A30(tmp58, -0x1);
    fn_80206A30(tmp57, -0x1);
    fn_80206A30(tmp56, -0x1);
    __register_global_object((void*)(pGroups + 0xa48), (void*)fn_802086DC, (void*)(pGroups - 0xc));
}

// TODO(fork): 96.15% scheduling: the result init is scheduled before the first
// key load where retail keeps it between the two.

/**
 * @brief Looks up this entry in the key-frame table and builds its key
 *
 * @param pObj Entry with the key to look up
 * @return Index of the matching key-frame entry, or 4 when none matched
 */
extern "C" s32 fn_80206E1C(Unk80206A70* pObj) {
    s32 key0 = pObj->mKey.mUnk0;
    s32 key8 = pObj->mKey.mUnk8;
    s32 result = 4;

    Unk80206A70 local;
    fn_80206AE8(&local);

    s32 i = 0;
    Unk80206CA8Src* pSrc = lbl_804A54FC;
    for (; i < 15; i++, pSrc++) {
        if (pSrc->field_0x0 == key0 && pSrc->field_0x4 == key8) {
            for (s32 j = 1; j <= 4; j++) {
                Unk80206A70 entry;
                fn_80206CA8(&entry, pSrc, j);
                s32 found = fn_80206670(pObj, &entry, &local);
                fn_80206A30(&entry, -1);
                if (found != 0) {
                    result = j - 1;
                    break;
                }
            }
        }
    }

    fn_80206A30(&local, -1);
    return result;
}
