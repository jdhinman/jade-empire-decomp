// Function: je_crt_004e1930
// Address:  0x004e1930 (356 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:09:20.409Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e1930
/*
 * Notes:
 * Lazily resolves and caches the item category enum for an inventory item (CInventoryItem::GetItemCategory) from the engine's 2DA table array.
 * 
 * Parameters & Key Structures:
 * - Implicit this (CInventoryItem* in ECX):
 *   - +0x00: unsigned short m_nItemRow (row index in 2DA table 12)
 *   - +0x02: unsigned char m_nCategory (0 = uncached; 1..8 = resolved category enum)
 * - g_p2DAManager->m_pTables: C2DAArray holding m_nNumElements (+0x04) and C2DAEntry** m_pElements (+0x0c). Entry 12 embeds C2DATableReader at +0x1c with virtual GetStringEntry at vtable +0x0c.
 * 
 * Algorithm & Side Effects:
 * 1. Constructs a 12-byte stack CExoString (sCategory) unconditionally.
 * 2. If m_nCategory == 0, bounds-checks m_pTables->m_nNumElements > 12 (asserting at line 0x72b in exobase.h otherwise) and reads column 1 of row m_nItemRow from table 12 into sCategory.
 * 3. Maps the category string to its byte enum and caches it in m_nCategory: "gems" -> 1, "weapons" -> 5, "jades" -> 2, "powerups" -> 4, "spirits" -> 3, "plot_items" -> 6, "mgweapons" -> 7, "improve" -> 8.
 * 4. Copies m_nCategory into the return register, destroys sCategory, and returns the byte value.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /EHsc) protects the local CExoString with SEH state 0, shrink-wraps push/pop edi around the table lookup and first comparison, and saves m_nCategory in bl across the ~CExoString() call before returning it in al.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nUnk;

    CExoString();
    ~CExoString();
    int operator==(const char* szOther) const;
};

struct CExoDebug {
    void AssertFail(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct C2DATableReader {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void GetStringEntry(int nRow, int nCol, CExoString* pOutValue);
};

struct C2DAEntry {
    unsigned char m_pad00[0x1c];
    C2DATableReader m_reader;
};

struct C2DAArray {
    unsigned int m_nUnk00;
    int m_nNumElements;
    int m_nArraySize;
    C2DAEntry** m_pElements;
};

struct C2DAManager {
    C2DAArray* m_pTables;
};

extern C2DAManager* g_p2DAManager;

class CInventoryItem {
public:
    unsigned short m_nItemRow;
    unsigned char m_nCategory;

    unsigned char GetItemCategory();
};

unsigned char CInventoryItem::GetItemCategory() {
    CExoString sCategory;
    if (m_nCategory == 0) {
        C2DAArray* pTables = g_p2DAManager->m_pTables;
        if (pTables->m_nNumElements <= 12) {
            g_pExoBase->m_pDebug->AssertFail(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        pTables->m_pElements[12]->m_reader.GetStringEntry(m_nItemRow, 1, &sCategory);

        if (sCategory == "gems") {
            m_nCategory = 1;
        } else if (sCategory == "weapons") {
            m_nCategory = 5;
        } else if (sCategory == "jades") {
            m_nCategory = 2;
        } else if (sCategory == "powerups") {
            m_nCategory = 4;
        } else if (sCategory == "spirits") {
            m_nCategory = 3;
        } else if (sCategory == "plot_items") {
            m_nCategory = 6;
        } else if (sCategory == "mgweapons") {
            m_nCategory = 7;
        } else if (sCategory == "improve") {
            m_nCategory = 8;
        }
    }
    return m_nCategory;
}
