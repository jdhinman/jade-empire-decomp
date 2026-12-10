// Function: je_crt_004bee90
// Address:  0x004bee90 (289 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:07:16.571Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bee90
/*
 * Notes:
 * CNWSStyleSelector::RefreshActiveStyle (0x004BEE90, 289 bytes, Engine_Runtime_CRT.cpp) validates the currently selected combat style ID against the selector's style list, falling back to the first available entry if uninitialized, absent, or invalid, and notifies the virtual SelectStyle hook.
 * 
 * Parameters & Key Offsets:
 * - this (CNWSStyleSelector*, ecx -> esi): combat style selector object with vtable at +0x00 (+0x128 SelectStyle(int32_t nStyleId, int32_t nParam1, int32_t nParam2)).
 *   - +0x464 m_aStyles (CStyleEntryArray): +0x00 m_nLength, +0x04 m_nCapacity, +0x08 m_pElements (SStyleEntry**), with debug-asserting operator[] calling CExoDebug::Assert(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0) at 0x006531F0.
 *   - +0x628 m_nActiveStyleId (int32_t): currently active style identifier (-1 when unset).
 * - SStyleEntry: +0x00 m_nStyleId (int32_t; valid when >= 0).
 * - g_pExoBase (0x0076C588, +0x08 CExoDebug*).
 * 
 * Algorithm & Side Effects:
 * 1. If m_nActiveStyleId equals -1, initializes it to m_aStyles[0]->m_nStyleId.
 * 2. Scans m_aStyles linearly for an entry whose m_nStyleId matches m_nActiveStyleId, breaking on the first match.
 * 3. If the scan reaches the end of m_aStyles or the matched entry's m_nStyleId is negative (!IsValid()), resets m_nActiveStyleId to m_aStyles[0]->m_nStyleId.
 * 4. Calls virtual SelectStyle(m_nActiveStyleId, 0, 1) to apply the validated style selection.
 * 
 * Codegen Details:
 * - MSVC 7.1 folds constant index 0 into direct m_nLength > 0 checks before asserting, and compiles int32_t IsValid() { return (~((unsigned int)m_nStyleId >> 31)) & 1; } into shr edx, 31; not edx; test dl, 1; jne.
 */

typedef signed int int32_t;

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, int32_t nFlag);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SStyleEntry {
    int32_t m_nStyleId;

    int32_t IsValid() const {
        return (~((unsigned int)m_nStyleId >> 31)) & 1;
    }
};

class CStyleEntryArray {
public:
    int32_t m_nLength;
    int32_t m_nCapacity;
    SStyleEntry** m_pElements;

    SStyleEntry*& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nLength) {
            g_pExoBase->m_pDebug->Assert(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CNWSStyleSelector {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDC();
    virtual void VFuncE0();
    virtual void VFuncE4();
    virtual void VFuncE8();
    virtual void VFuncEC();
    virtual void VFuncF0();
    virtual void VFuncF4();
    virtual void VFuncF8();
    virtual void VFuncFC();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10C();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual void VFunc118();
    virtual void VFunc11C();
    virtual void VFunc120();
    virtual void VFunc124();
    virtual void SelectStyle(int32_t nStyleId, int32_t nParam1, int32_t nParam2);

    unsigned char m_pad04[0x460];
    CStyleEntryArray m_aStyles;
    unsigned char m_pad470[0x1B8];
    int32_t m_nActiveStyleId;

    void RefreshActiveStyle();
};

void CNWSStyleSelector::RefreshActiveStyle() {
    if (m_nActiveStyleId == -1) {
        m_nActiveStyleId = m_aStyles[0]->m_nStyleId;
    }

    int32_t i = 0;
    for (; i < m_aStyles.m_nLength; i++) {
        if (m_aStyles[i]->m_nStyleId == m_nActiveStyleId) {
            break;
        }
    }

    if (i >= m_aStyles.m_nLength || !m_aStyles[i]->IsValid()) {
        m_nActiveStyleId = m_aStyles[0]->m_nStyleId;
    }

    SelectStyle(m_nActiveStyleId, 0, 1);
}
