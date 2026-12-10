// Function: je_game_00461200
// Address:  0x00461200 (340 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:56:01.616Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00461200
/*
 * Notes:
 * CGameObjectManager::GetFirstObjectByType begins iteration over all active game objects of a specified Aurora engine object type stored inside the manager's per-type bucket array.
 * 
 * Signature & Parameters:
 * - this (ECX): CGameObjectManager* containing eleven 24-byte CGameObjectBucket members (at offsets 0x00, 0x18, 0x34, 0x4c, 0x64, 0x7c, 0x94, 0xac, 0xc4, 0xdc, and 0xf4, with a 4-byte field at 0x30). Each bucket holds a CGameObject** pointer table (offset +0x00), active count (+0x04), base offset (+0x08), capacity (+0x0c), grow step (+0x10), and flags (+0x14).
 * - nAreaFilter (esp+0x04): Reserved/unused area or region identifier passed by callers (such as area-scoped object queries), retained for ABI compatibility.
 * - nObjectType (esp+0x08): Object type enum value switched across [2..15]. Valid cases map to their corresponding buckets: 2 (+0x34), 4 (+0x4c), 5 (+0x00), 7 (+0x18), 8 (+0xc4), 9 (+0x64), 11 (+0x7c), 12 (+0x94), 13 (+0xac), 14 (+0xdc), and 15 (+0xf4).
 * - pIterator (esp+0x0c): Pointer to caller-owned unsigned long index reset to 0 before querying the bucket.
 * 
 * Behavior & Codegen:
 * For any supported object type, the function zeroes *pIterator and invokes CGameObjectBucket::GetNextObject(pIterator) to skip deleted/flagged entries (bit 0x40000 in object flags) and return the first live CGameObject*. Unsupported types (3, 6, 10, or outside [2..15]) leave *pIterator untouched and return nullptr. MSVC 7.1 emits a 14-entry direct jump table (subtracting 2 and comparing <= 13) with identical 6-instruction per-case tails ordered exactly as in the switch block.
 */

class CGameObject;

class CGameObjectBucket {
public:
    CGameObject** m_ppObjects;
    unsigned long m_nCount;
    unsigned long m_nOffset;
    unsigned long m_nCapacity;
    unsigned long m_nGrowSize;
    unsigned long m_nFlags;

    CGameObject* GetNextObject(unsigned long* pIterator);
};

class CGameObjectManager {
public:
    CGameObjectBucket m_aType5Bucket;
    CGameObjectBucket m_aType7Bucket;
    unsigned long m_nReserved30;
    CGameObjectBucket m_aType2Bucket;
    CGameObjectBucket m_aType4Bucket;
    CGameObjectBucket m_aType9Bucket;
    CGameObjectBucket m_aType11Bucket;
    CGameObjectBucket m_aType12Bucket;
    CGameObjectBucket m_aType13Bucket;
    CGameObjectBucket m_aType8Bucket;
    CGameObjectBucket m_aType14Bucket;
    CGameObjectBucket m_aType15Bucket;

    CGameObject* GetFirstObjectByType(unsigned long nAreaFilter, int nObjectType, unsigned long* pIterator);
};

CGameObject* CGameObjectManager::GetFirstObjectByType(unsigned long nAreaFilter, int nObjectType, unsigned long* pIterator) {
    switch (nObjectType) {
    case 2:
        *pIterator = 0;
        return m_aType2Bucket.GetNextObject(pIterator);
    case 4:
        *pIterator = 0;
        return m_aType4Bucket.GetNextObject(pIterator);
    case 9:
        *pIterator = 0;
        return m_aType9Bucket.GetNextObject(pIterator);
    case 11:
        *pIterator = 0;
        return m_aType11Bucket.GetNextObject(pIterator);
    case 12:
        *pIterator = 0;
        return m_aType12Bucket.GetNextObject(pIterator);
    case 13:
        *pIterator = 0;
        return m_aType13Bucket.GetNextObject(pIterator);
    case 5:
        *pIterator = 0;
        return m_aType5Bucket.GetNextObject(pIterator);
    case 7:
        *pIterator = 0;
        return m_aType7Bucket.GetNextObject(pIterator);
    case 8:
        *pIterator = 0;
        return m_aType8Bucket.GetNextObject(pIterator);
    case 14:
        *pIterator = 0;
        return m_aType14Bucket.GetNextObject(pIterator);
    case 15:
        *pIterator = 0;
        return m_aType15Bucket.GetNextObject(pIterator);
    default:
        return 0;
    }
}
