// Function: je_crt_00453ad0
// Address:  0x00453ad0 (123 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:54:28.640Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00453ad0
/*
 * Notes:
 * Role/Subsystem:
 * Part of the engine's reference-counted dual-buffer resource handle (`CRefCountedBufferPair::Release` in `Engine_Runtime_CRT.cpp`). Decrements the shared reference count, destroys both polymorphic heap arrays and the counter when the count reaches zero, and detaches this handle by zeroing its three pointers.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CRefCountedBufferPair*` in `ecx` (preserved in `esi`), no stack arguments (`ret`).
 * - `+0x04` (`m_pRefCount`, `int*`): heap-allocated shared reference counter.
 * - `+0x08` (`m_pPrimaryArray`, `CPrimaryBufferItem*`): dynamically allocated polymorphic array whose virtual vector deleting destructor sits at vtable `+0x04`.
 * - `+0x0c` (`m_pSecondaryArray`, `CSecondaryBufferItem*`): dynamically allocated polymorphic array whose virtual vector deleting destructor sits at vtable `+0x00`.
 * 
 * Algorithm & Side Effects:
 * 1. If `m_pRefCount == NULL`, does nothing and returns immediately.
 * 2. Decrements `*m_pRefCount`; if it reaches `0`:
 *    - Calls `delete[] m_pPrimaryArray` (checking the array cookie at `[ptr - 4]`: invokes vtable `+0x04` with flags `3` if non-zero, otherwise calls `operator delete(ptr - 4)` at `0x6b2306`).
 *    - Calls `delete[] m_pSecondaryArray` (similarly invoking vtable `+0x00` with flags `3` or `operator delete(ptr - 4)`).
 *    - Calls `operator delete(m_pRefCount)`.
 * 3. Clears `m_pRefCount`, `m_pPrimaryArray`, and `m_pSecondaryArray` to `NULL` unconditionally whenever `m_pRefCount` was originally non-null.
 * 
 * Modding & Codegen Notes:
 * MSVC 7.1's `delete[]` on a class with a virtual destructor automatically emits the exact `[ptr - 4]` cookie zero-check (`push 3; call [vtable+slot]` vs `operator delete(ptr - 4)`).
 */

class CPrimaryBufferItem {
public:
    virtual void Slot00();
    virtual ~CPrimaryBufferItem();
};

class CSecondaryBufferItem {
public:
    virtual ~CSecondaryBufferItem();
};

class CRefCountedBufferPair {
public:
    unsigned char m_pad00[4];
    int* m_pRefCount;
    CPrimaryBufferItem* m_pPrimaryArray;
    CSecondaryBufferItem* m_pSecondaryArray;

    void Release();
};

void CRefCountedBufferPair::Release() {
    if (m_pRefCount != 0) {
        --(*m_pRefCount);
        if (*m_pRefCount == 0) {
            if (m_pPrimaryArray != 0) {
                delete[] m_pPrimaryArray;
            }
            if (m_pSecondaryArray != 0) {
                delete[] m_pSecondaryArray;
            }
            delete m_pRefCount;
        }
        m_pRefCount = 0;
        m_pPrimaryArray = 0;
        m_pSecondaryArray = 0;
    }
}
