// Function: je_game_00668c10
// Address:  0x00668c10 (123 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:45:55.864Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00668c10
/*
 * Notes:
 * This destructor tears down a BioWare game-logic object that stores two independently owned heap buffers. Layout observed from the listing: live-count A at +0x14, pointer A at +0x18, unused dword at +0x1c, live-count B at +0x20, pointer B at +0x24, and a 12-byte managed member at +0x28 whose destructor is the shared CExoString-style cleanup. If a count is already zero the matching buffer is left untouched, so callers that steal a buffer must also clear the count or this destructor will free it. After a successful release both the pointer and the count are written back to zero, making a second destructor call safe for those two slots. The member at +0x28 is destroyed after both buffers, and the SEH frame exists solely so that member is unwound if a later destructor throws. Mods that replace either buffer must use the same allocator this destructor frees through, and must not leave a nonzero count with a dangling pointer.
 */

extern void __cdecl je_free(void* p);
struct Mem668c10 {
    ~Mem668c10();
};
struct Obj668c10 {
    char pad[0x14];
    int m_nA;
    void* m_pA;
    int m_pad1c;
    int m_nB;
    void* m_pB;
    Mem668c10 m_mem;
    ~Obj668c10();
};
Obj668c10::~Obj668c10() {
    if (m_nA != 0) {
        if (m_pA != 0) {
            je_free(m_pA);
        }
        m_pA = 0;
        m_nA = 0;
    }
    if (m_nB != 0) {
        if (m_pB != 0) {
            je_free(m_pB);
        }
        m_pB = 0;
        m_nB = 0;
    }
}
