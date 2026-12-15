// Function: je_ui_00436740
// Address:  0x00436740 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:51:48.912Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00436740
/*
 * Notes:
 * Retrieves a move property field (+0x14) from a combat style's move list stored inside CStyleStorage (originally c:\backup\bioware\jadepc\warriors\cstylestorage.cpp, line 0x251 / 593; placed in UI_GUI_Menus.cpp, called from 0x00438A00 and 0x0043DA60).
 * 
 * Parameters & Key Struct Layout (this in ECX, ret 0x8):
 * - nMoveIndex (int, [esp+0x04]): zero-based index into the style's CStyleMove array.
 * - nStyleIndex (unsigned int, [esp+0x08]): zero-based index into CStyleStorage::m_Styles (+0x4C).
 * - CStyleArray (+0x4C): m_pData (CStyleSlot*, stride 0xBC / 188 bytes) at +0x00 and m_nCount (unsigned int) at +0x04.
 * - CStyleSlot: m_pMoveList (CStyleMoveList*) at +0x00.
 * - CStyleMoveList: m_pMoves (CStyleMove*, stride 0x30 / 48 bytes) at +0x00 and m_nCount (int) at +0x04.
 * - CStyleMove: m_nMoveProperty (int) at +0x14.
 * 
 * Algorithm & Edge Cases:
 * Checks whether nStyleIndex is within m_Styles.m_nCount and its slot's m_pMoveList is non-null; if not, returns 0 immediately. Otherwise retrieves the CStyleMoveList pointer, asserts via g_pExoDebug->m_pAssert->ReportAssertionFailure (0x006531F0) if nMoveIndex < 0 or nMoveIndex >= m_nCount, and returns m_pMoves[nMoveIndex].m_nMoveProperty.
 * 
 * Compiler Notes:
 * Encapsulating m_pData/m_nCount in a member CStyleArray struct with separate inline Has(i) and Get(i) methods causes MSVC 7.1 (/O2 /G7) to emit the exact non-elided second unsigned bounds check (cmp edx, [ecx+0x50]), the shift-add 188*idx byte-offset sequence reused across both accesses, direct memory null-testing (cmp [eax+esi], 0) preserving esi for mov ecx, esi, and mid-function push edi.
 */

struct CExoAssert {
    void ReportAssertionFailure(int nLine, const char* pszFile, const char* pszMessage);
};

struct CExoDebug {
    unsigned char m_pad00[0x08];
    CExoAssert* m_pAssert; // +0x08
};

extern CExoDebug* g_pExoDebug;

struct CStyleMove {
    unsigned char m_pad00[0x14];
    int m_nMoveProperty; // +0x14
    unsigned char m_pad18[0x30 - 0x18];
};

struct CStyleMoveList {
    CStyleMove* m_pMoves; // +0x00
    int m_nCount;         // +0x04
};

struct CStyleSlot {
    CStyleMoveList* m_pMoveList; // +0x00
    unsigned char m_pad04[0xBC - 0x04];
};

struct CStyleArray {
    CStyleSlot* m_pData;
    unsigned int m_nCount;

    bool Has(unsigned int i) const
    {
        return (i < m_nCount) && (m_pData[i].m_pMoveList != 0);
    }

    CStyleMoveList* Get(unsigned int i) const
    {
        return (i < m_nCount) ? m_pData[i].m_pMoveList : 0;
    }
};

class CStyleStorage {
public:
    unsigned char m_pad00[0x4C];
    CStyleArray m_Styles; // +0x4C

    int GetMoveProperty(int nMoveIndex, unsigned int nStyleIndex);
};

int CStyleStorage::GetMoveProperty(int nMoveIndex, unsigned int nStyleIndex)
{
    if (m_Styles.Has(nStyleIndex))
    {
        CStyleMoveList* pList = m_Styles.Get(nStyleIndex);
        if (nMoveIndex < 0 || nMoveIndex >= pList->m_nCount)
        {
            g_pExoDebug->m_pAssert->ReportAssertionFailure(
                0x251,
                "c:\\backup\\bioware\\jadepc\\warriors\\cstylestorage.cpp",
                0);
        }
        return pList->m_pMoves[nMoveIndex].m_nMoveProperty;
    }
    return 0;
}
