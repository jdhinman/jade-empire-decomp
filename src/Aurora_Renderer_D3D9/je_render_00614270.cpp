// Function: je_render_00614270
// Address:  0x00614270 (149 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:35:12.437Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00614270
/*
 * Notes:
 * CAurSectorList::ContainsObject checks whether a given scene object pointer is registered in either of the two pointer arrays owned by any sector node in the list. Using the __thiscall convention with one stack argument pTarget (cleaned via ret 0x4), it reads the sector pointer array m_pSectors at offset +0x10 and m_nSectorCount at offset +0x14.
 * 
 * For each sector node pSector = m_pSectors[i] (0 <= i < m_nSectorCount), it first scans m_aSecondaryObjects (data pointer at +0x84, count at +0x88) via an inlined CountMatches(pTarget) loop that counts matching pointer entries; if the count is non-zero, it immediately returns true. Otherwise, it scans m_aPrimaryObjects (data pointer at +0x7C, count at +0x80) in the same way and returns true if any match is found. If no sector contains pTarget (or if m_nSectorCount <= 0), it returns false.
 * 
 * Under MSVC 7.1 /O2, inlining CountMatches for both arrays produces the two back-to-back countdown loops (sub ecx, 1; jne) with aligned loop headers, saving m_nSectorCount on the stack at [esp+0x10] and emitting separate epilogues for false (xor al, al) and true (mov al, 1).
 */

struct CAurPtrArray {
    void** m_pData;
    int m_nCount;

    int CountMatches(void* pTarget) {
        int nMatches = 0;
        for (int i = 0; i < m_nCount; i++) {
            if (m_pData[i] == pTarget) {
                nMatches++;
            }
        }
        return nMatches;
    }
};

struct CAurSectorNode {
    unsigned char m_pad00[0x7c];
    CAurPtrArray m_aPrimaryObjects;
    CAurPtrArray m_aSecondaryObjects;
};

class CAurSectorList {
public:
    unsigned char m_pad00[0x10];
    CAurSectorNode** m_pSectors;
    int m_nSectorCount;

    bool ContainsObject(void* pTarget);
};

bool CAurSectorList::ContainsObject(void* pTarget) {
    for (int i = 0; i < m_nSectorCount; i++) {
        CAurSectorNode* pSector = m_pSectors[i];
        if (pSector->m_aSecondaryObjects.CountMatches(pTarget)) {
            return true;
        }
        if (pSector->m_aPrimaryObjects.CountMatches(pTarget)) {
            return true;
        }
    }
    return false;
}
