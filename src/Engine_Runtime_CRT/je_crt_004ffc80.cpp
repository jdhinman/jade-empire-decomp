// Function: je_crt_004ffc80
// Address:  0x004ffc80 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:15:35.630Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ffc80
/*
 * Notes:
 * Existence query method CResourceProvider::HasEntry in Engine_Runtime_CRT.cpp (called across game logic at 0x004431b0, 0x0045c3a0, 0x0045c980, 0x004bf770, and 0x004c6dd0) that resolves an index to a lookup key via virtual dispatch and probes the backing resource table to test whether a matching entry exists.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `CResourceProvider*`):
 *   - `+0x00`: vtable pointer; slot 10 (`+0x28`, `ResolveKey`) maps `nIndex` to a 32-bit lookup key.
 *   - `+0x40`: `m_pTable` (`CResourceTable*`), backing table object whose vtable slot 9 (`+0x24`, `QueryEntry`) takes `(nKey, &nOutA, &nOutB)` and returns a non-zero status on hit.
 * - `nIndex` (`uint32_t`, stack arg `[esp+4]`, callee-cleaned `ret 0x4`): input index; its stack slot is reused as the second scratch output pointer (`&nIndex`) for `QueryEntry`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `this->ResolveKey(nIndex)` (`vtable+0x28`) to compute `nKey`.
 * 2. Checks `m_pTable != NULL`; if null, returns `0` immediately.
 * 3. Invokes `m_pTable->QueryEntry(nKey, &nLocal, &nIndex)` (`vtable+0x24`), discarding the two out-parameters and normalizing the return value to `0` or `1` (`!= 0`).
 * 
 * Compiler Codegen:
 * - MSVC 7.1 `/O2` allocates a single 4-byte local (`push ecx`), reuses `nIndex`'s parameter slot (`lea esi, [esp+0xc]`) for the third argument, and emits the classic `neg eax; sbb eax, eax; neg eax` idiom for `int`-returning `!= 0` boolean normalization.
 */

#include "je_common.h"

class CResourceTable {
public:
    virtual void DummyVFunc00();
    virtual void DummyVFunc01();
    virtual void DummyVFunc02();
    virtual void DummyVFunc03();
    virtual void DummyVFunc04();
    virtual void DummyVFunc05();
    virtual void DummyVFunc06();
    virtual void DummyVFunc07();
    virtual void DummyVFunc08();
    virtual int QueryEntry(uint32_t nKey, int* pOutA, uint32_t* pOutB);
};

class CResourceProvider {
public:
    virtual void DummyVFunc00();
    virtual void DummyVFunc01();
    virtual void DummyVFunc02();
    virtual void DummyVFunc03();
    virtual void DummyVFunc04();
    virtual void DummyVFunc05();
    virtual void DummyVFunc06();
    virtual void DummyVFunc07();
    virtual void DummyVFunc08();
    virtual void DummyVFunc09();
    virtual uint32_t ResolveKey(uint32_t nIndex);

    unsigned char m_pad04[0x3c];
    CResourceTable* m_pTable;

    int HasEntry(uint32_t nIndex);
};

int CResourceProvider::HasEntry(uint32_t nIndex) {
    uint32_t nKey = ResolveKey(nIndex);
    if (!m_pTable) {
        return 0;
    }
    int nLocal;
    return m_pTable->QueryEntry(nKey, &nLocal, &nIndex) != 0;
}
