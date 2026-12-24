#include <Pack/types_pack.h>

#include <egg/gfxe.h>

#include <nw4r/math.h>

#include <revolution/MTX.h>

// Declarations of data defined in this unit
nw4r::math::VEC3 lbl_804A4750(0.0f, -1.0f, 0.0f);
extern "C" const GXColor lbl_804A4760[4] = { EGG::DrawGX::RED, EGG::DrawGX::GREEN, EGG::DrawGX::BLUE, EGG::DrawGX::ORANGE };
extern "C" u8 lbl_804BDC18[8];


// Declarations of functions defined in other units
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 size, u32 count);

struct RPUtlByteRing;

struct RPUtlByteRingVtbl {
    u32 unk00;                                          // at 0x00
    u32 unk04;                                          // at 0x04
    void (*destroy)(RPUtlByteRing*, int);                // at 0x08
    void (*clear)(RPUtlByteRing*);                       // at 0x0C
    void (*push)(RPUtlByteRing*, u8* pValue);            // at 0x10
    void (*set)(RPUtlByteRing*, u8* pValue, u32 index);  // at 0x14
    void (*average)(RPUtlByteRing*, u8* pOut, u32 count); // at 0x18
    void (*zero)(RPUtlByteRing*, u8* pOut);              // at 0x1C
    u8* (*get)(RPUtlByteRing*, u32 index);               // at 0x20
    u32 (*getCount)(RPUtlByteRing*);                     // at 0x24
    void (*setCapacity)(RPUtlByteRing*, u32 capacity);   // at 0x28
    u32 (*getCapacity)(RPUtlByteRing*);                  // at 0x2C
    u32 (*getIndex)(RPUtlByteRing*);                     // at 0x30
};

struct RPUtlVecRing;

struct RPUtlVecRingVtbl {
    u32 unk00;                                          // at 0x00
    u32 unk04;                                          // at 0x04
    void (*destroy)(RPUtlVecRing*, int);                 // at 0x08
    void (*clear)(RPUtlVecRing*);                        // at 0x0C
    void (*push)(RPUtlVecRing*, nw4r::math::VEC3* pValue); // at 0x10
    void (*set)(RPUtlVecRing*, nw4r::math::VEC3* pValue,
                u32 index);                             // at 0x14
    void (*average)(RPUtlVecRing*, nw4r::math::VEC3* pOut,
                    u32 count);                         // at 0x18
    void (*zero)(RPUtlVecRing*, nw4r::math::VEC3* pOut); // at 0x1C
    nw4r::math::VEC3* (*get)(RPUtlVecRing*, u32 index);  // at 0x20
    u32 (*getCount)(RPUtlVecRing*);                      // at 0x24
    void (*setCapacity)(RPUtlVecRing*, u32 capacity);    // at 0x28
    u32 (*getCapacity)(RPUtlVecRing*);                   // at 0x2C
    u32 (*getIndex)(RPUtlVecRing*);                      // at 0x30
};

struct RPUtlAccAnalyzer;
struct RPUtlAccAnalyzerBase {
    u8 pad[0x40];
};

// TODO(fork): the analyzer's four slots, seen through the table its object
// keeps at 0x40. Declaring them on the analyzer itself is the real class, but
// this compiler inlines the constructor of any class of this unit into the
// analyzer's own, which costs fn_801BB3EC its match, and calling a slot through
// mpVtbl instead of through this view costs fn_801BB328 5%.
struct RPUtlAccAnalyzerVirt : RPUtlAccAnalyzerBase {
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
};

struct RPUtlAccAnalyzerVtbl {
    u32 unk00;                                       // at 0x00
    u32 unk04;                                       // at 0x04
    void (*destroy)(RPUtlAccAnalyzer*, int);          // at 0x08
    void (*unk0C)(RPUtlAccAnalyzer*);                 // at 0x0C
    void (*update)(RPUtlAccAnalyzer*);                // at 0x10
    void (*unk14)(RPUtlAccAnalyzer*);                 // at 0x14
};

extern "C" const RPUtlByteRingVtbl lbl_803C1760;
extern "C" const RPUtlVecRingVtbl lbl_803C1794;
extern "C" const RPUtlAccAnalyzerVtbl lbl_803C1748;

/**
 * @brief Ring buffer of bytes
 */
struct RPUtlByteRing {
    u32 mCount;                    // at 0x00
    u32 mCapacity;                 // at 0x04
    u8* mpEntries;                 // at 0x08
    u32 mIndex;                    // at 0x0C
    const RPUtlByteRingVtbl* mpVtbl; // at 0x10
};

/**
 * @brief Ring buffer of vectors
 */
struct RPUtlVecRing {
    u32 mCount;                    // at 0x00
    u32 mCapacity;                 // at 0x04
    nw4r::math::VEC3* mpEntries;    // at 0x08
    u32 mIndex;                    // at 0x0C
    const RPUtlVecRingVtbl* mpVtbl; // at 0x10
};

/**
 * @brief Plain data shared by the ring buffers
 */
struct RPUtlRingData {
    u32 mCount;     // at 0x00
    u32 mCapacity;  // at 0x04
    void* mpEntries; // at 0x08
    u32 mIndex;     // at 0x0C
};

/**
 * @brief Virtual interface of the vector ring buffer
 */
struct RPUtlVecRingVirt : RPUtlRingData {
    virtual void v08() = 0;                         // at 0x08
    virtual void clear() = 0;                        // at 0x0C
    virtual void push(nw4r::math::VEC3* pValue) = 0; // at 0x10
    virtual void v14() = 0;                          // at 0x14
    virtual void average(nw4r::math::VEC3* pOut, u32 count) = 0; // at 0x18
    virtual void zero(nw4r::math::VEC3* pOut) = 0;   // at 0x1C
    virtual nw4r::math::VEC3* get(u32 index) = 0;    // at 0x20
};

/**
 * @brief Virtual interface of the byte ring buffer
 */
struct RPUtlByteRingVirt : RPUtlRingData {
    virtual void v08() = 0;                   // at 0x08
    virtual void clear() = 0;                 // at 0x0C
    virtual void push(u8* pValue) = 0;        // at 0x10
    virtual void v14() = 0;                   // at 0x14
    virtual void average(u8* pOut, u32 count) = 0; // at 0x18
    virtual void zero(u8* pOut) = 0;          // at 0x1C
    virtual u8* get(u32 index) = 0;           // at 0x20
};

/**
 * @brief Acceleration analyzer
 */
struct RPUtlAccAnalyzer {
    u16 mNum;                       // at 0x00
    f32 mBlend0;                    // at 0x04
    f32 mBlend1;                    // at 0x08
    RPUtlVecRing* mpRing0;          // at 0x0C
    RPUtlVecRing* mpRing1;          // at 0x10
    RPUtlByteRing* mpByteRing;      // at 0x14
    nw4r::math::VEC3 mPos;          // at 0x18
    nw4r::math::VEC3 mPrevPos;      // at 0x24
    nw4r::math::VEC3 mDelta;        // at 0x30
    f32 mMag;                      // at 0x3C
    const RPUtlAccAnalyzerVtbl* mpVtbl; // at 0x40
};

// Declarations of functions defined in this unit
extern "C" RPUtlVecRing* fn_801BB57C(RPUtlVecRing* pRing, u32 count) DECOMP_DONT_INLINE;
extern "C" RPUtlByteRing* fn_801BB4A8(RPUtlByteRing* pRing, u32 size) DECOMP_DONT_INLINE;

/**
 * @brief Blends a point and its change into the last tracked ones
 *
 * @param pAnalyzer Analyzer
 * @param p0 Last position
 * @param p1 Last change of position
 * @param[out] delta New change of position
 * @param[out] pos New position
 * @param x X position
 * @param y Y position
 * @param z Z position
 */
// fabricated
static inline void Blend(RPUtlAccAnalyzer* pAnalyzer,
                         const nw4r::math::VEC3* p0,
                         const nw4r::math::VEC3* p1, nw4r::math::VEC3& delta,
                         nw4r::math::VEC3& pos, f32 x, f32 y, f32 z) {
    f32 dz = z - p0->z;
    f32 dy = y - p0->y;
    f32 dx = x - p0->x;
    delta.z = dz;
    delta.x = dx;
    delta.y = dy;

    f32 blend0 = pAnalyzer->mBlend0;
    f32 pz = p0->z * (1.0f - blend0) + z * blend0;
    f32 py = p0->y * (1.0f - blend0) + y * blend0;
    f32 px = p0->x * (1.0f - blend0) + x * blend0;
    pos.x = px;
    pos.y = py;
    pos.z = pz;

    delta.x = p1->x * (1.0f - pAnalyzer->mBlend1) + delta.x * pAnalyzer->mBlend1;
    delta.y = p1->y * (1.0f - pAnalyzer->mBlend1) + delta.y * pAnalyzer->mBlend1;
    delta.z = p1->z * (1.0f - pAnalyzer->mBlend1) + delta.z * pAnalyzer->mBlend1;
}

/**
 * @brief Blends the specified point into the tracked state
 */
extern "C" void fn_801BAF60(RPUtlAccAnalyzer* pAnalyzer, f32 x, f32 y, f32 z) {
    nw4r::math::VEC3* p0 = ((RPUtlVecRingVirt*)pAnalyzer->mpRing0)->get(0);
    nw4r::math::VEC3* p1 = ((RPUtlVecRingVirt*)pAnalyzer->mpRing1)->get(0);

    nw4r::math::VEC3 delta;
    nw4r::math::VEC3 pos;

    Blend(pAnalyzer, p0, p1, delta, pos, x, y, z);

    ((RPUtlVecRingVirt*)pAnalyzer->mpRing1)->push(&delta);
    ((RPUtlVecRingVirt*)pAnalyzer->mpRing0)->push(&pos);
    ((RPUtlByteRingVirt*)pAnalyzer->mpByteRing)->push(lbl_804BDC18);
}

/**
 * @brief Pushes a byte into the ring buffer
 */
extern "C" void fn_801BB0F0(RPUtlByteRing* pRing, const u8* pValue) {
    pRing->mIndex = (pRing->mIndex + 1) % pRing->mCapacity;
    pRing->mpEntries[pRing->mIndex] = *pValue;
}

/**
 * @brief Pushes a vector into the ring buffer
 */
extern "C" void fn_801BB11C(RPUtlVecRing* pRing,
                            const nw4r::math::VEC3* pValue) {
    pRing->mIndex = (pRing->mIndex + 1) % pRing->mCapacity;
    nw4r::math::VEC3* pEntry = &pRing->mpEntries[pRing->mIndex];
    pEntry->x = pValue->x;
    pEntry->y = pValue->y;
    pEntry->z = pValue->z;
}

/**
 * @brief Gets the vector at the specified age
 */
extern "C" nw4r::math::VEC3* fn_801BB160(RPUtlVecRing* pRing, u32 index) {
    u32 i = pRing->mIndex - index +
             (index > pRing->mIndex ? pRing->mCapacity : 0);
    return &pRing->mpEntries[i];
}

// TODO(fork): 87.35% registers: FPR colouring and paired-single statement order in the delta block
/**
 * @brief Updates the tracked position
 */
extern "C" void fn_801BB190(RPUtlAccAnalyzer* pAnalyzer) {
    ((RPUtlVecRingVirt*)pAnalyzer->mpRing0)
        ->average(&pAnalyzer->mPos, pAnalyzer->mNum);

    nw4r::math::VEC3Sub(&pAnalyzer->mDelta, &pAnalyzer->mPos,
                        &pAnalyzer->mPrevPos);

    pAnalyzer->mPrevPos.x = pAnalyzer->mPos.x;
    pAnalyzer->mPrevPos.y = pAnalyzer->mPos.y;
    pAnalyzer->mPrevPos.z = pAnalyzer->mPos.z;

    pAnalyzer->mMag = PSVECMag((const Vec*)&pAnalyzer->mDelta);
}

/**
 * @brief Averages the vectors in the ring buffer
 */
extern "C" void fn_801BB218(RPUtlVecRing* pRing, nw4r::math::VEC3* pOut,
                           u32 count) {
    ((RPUtlVecRingVirt*)pRing)->zero(pOut);

    for (int i = 0; i < (int)count; i++) {
        nw4r::math::VEC3* pEntry = ((RPUtlVecRingVirt*)pRing)->get(i);
        pOut->x += pEntry->x;
        pOut->y += pEntry->y;
        pOut->z += pEntry->z;
    }

    f32 scale = 1.0f / (f32)count;
    pOut->x *= scale;
    pOut->y *= scale;
    pOut->z *= scale;
}

/**
 * @brief Zeroes the specified vector
 */
extern "C" void fn_801BB310(RPUtlVecRing*, nw4r::math::VEC3* pOut) {
    pOut->x = pOut->y = pOut->z = 0.0f;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_801BB324(RPUtlAccAnalyzer*) {}

/**
 * @brief Resets the analyzer
 */
extern "C" void fn_801BB328(RPUtlAccAnalyzer* pAnalyzer) {
    ((RPUtlVecRingVirt*)pAnalyzer->mpRing0)->clear();
    ((RPUtlVecRingVirt*)pAnalyzer->mpRing1)->clear();
    ((RPUtlByteRingVirt*)pAnalyzer->mpByteRing)->clear();

    pAnalyzer->mDelta = lbl_804A4750;
    pAnalyzer->mPos = pAnalyzer->mDelta;
    pAnalyzer->mPrevPos = lbl_804A4750;

    pAnalyzer->mMag = 0.0f;
    ((RPUtlAccAnalyzerVirt*)pAnalyzer)->unk14();
}

/**
 * @brief Constructor
 */
extern "C" RPUtlAccAnalyzer* fn_801BB3EC(RPUtlAccAnalyzer* pAnalyzer,
                                         u32 size) {
    pAnalyzer->mpRing0 = NULL;
    pAnalyzer->mpVtbl = &lbl_803C1748;
    pAnalyzer->mpRing1 = NULL;
    pAnalyzer->mpByteRing = NULL;

    RPUtlVecRing* pRing0;
    if ((pRing0 = (RPUtlVecRing*)::operator new(sizeof(RPUtlVecRing))) != NULL) {
        pRing0 = fn_801BB57C(pRing0, size);
    }
    pAnalyzer->mpRing0 = pRing0;

    RPUtlVecRing* pRing1;
    if ((pRing1 = (RPUtlVecRing*)::operator new(sizeof(RPUtlVecRing))) != NULL) {
        pRing1 = fn_801BB57C(pRing1, size);
    }
    pAnalyzer->mpRing1 = pRing1;

    RPUtlByteRing* pByteRing;
    if ((pByteRing = (RPUtlByteRing*)::operator new(sizeof(RPUtlByteRing))) != NULL) {
        pByteRing = fn_801BB4A8(pByteRing, size);
    }
    pAnalyzer->mpByteRing = pByteRing;

    pAnalyzer->mNum = 2;
    pAnalyzer->mBlend0 = 0.2f;
    pAnalyzer->mBlend1 = 0.2f;

    return pAnalyzer;
}

/**
 * @brief Constructor for the byte ring buffer
 */
extern "C" RPUtlByteRing* fn_801BB4A8(RPUtlByteRing* pRing, u32 size) DECOMP_DONT_INLINE {
    pRing->mpVtbl = &lbl_803C1760;
    pRing->mCount = size;
    pRing->mCapacity = size;
    pRing->mpEntries = NULL;
    pRing->mIndex = 0;
    pRing->mpEntries = new u8[size];
    return pRing;
}

/**
 * @brief Clears the vector ring buffer
 */
extern "C" void fn_801BB500(RPUtlVecRing* pRing) {
    for (u32 i = 0; i < pRing->mCount; i++) {
        ((RPUtlVecRingVirt*)pRing)->zero(&pRing->mpEntries[i]);
    }
    pRing->mIndex = 0;
}

/**
 * @brief Constructor for the vector ring buffer
 */
extern "C" RPUtlVecRing* fn_801BB57C(RPUtlVecRing* pRing, u32 count) DECOMP_DONT_INLINE {
    pRing->mpVtbl = &lbl_803C1794;
    pRing->mCount = count;
    pRing->mCapacity = count;
    pRing->mpEntries = NULL;
    pRing->mIndex = 0;
    pRing->mpEntries = new nw4r::math::VEC3[count];
    return pRing;
}

/**
 * @brief Clears the byte ring buffer
 */
extern "C" void fn_801BB5FC(RPUtlByteRing* pRing) {
    for (u32 i = 0; i < pRing->mCount; i++) {
        ((RPUtlByteRingVirt*)pRing)->zero(&pRing->mpEntries[i]);
    }
    pRing->mIndex = 0;
}

/**
 * @brief Zeroes the specified byte
 */
extern "C" void fn_801BB668(RPUtlByteRing*, u8* pOut) {
    *pOut = 0;
}

/**
 * @brief Destructor
 */
extern "C" void* fn_801BB674(RPUtlAccAnalyzer* pAnalyzer, int flag) {
    if (pAnalyzer != NULL && flag > 0) {
        ::operator delete(pAnalyzer);
    }
    return pAnalyzer;
}

/**
 * @brief Destructor
 */
extern "C" void* fn_801BB6B4(RPUtlByteRing* pRing, int flag) {
    if (pRing != NULL && flag > 0) {
        ::operator delete(pRing);
    }
    return pRing;
}

/**
 * @brief Gets the current index
 */
extern "C" u32 fn_801BB6F4(RPUtlVecRing* pRing) {
    return pRing->mIndex;
}

/**
 * @brief Gets the capacity
 */
extern "C" u32 fn_801BB6FC(RPUtlVecRing* pRing) {
    return pRing->mCapacity;
}

/**
 * @brief Sets the capacity
 */
extern "C" void fn_801BB704(RPUtlVecRing* pRing, u32 capacity) {
    pRing->mCapacity = capacity;
}

/**
 * @brief Gets the count
 */
extern "C" u32 fn_801BB70C(RPUtlVecRing* pRing) {
    return pRing->mCount;
}

/**
 * @brief Sets the vector at the specified age
 */
extern "C" void fn_801BB714(RPUtlVecRing* pRing, const nw4r::math::VEC3* pValue,
                           u32 index) {
    nw4r::math::VEC3* pEntries = pRing->mpEntries;
    u32 i = pRing->mIndex - index +
            (index > pRing->mIndex ? pRing->mCapacity : 0);
    nw4r::math::VEC3* pEntry = &pEntries[i];
    f32 z = pValue->z;
    f32 y = pValue->y;
    f32 x = pValue->x;
    pEntry->x = x;
    pEntry->y = y;
    pEntry->z = z;
}

/**
 * @brief Destructor
 */
extern "C" void* fn_801BB75C(RPUtlVecRing* pRing, int flag) {
    if (pRing != NULL && flag > 0) {
        ::operator delete(pRing);
    }
    return pRing;
}

/**
 * @brief Gets the current index
 */
extern "C" u32 fn_801BB79C(RPUtlByteRing* pRing) {
    return pRing->mIndex;
}

/**
 * @brief Gets the capacity
 */
extern "C" u32 fn_801BB7A4(RPUtlByteRing* pRing) {
    return pRing->mCapacity;
}

/**
 * @brief Sets the capacity
 */
extern "C" void fn_801BB7AC(RPUtlByteRing* pRing, u32 capacity) {
    pRing->mCapacity = capacity;
}

/**
 * @brief Gets the count
 */
extern "C" u32 fn_801BB7B4(RPUtlByteRing* pRing) {
    return pRing->mCount;
}

/**
 * @brief Gets the byte at the specified age
 */
extern "C" u8* fn_801BB7BC(RPUtlByteRing* pRing, u32 index) {
    u32 i = pRing->mIndex - index +
             (index > pRing->mIndex ? pRing->mCapacity : 0);
    return &pRing->mpEntries[i];
}

/**
 * @brief Averages the bytes in the ring buffer
 */
extern "C" void fn_801BB7E8(RPUtlByteRing* pRing, u8* pOut, u32 count) {
    ((RPUtlByteRingVirt*)pRing)->zero(pOut);

    for (int i = 0; i < (int)count; i++) {
        u8 entry = *((RPUtlByteRingVirt*)pRing)->get(i);
        *pOut = *pOut + entry;
    }

    *pOut = (u8)((f32)*pOut / (f32)count);
}

/**
 * @brief Sets the byte at the specified age
 */
extern "C" void fn_801BB8BC(RPUtlByteRing* pRing, u8* pValue, u32 index) {
    u32 i = pRing->mIndex - index +
             (index > pRing->mIndex ? pRing->mCapacity : 0);
    pRing->mpEntries[i] = *pValue;
}
