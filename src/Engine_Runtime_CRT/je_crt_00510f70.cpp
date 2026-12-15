// Function: je_crt_00510f70
// Address:  0x00510f70 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:46:45.387Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00510f70
/*
 * Notes:
 * Subsystem / Role:
 * Bounds-checked subscript operator `CExoArray<T>::operator[](int nIndex)` instantiated for a 48-byte (0x30) element type, defined in BioWare's shared base header (`../commoninclude\exobase.h`, line 1835 / 0x72b). Used by runtime container callers to index into a contiguous dynamically allocated array of 48-byte records.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `__thiscall`): pointer to `CExoArray<T>` container header:
 *   - `+0x00`: `int m_nNumElements` — current element count used as the exclusive upper bound.
 *   - `+0x04`: `int m_nAllocatedElements` — allocated capacity field.
 *   - `+0x08`: `T* m_pElements` — base pointer to the contiguous element buffer (`sizeof(T) == 48`).
 * - `nIndex` (`[esp+4]`, callee-cleaned `ret 0x4`): zero-based signed element index.
 * - Global `g_pExoBase`: pointer to `CExoBase`, whose `+0x08` field holds `CExoDebug* m_pExoDebug`.
 * 
 * Algorithm & Side Effects:
 * 1. Validates `nIndex >= 0 && nIndex < m_nNumElements`.
 * 2. If out of range, invokes `g_pExoBase->m_pExoDebug->Assert(1835, "../commoninclude\\exobase.h", NULL)`.
 * 3. Computes `&m_pElements[nIndex]` and returns the element reference in `EAX`.
 * 
 * Edge Cases & Codegen Notes:
 * - Out-of-bounds indices trigger the debug assertion without clamping, so callers must guard indices if `Assert` returns.
 * - MSVC 7.1 `/O2` strength-reduces the 48-byte stride into `lea eax, [esi + esi*2]; shl eax, 4` before adding `m_pElements` (`[edi+0x8]`), preserving `esi` and `edi` across the conditional assert call.
 */

struct CExoBaseElement48 {
    unsigned char m_data[48];
};

class CExoDebug {
public:
    void Assert(int nLine, const char* sFileName, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
class CExoArray {
public:
    int m_nNumElements;
    int m_nAllocatedElements;
    T* m_pElements;

    T& operator[](int nIndex);
};

template <typename T>
T& CExoArray<T>::operator[](int nIndex) {
    if (nIndex < 0 || nIndex >= m_nNumElements) {
        g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
    }
    return m_pElements[nIndex];
}

template CExoBaseElement48& CExoArray<CExoBaseElement48>::operator[](int nIndex);
