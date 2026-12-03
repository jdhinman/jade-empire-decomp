// Function: je_crt_00467660
// Address:  0x00467660 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:04:31.605Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00467660
/*
 * Notes:
 * Purpose: Registry::sub_00467660 unregisters an item's key at item+0x20 via je_crt_00653700 when item is non-null, and if the registry flag at this+0x30 is non-zero and item is non-null, queries the item's owner via je_game_004d8180. When both owner and owner+0x248 are non-null, it constructs a 12-byte stack LocalKey (je_crt_00653540) from item+0x20, registers it against owner+0x248 via je_crt_00466b90, and destroys the local key via je_render_005a1a50. Struct offsets: this+0x30 (uint32_t m_enabled), item+0x20 (12-byte KeyData m_key), owner+0x248 (void* m_target). ABI/codegen rationale: __thiscall member function (ret 0x4) compiled under /O2 /Oy /EHsc; the 12-byte stack LocalKey with non-trivial destructor generates the fs:0x0 SEH frame with 0xc local bytes (total 0x18 cleanup), trylevel 0 before je_crt_00466b90, and trylevel -1 before ~LocalKey(). Storing owner->m_target in a named local variable after LocalKey construction triggers esi register coalescing instead of edx, while lazy callee-save places push esi inside the m_enabled && item guard. Edge cases: safely handles null item (skips both removal and re-registration), disabled registry (this+0x30 == 0 skips owner lookup), null owner, and null owner+0x248 (skips LocalKey construction and registration).
 */

#include "je_common.h"

struct KeyData {
    uint32_t m_data[3];
};

struct LocalKey {
    uint32_t m_words[3];
    LocalKey(const KeyData& key);
    ~LocalKey();
};

struct OwnerObject {
    uint8_t pad_00[0x248];
    void* m_target;
};

struct ItemObject {
    uint8_t pad_00[0x20];
    KeyData m_key;
    OwnerObject* GetOwner();
};

class Registry {
public:
    uint8_t pad_00[0x30];
    uint32_t m_enabled;

    void RemoveKey(const KeyData& key);
    void RegisterKey(void* target, const LocalKey& key);
    void sub_00467660(ItemObject* item);
};

void Registry::sub_00467660(ItemObject* item) {
    if (item != 0) {
        RemoveKey(item->m_key);
    }
    if (m_enabled != 0 && item != 0) {
        OwnerObject* owner = item->GetOwner();
        if (owner != 0 && owner->m_target != 0) {
            LocalKey localKey(item->m_key);
            void* target = owner->m_target;
            RegisterKey(target, localKey);
        }
    }
}
