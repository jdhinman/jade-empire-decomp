// Function: je_game_00460be0
// Address:  0x00460be0 (195 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:40:55.882Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00460be0
/*
 * Notes:
 * Function: CObjectRegistry::ClearAllBuckets()
 * Subsystem: Gameplay / Typed Game Object Registry & Lifecycle Manager
 * 
 * Role: Clears and resets all eleven typed 24-byte (0x18) CObjectBucket pools held by a CObjectRegistry in a deterministic teardown order, invoking CObjectBucket::ClearEntries(0, nObjectType, 0, 0) on each bucket.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CObjectRegistry containing eleven 0x18-byte CObjectBucket members:
 *   - +0x00: m_bucketType5 (cleared 10th with type 0x5).
 *   - +0x18: m_bucketType7 (cleared 11th with type 0x7).
 *   - +0x34: m_bucketType2 (cleared 1st with type 0x2).
 *   - +0x4c: m_bucketType4 (cleared 2nd with type 0x4).
 *   - +0x64: m_bucketType9 (cleared 3rd with type 0x9).
 *   - +0x7c: m_bucketTypeB (cleared 4th with type 0xb).
 *   - +0x94: m_bucketTypeC (cleared 5th with type 0xc).
 *   - +0xac: m_bucketTypeD (cleared 6th with type 0xd).
 *   - +0xc4: m_bucketType8 (cleared 7th with type 0x8).
 *   - +0xdc: m_bucketTypeE (cleared 8th with type 0xe).
 *   - +0xf4: m_bucketTypeF (cleared 9th with type 0xf).
 * - CObjectBucket::ClearEntries(int, int, int, int) at 0x0045ec30.
 * 
 * Algorithm & Side Effects:
 * Branchless sequential invocation of ClearEntries(0, typeId, 0, 0) across all 11 object buckets so dependent object categories (types 2..15) are purged before core buckets 5 and 7.
 * 
 * Compiler Notes:
 * MSVC 7.1 caches this in esi and emits 11 straight-line __thiscall invocations using lea ecx, [esi+offset] (and mov ecx, esi for offset +0x00) with zero stack frame.
 */

struct CObjectBucket {
    unsigned char m_pad00[0x18];

    void ClearEntries(int nParam0, int nObjectType, int nParam2, int nParam3);
};

class CObjectRegistry {
public:
    CObjectBucket m_bucketType5;
    CObjectBucket m_bucketType7;
    unsigned char m_pad30[0x4];
    CObjectBucket m_bucketType2;
    CObjectBucket m_bucketType4;
    CObjectBucket m_bucketType9;
    CObjectBucket m_bucketTypeB;
    CObjectBucket m_bucketTypeC;
    CObjectBucket m_bucketTypeD;
    CObjectBucket m_bucketType8;
    CObjectBucket m_bucketTypeE;
    CObjectBucket m_bucketTypeF;

    void ClearAllBuckets();
};

void CObjectRegistry::ClearAllBuckets() {
    m_bucketType2.ClearEntries(0, 0x2, 0, 0);
    m_bucketType4.ClearEntries(0, 0x4, 0, 0);
    m_bucketType9.ClearEntries(0, 0x9, 0, 0);
    m_bucketTypeB.ClearEntries(0, 0xb, 0, 0);
    m_bucketTypeC.ClearEntries(0, 0xc, 0, 0);
    m_bucketTypeD.ClearEntries(0, 0xd, 0, 0);
    m_bucketType8.ClearEntries(0, 0x8, 0, 0);
    m_bucketTypeE.ClearEntries(0, 0xe, 0, 0);
    m_bucketTypeF.ClearEntries(0, 0xf, 0, 0);
    m_bucketType5.ClearEntries(0, 0x5, 0, 0);
    m_bucketType7.ClearEntries(0, 0x7, 0, 0);
}
