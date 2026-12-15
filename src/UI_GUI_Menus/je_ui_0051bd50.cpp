// Function: je_ui_0051bd50
// Address:  0x0051bd50 (427 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:29:43.162Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051bd50
/*
 * Notes:
 * CGuiSoundManager::LoadGuiSounds2DA loads the `guisounds.2da` table and populates the GUI sound manager's cached array of UI sound resource references from the `"SoundResRef"` column.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): `CGuiSoundManager` (`+0x48` `CExoSoundString* m_pSoundResRefs`, `+0x4C` `int8_t m_nNumSounds`).
 * - `C2DA` (`0x84` bytes): embeds `C2DATable m_table` at `+0x1C` (virtual `GetNumRows()` at vtable `+0x08`).
 * - `CExoSoundString` (`0x0C` bytes): 12-byte Aurora string with non-trivial constructor/destructor and copy assignment.
 * 
 * Algorithm & Side Effects:
 * Allocates `new C2DA("guisounds", 0)` and calls `Load2DArray()`; if allocation or loading fails, cleans up `p2DA` (if allocated) and returns `0`. When `m_table.GetNumRows() > 0`, stores the signed 8-bit row count into `m_nNumSounds`, allocates `new CExoSoundString[m_nNumSounds]` into `m_pSoundResRefs`, and iterates each row querying `GetCExoStringEntry(i, sCol, &sValue)` for column `"SoundResRef"`, copying valid entries into `m_pSoundResRefs[i]`. Finally deletes `p2DA` and returns `1`.
 * 
 * Compiler Codegen:
 * Implicitly converting `"guisounds"` to the by-value `CExoResRef` parameter constructs it directly on `esp` without a 16-byte stack temporary (`sub esp, 0x20`). Scoping the named `CExoSoundString sCol("SoundResRef")` matches the `ebp`/`ebx` allocation and SEH unwind states (`0`, `1`, `2`, `3`).
 */

#include <stddef.h>

struct CExoResRef {
    uint32_t m_data[4];
    CExoResRef(const char* sName);
};

class CExoSoundString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nId;

    CExoSoundString();
    CExoSoundString(const char* sText);
    ~CExoSoundString();
    CExoSoundString& operator=(const CExoSoundString& other);
};

class C2DATable {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual int GetNumRows();
};

class C2DA {
public:
    uint8_t m_pad04[0x18];
    C2DATable m_table;
    uint8_t m_pad20[0x64];

    C2DA(CExoResRef resRef, int bFlag);
    virtual ~C2DA();

    int Load2DArray();
    int GetCExoStringEntry(int nRow, const CExoSoundString& sColumn, CExoSoundString* pValue);
};

class CGuiSoundManager {
public:
    uint8_t m_pad00[0x48];
    CExoSoundString* m_pSoundResRefs;
    int8_t m_nNumSounds;

    int LoadGuiSounds2DA();
};

int CGuiSoundManager::LoadGuiSounds2DA() {
    C2DA* p2DA = new C2DA("guisounds", 0);
    if (p2DA == 0) {
        return 0;
    }
    if (p2DA->Load2DArray() == 0) {
        delete p2DA;
        return 0;
    }

    if (p2DA->m_table.GetNumRows() > 0) {
        CExoSoundString sValue;
        m_nNumSounds = (int8_t)p2DA->m_table.GetNumRows();
        m_pSoundResRefs = new CExoSoundString[m_nNumSounds];
        if (m_pSoundResRefs != 0) {
            for (int i = 0; i < m_nNumSounds; ++i) {
                int bFound;
                {
                    CExoSoundString sCol("SoundResRef");
                    bFound = p2DA->GetCExoStringEntry(i, sCol, &sValue);
                }
                if (bFound != 0) {
                    m_pSoundResRefs[i] = sValue;
                }
            }
        }
    }

    delete p2DA;
    return 1;
}
