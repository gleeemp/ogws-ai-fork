#include <Pack/types_pack.h>

#include <math.h>

// The functions below are in the reverse of their address order: this compiler emits a file's
// functions in reverse source order (docs/linking.md).

/**
 * @brief Three-component vector of the collision data
 */
struct KclVec {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

/**
 * @brief One prism of the collision data: a triangle extruded along its face normal
 */
struct KclPrism {
    f32 height;      // at 0x0
    u16 positionIdx; // at 0x4
    u16 normal0Idx;  // at 0x6 face normal
    u16 normal1Idx;  // at 0x8 edge normals
    u16 normal2Idx;  // at 0xA
    u16 normal3Idx;  // at 0xC
    u16 attribute;   // at 0xE
};

/**
 * @brief Header of the collision data; its section offsets are relocated to pointers
 */
struct KclHeader {
    KclVec* pPositions; // at 0x0
    KclVec* pNormals;   // at 0x4
    KclPrism* pPrisms;  // at 0x8
    u8* pBlocks;        // at 0xC octree
    f32 thickness;      // at 0x10
    KclVec areaMin;     // at 0x14
    u32 maskX;          // at 0x20
    u32 maskY;          // at 0x24
    u32 maskZ;          // at 0x28
    u32 shift;          // at 0x2C
    u32 shiftY;         // at 0x30
    u32 shiftZ;         // at 0x34
    f32 unk38;          // at 0x38
};

/**
 * @brief One result written by the collision tests
 */
struct KclHit {
    KclVec position; // at 0x0 vertex of the prism
    KclVec normal;   // at 0xC push-out direction
    f32 distance;    // at 0x18 push-out depth
    u16 attribute;   // at 0x1C
    u16 unk1E;       // at 0x1E
};

/**
 * @brief Collision data of one model, with its own copy of the data header
 */
struct Unk801BB9B8_Model {
    KclHeader* mpData; // at 0x0
    KclHeader mData;   // at 0x4
};

/**
 * @brief Copies the collision data into the model and rebases its section offsets
 *
 * @param pSelf Collision model
 * @param pKclFile Collision data file
 */
extern "C" void fn_801BC2B8(Unk801BB9B8_Model* pSelf, void* pKclFile) {
    if (pKclFile == NULL) {
        return;
    }

    if (pSelf->mpData != NULL) {
        return;
    }

    pSelf->mpData = static_cast<KclHeader*>(pKclFile);
    pSelf->mData = *pSelf->mpData;
    pSelf->mpData = &pSelf->mData;
    KclHeader* pHeader = pSelf->mpData;

    // The file's header holds the four sections as offsets from its start
    const KclHeader* pFile = static_cast<const KclHeader*>(pKclFile);
    pHeader->pPositions = reinterpret_cast<KclVec*>(
        static_cast<u8*>(pKclFile) + reinterpret_cast<u32>(pFile->pPositions));
    pHeader->pNormals = reinterpret_cast<KclVec*>(
        static_cast<u8*>(pKclFile) + reinterpret_cast<u32>(pFile->pNormals));
    pHeader->pPrisms =
        reinterpret_cast<KclPrism*>(static_cast<u8*>(pKclFile) + reinterpret_cast<u32>(pFile->pPrisms));
    pHeader->pBlocks = static_cast<u8*>(pKclFile) + reinterpret_cast<u32>(pFile->pBlocks);
}

extern "C" s32 fn_801BB9B8(const Unk801BB9B8_Model* pModel, KclHit* pHits, s32* pHitCount,
                           s32 maxHits, KclPrism* pPrism, KclVec& rCenter, f32 radius);

/**
 * @brief Collects the prisms whose cells the sphere touches, walking the octree
 *
 * @param pModel Collision model
 * @param pHits Output array
 * @param maxHits Output array capacity
 * @param rCenter Sphere centre
 * @param radius Sphere radius
 * @return Number of hits found (may exceed maxHits)
 */
extern "C" s32 fn_801BBF8C(const Unk801BB9B8_Model* pModel, KclHit* pHits, s32 maxHits,
                           const KclVec& rCenter, f32 radius) {
    s32 hitCount;
    KclVec center;
    KclVec minimum;
    KclVec maximum;
    center.x = rCenter.x;
    center.y = rCenter.y;
    center.z = rCenter.z;
    minimum.x = center.x - radius;
    minimum.y = center.y - radius;
    minimum.z = center.z - radius;
    maximum.x = center.x + radius;
    maximum.y = center.y + radius;
    maximum.z = center.z + radius;
    KclHeader* pHeader = pModel->mpData;
    hitCount = 0;
    KclVec* pCenter = &center;
    u32 highX;
    u32 x;
    u32 y;
    u32 z;
    s32 remainingX;
    s32 yStep;
    s32 zStep;
    s32 longestY;
    u16* pList;
    u16* pListCandidate = NULL;
    u16* pPreviousList = NULL;
    u32 lowX;
    lowX = static_cast<s32>(minimum.x - pHeader->areaMin.x);
    if (static_cast<s32>(lowX) < 0) {
        lowX = 0;
    }
    u32 lowY = static_cast<s32>(minimum.y - pHeader->areaMin.y);
    if (static_cast<s32>(lowY) < 0) {
        lowY = 0;
    }
    z = static_cast<s32>(minimum.z - pHeader->areaMin.z);
    if (static_cast<s32>(z) < 0) {
        z = 0;
    }
    highX = static_cast<s32>(maximum.x - pHeader->areaMin.x);
    if (static_cast<s32>(highX) > static_cast<s32>(~pHeader->maskX)) {
        highX = ~pHeader->maskX;
    }
    u32 highY = static_cast<s32>(maximum.y - pHeader->areaMin.y);
    if (static_cast<s32>(highY) > static_cast<s32>(~pHeader->maskY)) {
        highY = ~pHeader->maskY;
    }
    u32 highZ = static_cast<s32>(maximum.z - pHeader->areaMin.z);
    if (static_cast<s32>(highZ) > static_cast<s32>(~pHeader->maskZ)) {
        highZ = ~pHeader->maskZ;
    }
    if (static_cast<s32>(lowX) >= static_cast<s32>(highX) ||
        static_cast<s32>(lowY) >= static_cast<s32>(highY) || static_cast<s32>(z) >= static_cast<s32>(highZ)) {
        return 0;
    }

    do {
        zStep = 1000000;
        y = lowY;
        do {
            yStep = 1000000;
            longestY = 0;
            x = lowX;
            do {
                // The octree links nodes and prism lists by byte offsets
                u8* pNode = static_cast<u8*>(pHeader->pBlocks);
                u32 level = pHeader->shift;
                u32 key = (((z >> level) << pHeader->shiftZ) | ((y >> level) << pHeader->shiftY) |
                           (x >> level)) *
                          4;
                s32 nodeValue;
                while ((nodeValue = *reinterpret_cast<s32*>(pNode + key)) >= 0) {
                    pNode += nodeValue;
                    --level;
                    key = ((((z >> level) & 1) << 2) | (((y >> level) & 1) << 1) |
                           ((x >> level) & 1)) *
                          4;
                }

                u32 cellSize = 1U << level;
                u32 cellMask = cellSize - 1;
                pList = reinterpret_cast<u16*>(pNode + (nodeValue & 0x7fffffff));
                s32 remainingZ = cellSize - (z & cellMask);
                remainingX = cellSize - (x & cellMask);
                s32 remainingY = cellSize - (y & cellMask);
                if (remainingZ < zStep) {
                    zStep = remainingZ;
                }
                if (remainingY < yStep) {
                    yStep = remainingY;
                }

                if (remainingY > longestY && pList[1] != 0) {
                    longestY = remainingY;
                    pListCandidate = pList;
                }

                if (pList != pPreviousList) {
                    while (*++pList != 0) {
                        KclPrism* pPrism = &pHeader->pPrisms[*pList];
                        fn_801BB9B8(pModel, pHits, &hitCount, maxHits, pPrism, *pCenter, radius);
                    }
                }
                x += remainingX;
            } while (x <= highX);
            y += yStep;
            pPreviousList = pListCandidate;
        } while (y <= highY);
        z += zStep;
    } while (z <= highZ);

    return hitCount;
}

/**
 * @brief Tests one prism against a sphere and appends a hit when the sphere overlaps it
 *
 * @param pModel Collision model
 * @param pHits Output array
 * @param pHitCount Number of results written
 * @param maxHits Output array capacity
 * @param pPrism Prism to test
 * @param rCenter Sphere centre
 * @param radius Sphere radius
 * @return Whether a hit was appended
 */
extern "C" s32 fn_801BB9B8(const Unk801BB9B8_Model* pModel, KclHit* pHits, s32* pHitCount, s32 maxHits,
                           KclPrism* pPrism, KclVec& rCenter, f32 radius) {
    KclVec offset;
    f32 distance[4];
    f32 radiusSq = radius * radius;
    KclHeader* pHeader = pModel->mpData;
    const KclVec& rPosition = pHeader->pPositions[pPrism->positionIdx];
    offset.x = rCenter.x - rPosition.x;
    offset.y = rCenter.y - rPosition.y;
    offset.z = rCenter.z - rPosition.z;
    const KclVec& rNormal1 = pHeader->pNormals[pPrism->normal1Idx];
    distance[1] = offset.x * rNormal1.x + offset.y * rNormal1.y + offset.z * rNormal1.z;
    if (distance[1] >= radius) {
        return 0;
    }
    const KclVec& rNormal2 = pHeader->pNormals[pPrism->normal2Idx];
    distance[2] = offset.x * rNormal2.x + offset.y * rNormal2.y + offset.z * rNormal2.z;
    if (distance[2] >= radius) {
        return 0;
    }
    const KclVec& rNormal3 = pHeader->pNormals[pPrism->normal3Idx];
    distance[3] =
        offset.x * rNormal3.x + offset.y * rNormal3.y + offset.z * rNormal3.z - pPrism->height;
    if (distance[3] >= radius) {
        return 0;
    }
    const KclVec& rNormal0 = pHeader->pNormals[pPrism->normal0Idx];
    distance[0] = offset.x * rNormal0.x + offset.y * rNormal0.y + offset.z * rNormal0.z;
    f32 penetration = radius - distance[0];
    if (penetration < 0.0f || penetration > pHeader->thickness) {
        return 0;
    }

    f32 dot12, dotOther, sqrtInput, lengthSq;
    if (distance[1] > distance[2]) {
        if (!(distance[1] > distance[3])) {
            goto edge3;
        }
        goto edge1;
    }
    if (!(distance[2] > distance[3])) {
        goto edge3;
    }
    goto edge2;

edge1:
    if (distance[1] <= 0.0f) {
        goto hit;
    }
    if (distance[2] > distance[3]) {
        dot12 = rNormal1.x * rNormal2.x + rNormal1.y * rNormal2.y + rNormal1.z * rNormal2.z;
        if (!(dot12 * distance[1] > distance[2])) {
            goto corner12;
        }
        goto face1;
    }
    dotOther = rNormal1.x * rNormal3.x + rNormal1.y * rNormal3.y + rNormal1.z * rNormal3.z;
    if (!(dotOther * distance[1] > distance[3])) {
        goto corner31;
    }
    goto face1;

edge2:
    if (distance[2] <= 0.0f) {
        goto hit;
    }
    if (distance[3] > distance[1]) {
        dotOther = rNormal2.x * rNormal3.x + rNormal2.y * rNormal3.y + rNormal2.z * rNormal3.z;
        if (!(dotOther * distance[2] > distance[3])) {
            goto corner23;
        }
        goto face2;
    }
    dot12 = rNormal2.x * rNormal1.x + rNormal2.y * rNormal1.y + rNormal2.z * rNormal1.z;
    if (!(dot12 * distance[2] > distance[1])) {
        goto corner12;
    }
    goto face2;

edge3:
    if (distance[3] <= 0.0f) {
        goto hit;
    }
    if (distance[1] > distance[2]) {
        dotOther = rNormal3.x * rNormal1.x + rNormal3.y * rNormal1.y + rNormal3.z * rNormal1.z;
        if (!(dotOther * distance[3] > distance[1])) {
            goto corner31;
        }
        goto face3;
    }
    dotOther = rNormal3.x * rNormal2.x + rNormal3.y * rNormal2.y + rNormal3.z * rNormal2.z;
    if (!(dotOther * distance[3] > distance[2])) {
        goto corner23;
    }
    goto face3;

face1:
    if (distance[1] > distance[0]) {
        return 0;
    }
    sqrtInput = radiusSq - distance[1] * distance[1];
    goto depth;
face2:
    if (distance[2] > distance[0]) {
        return 0;
    }
    sqrtInput = radiusSq - distance[2] * distance[2];
    goto depth;
face3:
    if (distance[3] > distance[0]) {
        return 0;
    }
    sqrtInput = radiusSq - distance[3] * distance[3];
    goto depth;

corner12:
    {
        f32 a = (dot12 * distance[2] - distance[1]) / (dot12 * dot12 - 1.0f);
        f32 b = distance[2] - a * dot12;
        offset.x = a * rNormal1.x + b * rNormal2.x;
        offset.y = a * rNormal1.y + b * rNormal2.y;
        offset.z = a * rNormal1.z + b * rNormal2.z;
    }
    goto length;
corner23:
    {
        f32 a = (dotOther * distance[3] - distance[2]) / (dotOther * dotOther - 1.0f);
        f32 b = distance[3] - a * dotOther;
        offset.x = a * rNormal2.x + b * rNormal3.x;
        offset.y = a * rNormal2.y + b * rNormal3.y;
        offset.z = a * rNormal2.z + b * rNormal3.z;
    }
    goto length;
corner31:
    {
        f32 a = (dotOther * distance[1] - distance[3]) / (dotOther * dotOther - 1.0f);
        f32 b = distance[1] - a * dotOther;
        offset.x = a * rNormal3.x + b * rNormal1.x;
        offset.y = a * rNormal3.y + b * rNormal1.y;
        offset.z = a * rNormal3.z + b * rNormal1.z;
    }
length:
    lengthSq = offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
    {
        f32 len = sqrt(lengthSq);
        if (len > distance[0] || len >= radius) {
            return 0;
        }
    }
    sqrtInput = radiusSq - lengthSq;
depth:
    penetration = static_cast<f32>(sqrt(sqrtInput)) - distance[0];
    if (penetration < 0.0f) {
        return 0;
    }
hit:
    if (*pHitCount < maxHits) {
        pHits[*pHitCount].position.x = rPosition.x;
        pHits[*pHitCount].position.y = rPosition.y;
        pHits[*pHitCount].position.z = rPosition.z;
        pHits[*pHitCount].normal.x = rNormal0.x;
        pHits[*pHitCount].normal.y = rNormal0.y;
        pHits[*pHitCount].normal.z = rNormal0.z;
        pHits[*pHitCount].distance = penetration;
        pHits[*pHitCount].attribute = pPrism->attribute;
    }
    ++*pHitCount;
    return 1;
}
