// Function: je_crt_0046d150
// Address:  0x0046d150 (965 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:25:40.309Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0046d150
/*
 * Notes:
 * CCreatureStats::GetStatPointer (0x0046d150) resolves a numeric stat identifier to a direct float* address within a CCreatureStats instance, supporting both built-in creature stat fields (IDs 0..20) and dynamically attached custom stats (IDs >= 1000).
 * 
 * Parameters & Key Offsets:
 * - this (CCreatureStats*, ecx -> esi): Creature statistics object containing fixed built-in float members and a dynamic custom-stat list.
 * - nStatID (int, [esp+0x8] -> ebx): Stat identifier; values < 1000 index built-in members via a 21-entry dense jump table (0..20), while values >= 1000 subtract 1000 and linearly search m_aCustomStats.
 * - Built-in field offsets: +0x18..+0x44 (cases 0..11), +0x48 (case 12), +0x4c (case 13), +0x64 (case 14), +0x68 (case 15), +0x74 (case 16), +0xb4 (case 17), +0xb0 (case 18), +0xb8 (case 19), and +0x6c (case 20).
 * - CExoArrayList<CCustomStatEntry*> m_aCustomStats (+0x104): m_nNumElements at +0x104, m_nArraySize at +0x108, m_pElements at +0x10c. Each CCustomStatEntry stores its int m_nID at +0x00 and float m_fValue at +0x04.
 * 
 * Algorithm & Edge Cases:
 * 1. If nStatID < 1000, dispatches through a 21-entry jump table (cmp ebx, 0x14; ja return 0) returning the address of the corresponding built-in stat field, or NULL for out-of-range IDs.
 * 2. If nStatID >= 1000, subtracts 1000 and iterates i from 0 to m_aCustomStats.m_nNumElements - 1 using CExoArrayList::operator[], which emits the BioWare bounds-check assertion (exobase.h line 0x72b via g_pExoBase->m_pDebug->Assert) on both the ID comparison and value return. Returns &m_aCustomStats[i]->m_fValue on match or NULL if not found.
 * 
 * Compiler Codegen Notes:
 * Writing case 13 before case 12 reproduces the exact block order at 0x46d1e1/0x46d1ea. Having default break out to the same return 0 tail as the else custom-stat loop prevents MSVC 7.1 from shrink-wrapping push edi, matching all 160 instructions including the 16-byte loop-alignment jump.
 */

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

template <class T>
struct CExoArrayList {
    int m_nNumElements; // +0x00
    int m_nArraySize;   // +0x04
    T* m_pElements;     // +0x08

    T& operator[](int nIndex)
    {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CCustomStatEntry {
    int m_nID;     // +0x00
    float m_fValue; // +0x04
};

class CCreatureStats {
public:
    unsigned char m_pad00[0x18];
    float m_fStat18; // +0x18
    float m_fStat1C; // +0x1c
    float m_fStat20; // +0x20
    float m_fStat24; // +0x24
    float m_fStat28; // +0x28
    float m_fStat2C; // +0x2c
    float m_fStat30; // +0x30
    float m_fStat34; // +0x34
    float m_fStat38; // +0x38
    float m_fStat3C; // +0x3c
    float m_fStat40; // +0x40
    float m_fStat44; // +0x44
    float m_fStat48; // +0x48
    float m_fStat4C; // +0x4c
    unsigned char m_pad50[0x14];
    float m_fStat64; // +0x64
    float m_fStat68; // +0x68
    float m_fStat6C; // +0x6c
    unsigned char m_pad70[0x04];
    float m_fStat74; // +0x74
    unsigned char m_pad78[0x38];
    float m_fStatB0; // +0xb0
    float m_fStatB4; // +0xb4
    float m_fStatB8; // +0xb8
    unsigned char m_padBC[0x48];
    CExoArrayList<CCustomStatEntry*> m_aCustomStats; // +0x104

    float* GetStatPointer(int nStatID);
};

float* CCreatureStats::GetStatPointer(int nStatID)
{
    if (nStatID < 1000) {
        switch (nStatID) {
        case 0:
            return &m_fStat18;
        case 1:
            return &m_fStat1C;
        case 2:
            return &m_fStat20;
        case 3:
            return &m_fStat24;
        case 4:
            return &m_fStat28;
        case 5:
            return &m_fStat2C;
        case 6:
            return &m_fStat30;
        case 7:
            return &m_fStat34;
        case 8:
            return &m_fStat38;
        case 9:
            return &m_fStat3C;
        case 10:
            return &m_fStat40;
        case 11:
            return &m_fStat44;
        case 13:
            return &m_fStat4C;
        case 12:
            return &m_fStat48;
        case 14:
            return &m_fStat64;
        case 15:
            return &m_fStat68;
        case 16:
            return &m_fStat74;
        case 17:
            return &m_fStatB4;
        case 18:
            return &m_fStatB0;
        case 19:
            return &m_fStatB8;
        case 20:
            return &m_fStat6C;
        default:
            break;
        }
    } else {
        nStatID -= 1000;
        for (int i = 0; i < m_aCustomStats.m_nNumElements; ++i) {
            if (m_aCustomStats[i]->m_nID == nStatID) {
                return &m_aCustomStats[i]->m_fValue;
            }
        }
    }

    return 0;
}
