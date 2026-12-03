// Function: je_game_00680a40
// Address:  0x00680a40 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:44:40.168Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00680a40
/*
 * Notes:
 * Purpose: GameResourceLoader::sub_00680a40 (VA 0x00680a40, 147 bytes, BioWare_GameLogic.cpp, called by je_game_00680ae0) constructs a 16-byte local resource reference (LocalResRef, initialized by je_res_00656be0) from a 12-byte by-value resource key parameter (ResourceKey, destroyed by je_render_005a1a50). It invokes the internal loader method (je_game_00680790) with the address of the local resource reference and a zero flag, validates the resulting resource handle via vtable slot +0x04, and marks the loader state as loaded on success.
 * 
 * Struct offsets: GameResourceLoader stores a ResourceHandle* pointer at +0x08 (m_pHandle) and an int32_t loaded flag at +0x1C (m_bLoaded). ResourceHandle exposes a virtual table with an initial slot at +0x00 and an int32_t IsValid() query at +0x04. ResourceKey is a 12-byte value type (3 uint32_t fields) with a non-trivial destructor; LocalResRef is a 16-byte value type (4 uint32_t words) with a non-trivial constructor and trivial destructor.
 * 
 * ABI and codegen rationale: As a non-static __thiscall member function taking a 12-byte by-value object, the callee cleans 0x0C bytes on return (ret 0xc). Under MSVC .NET 2003 /EHsc, the by-value parameter with a potentially throwing destructor produces the fs:0x0 SEH prologue, sets unwind state 0 at entry, and resets state to -1 right before calling ~ResourceKey() on both exit paths. Backing the 16-byte LocalResRef with uint32_t words rather than a char[16] array prevents /GS from emitting a stack cookie, keeping the local frame at exactly 0x10 bytes. An early return on !m_pHandle->IsValid() matches the exact jne branch layout and dual epilogue instruction scheduling.
 * 
 * Edge cases: m_pHandle at this+0x08 is dereferenced unconditionally after LoadInternal(&resRef, 0), so hooks replacing LoadInternal must always populate a valid ResourceHandle pointer. On failure (IsValid() == 0), m_bLoaded at this+0x1C is left unmodified rather than explicitly reset to 0.
 */

#include "je_common.h"

struct ResourceKey {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    ~ResourceKey();
};

struct LocalResRef {
    uint32_t m_words[4];
    LocalResRef(const ResourceKey& key);
};

struct ResourceHandle {
    virtual void Destroy();
    virtual int32_t IsValid();
};

class GameResourceLoader {
public:
    uint32_t m_pad0;
    uint32_t m_pad4;
    ResourceHandle* m_pHandle;
    uint32_t m_padC;
    uint32_t m_pad10;
    uint32_t m_pad14;
    uint32_t m_pad18;
    int32_t m_bLoaded;

    void LoadInternal(const LocalResRef* resRef, int32_t flags);
    int32_t sub_00680a40(ResourceKey key);
};

int32_t GameResourceLoader::sub_00680a40(ResourceKey key) {
    LocalResRef resRef(key);
    LoadInternal(&resRef, 0);
    if (!m_pHandle->IsValid()) {
        return 0;
    }
    m_bLoaded = 1;
    return 1;
}
