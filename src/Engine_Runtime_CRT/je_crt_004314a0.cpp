// Function: je_crt_004314a0
// Address:  0x004314a0 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:53:08.140Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004314a0
/*
 * Notes:
 * Inline template accessor (defined in ../commoninclude\exobase.h at line 1835 / 0x72b) that returns the first/head element stored in an Aurora Engine pointer container after asserting that the container is non-empty.
 * 
 * Parameters & Layout:
 * Takes implicit __thiscall pointer in ECX with no stack arguments, returning the 32-bit element/pointer in EAX:
 * - 0x04: int32_t m_nCount - signed count of currently stored elements.
 * - 0x0c: void** m_pHead - pointer to the head node or element storage slot whose first 32-bit word holds the stored value.
 * Global dependency: reads g_pExoBase (0x0076c588), dereferences m_pExoDebug at +0x08, and invokes CExoDebug::Assert(0x72b, "../commoninclude\\exobase.h", NULL) at 0x006531f0 via __thiscall.
 * 
 * Algorithm & Edge Cases:
 * Compares m_nCount against 0 with a signed greater-than test (jg). If m_nCount <= 0, triggers the debug assertion (which logs the file and line number without aborting execution in release builds) and then falls through to dereference *m_pHead anyway—so callers must ensure m_pHead is valid or non-empty to avoid a null dereference.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2 /Oy, the compiler preserves ESI for this and tail-duplicates the trailing return *m_pHead epilogue across both control-flow paths: the assertion fallthrough reloads [esi+0xc] into ECX, while the fast path taken by jg loads [esi+0xc] into EDX before dereferencing into EAX and returning.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFileName, const char* szMessage);
};

struct CExoBase {
    void*      m_pReserved0;
    void*      m_pReserved4;
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoPointerContainer {
public:
    void*    m_pReserved0;   // 0x00
    int32_t  m_nCount;       // 0x04
    uint32_t m_nReserved8;   // 0x08
    void**   m_pHead;        // 0x0c

    void* GetHead();
};

void* CExoPointerContainer::GetHead() {
    if (m_nCount <= 0) {
        g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
    }
    return *m_pHead;
}
