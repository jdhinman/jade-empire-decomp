// Function: je_crt_00516cd0
// Address:  0x00516cd0 (347 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:57:39.965Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00516cd0
/*
 * Notes:
 * CExoArrayListGuiLabel::Allocate (347 B, __thiscall, 1 stack arg, ret 0x4) implements BioWare Aurora's CExoArrayList<CGuiLabel>::Allocate(int nSize) from `../commoninclude\exobase.h`, resizing the dynamic array of 0x1f0-byte CGuiLabel elements and transferring existing elements via copy assignment.
 * 
 * Parameters & Layout:
 * - `this` (CExoArrayListGuiLabel*, ECX -> EBX): `+0x00` `int m_nNum` (active count), `+0x04` `int m_nArraySize` (capacity), `+0x08` `CGuiLabel* m_pElements`.
 * - `nSize` (int, [esp+0x20]): requested new array capacity.
 * - `CGuiLabel` (0x1f0 B): inherits `CGuiControl` (`0x98` B, virtual dtor + `operator=`), followed by `CGuiBorder m_cBorder` at `+0x98` (`0xc4` B) and `CGuiText m_cText` at `+0x15c` (`0x94` B).
 * - `g_pExoBase` (`+0x08` -> `CExoDebug*`): logs assertions at `exobase.h` lines 1858 (`0x742`) and 1863 (`0x747`).
 * 
 * Algorithm & Side Effects:
 * 1. Asserts `nSize > 0` (`exobase.h:1858`).
 * 2. Saves `pOldElements = m_pElements`, sets `m_nArraySize = nSize`, and allocates `m_pElements = new CGuiLabel[nSize]` (cookie-prefixed `nSize * 0x1f0 + 4` bytes, SEH-guarded `__ehvec_ctor`).
 * 3. Asserts `m_pElements != NULL` (`exobase.h:1863`).
 * 4. Copies `min(m_nArraySize, m_nNum)` elements from `pOldElements` into `m_pElements` using the compiler-generated `CGuiLabel::operator=` (invoking `CGuiControl::operator=`, `CGuiBorder::operator=`, and `CGuiText::operator=`).
 * 5. Releases `pOldElements` via `delete[]` (virtual vector deleting destructor with flag `3`, or `operator delete` if element count cookie is 0).
 * 
 * Codegen: MSVC 7.1 computes `nSize * 0x1f0` via `((nSize << 5) - nSize) << 4` and strength-reduces the copy loop around `edi = &pOldElements[i].m_cText` with `ebp = -0x15c - pOldElements`.
 */

class CExoDebug {
public:
    void LogAssert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CGuiControl {
public:
    unsigned char m_pad04[0x94];

    virtual ~CGuiControl();
    CGuiControl& operator=(const CGuiControl& cOther);
};

class CGuiBorder {
public:
    unsigned char m_pad00[0xc4];

    CGuiBorder& operator=(const CGuiBorder& cOther);
};

class CGuiText {
public:
    unsigned char m_pad00[0x94];

    CGuiText& operator=(const CGuiText& cOther);
};

class CGuiLabel : public CGuiControl {
public:
    CGuiBorder m_cBorder;
    CGuiText m_cText;

    CGuiLabel();
    virtual ~CGuiLabel();
};

class CExoArrayListGuiLabel {
public:
    int m_nNum;
    int m_nArraySize;
    CGuiLabel* m_pElements;

    void Allocate(int nSize);
};

void CExoArrayListGuiLabel::Allocate(int nSize) {
    if (nSize <= 0) {
        g_pExoBase->m_pDebug->LogAssert(1858, "../commoninclude\\exobase.h", 0);
    }
    CGuiLabel* pOldElements = m_pElements;
    m_nArraySize = nSize;
    m_pElements = new CGuiLabel[nSize];
    if (m_pElements == 0) {
        g_pExoBase->m_pDebug->LogAssert(1863, "../commoninclude\\exobase.h", 0);
    }
    int nCount = (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum;
    for (int i = 0; i < nCount; i++) {
        m_pElements[i] = pOldElements[i];
    }
    if (pOldElements != 0) {
        delete[] pOldElements;
    }
}
