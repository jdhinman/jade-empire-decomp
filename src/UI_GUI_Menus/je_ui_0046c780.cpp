// Function: je_ui_0046c780
// Address:  0x0046c780 (151 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:36:31.295Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0046c780
/*
 * Notes:
 * CUISharedResource::ReleaseSharedData (0x0046c780, 151 B) decrements an intrusive shared reference count and destroys two polymorphic arrays plus the reference counter when the count reaches zero.
 * 
 * Subsystem & Role:
 * Part of the Aurora UI / shared resource management layer. Releases a reference to shared heap-allocated arrays `m_pEntriesA` and `m_pEntriesB`, ensuring deterministic teardown when the last owner detaches and clearing all three pointers on `this`.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx` -> `esi`): `CUISharedResource` instance.
 * - `this + 0xc8` (`m_pRefCount`): heap-allocated `int*` shared reference count.
 * - `this + 0xcc` (`m_pEntriesA`): array of polymorphic objects with a virtual destructor at vtable slot 1 (`+0x04`).
 * - `this + 0xd0` (`m_pEntriesB`): array of polymorphic objects with a virtual destructor at vtable slot 0 (`+0x00`).
 * 
 * Algorithm & Side Effects:
 * 1. If `m_pRefCount == 0`, returns immediately without modifying state.
 * 2. Decrements `*m_pRefCount`; if it reaches `0`, executes `delete[] m_pEntriesA`, `delete[] m_pEntriesB`, and `delete m_pRefCount`.
 * 3. Nulls out `m_pRefCount`, `m_pEntriesA`, and `m_pEntriesB` on `this` regardless of whether other references remain.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` compiles `delete[]` on polymorphic classes by inspecting the array element-count cookie at `[ecx - 4]`, invoking the vector deleting destructor with flags `3` (`call [vtable+4]` / `call [vtable+0]`) when non-zero, or freeing `[ecx - 4]` directly via `operator delete` when zero.
 */

class CSharedEntryA {
public:
    virtual void VFunc00();
    virtual ~CSharedEntryA();
};

class CSharedEntryB {
public:
    virtual ~CSharedEntryB();
};

class CUISharedResource {
public:
    unsigned char m_pad00[0xc8];
    int* m_pRefCount;
    CSharedEntryA* m_pEntriesA;
    CSharedEntryB* m_pEntriesB;

    void ReleaseSharedData();
};

void CUISharedResource::ReleaseSharedData() {
    if (m_pRefCount != 0) {
        (*m_pRefCount)--;
        if (*m_pRefCount == 0) {
            delete[] m_pEntriesA;
            delete[] m_pEntriesB;
            delete m_pRefCount;
        }
        m_pRefCount = 0;
        m_pEntriesA = 0;
        m_pEntriesB = 0;
    }
}
