// Function: je_game_00680ae0
// Address:  0x00680ae0 (621 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:11:47.495Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00680ae0
/*
 * Notes:
 * Purpose: ResourceTable::sub_00680ae0 (BioWare_GameLogic.cpp, VA 0x00680AE0, 621 bytes) resolves and caches a resource/table entry keyed by a 16-bit ID (`id`) and an 8-bit variant selector (`mode`), returning a 12-byte BioWare string object (`BioString`) by value. If the table is already loaded (`m_bLoaded != 0`) and matches both cached keys (`m_nCachedId == id && m_nCachedMode == mode`), it skips reloading and immediately delegates to `je_render_006801f0` (`GetCurrentEntry`) to construct the return value directly in the caller's return slot.
 * 
 * Struct Layout & Callees:
 * - `this` (`esi`): `m_pStream` at `+0x08` (interface pointer whose vtable slot `+0x18` closes/releases the active resource), `m_bLoaded` (`uint32_t`) at `+0x1c`, `m_nCachedId` (`uint16_t`) at `+0x20`, and `m_nCachedMode` (`uint8_t`) at `+0x22`.
 * - 12-byte `BioString` methods: default ctor `je_crt_00653480`, C-string ctor `je_crt_006534b0`, copy ctor `je_crt_00653540`, `operator=(const char*)` `je_crt_006537b0`, `operator=(const BioString&)` `je_crt_00653700`, `operator+(const BioString&) const` `je_crt_00653c70`, and dtor `je_render_005a1a50`.
 * - Member helpers: `LoadFile(BioString)` (`je_game_00680a40`, takes a 12-byte `BioString` by value and returns non-zero `int32_t` on success) and `GetCurrentEntry()` (`je_render_006801f0`, returns `BioString` by value).
 * 
 * ABI & MSVC .NET 2003 Codegen Rationale:
 * - Uses `__thiscall` (`this` in `ecx`, callee-cleanup `ret 0xc`) with 3 stack slots: hidden `sret` pointer at `[esp+0x74]` (returned in `eax`), `uint16_t id` at `[esp+0x78]`, and `mode` byte at `[esp+0x7c]`.
 * - Under `/O2 /EHsc`, returning a non-trivial 12-byte UDT installs an `fs:0x0` SEH frame with a `0x58`-byte local frame containing the 4-byte return-constructed bitmask (`[esp+0x0c]`), local `path` (`[esp+0x10]`, EH state 1), and six 12-byte `BioString` temporaries (`[esp+0x1c..0x63]`, EH states 2..7) produced by `path = path + suffix` across the three `switch (mode)` cases. Passing `path` by value to `LoadFile` subtracts `0xc` from `esp`, copy-constructs onto the outgoing stack frame, and reuses the dead `id` stack slot (`[esp+0x78]`, accessed as `[esp+0x84]` after `sub esp, 0xc`) to spill `esp`.
 * - `switch (id)` compiles to a binary search pivoted at `0xfffe` with tail-merged `operator=(const char*)`, while `switch (mode)` emits cases 0/1/2 in reverse order with EH states assigned in source order.
 * 
 * Edge Cases & Modding Notes:
 * - Unrecognized `id` values (outside `{0, 1, 0xfffe, 0xffff}`), unrecognized `mode` values (outside `{0, 1, 2}` when `id` is not `0xfffe`/`0xffff`), or a `0` return from `LoadFile` return an empty/default-string `BioString` without updating `m_nCachedId`/`m_nCachedMode`, though any previously loaded stream has already been closed and `m_bLoaded` cleared to 0. Special IDs `0xfffe` and `0xffff` bypass the `mode` suffix switch completely and load their base path directly.
 */

#include "je_common.h"

struct BioString {
    char *m_pData;
    uint32_t m_nLength;
    uint32_t m_nCapacity;

    BioString();
    BioString(const char *str);
    BioString(const BioString &other);
    ~BioString();
    BioString &operator=(const char *str);
    BioString &operator=(const BioString &other);
    BioString operator+(const BioString &other) const;
};

struct StreamBase {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void Close();
};

struct ResourceTable {
    uint32_t m_nField00;
    uint32_t m_nField04;
    StreamBase *m_pStream;
    uint32_t m_nField0C;
    uint32_t m_nField10;
    uint32_t m_nField14;
    uint32_t m_nField18;
    uint32_t m_bLoaded;
    uint16_t m_nCachedId;
    uint8_t m_nCachedMode;
    uint8_t m_nPad23;

    int32_t LoadFile(BioString path);
    BioString GetCurrentEntry();
    BioString sub_00680ae0(uint16_t id, uint32_t modeArg);
};

BioString ResourceTable::sub_00680ae0(uint16_t id, uint32_t modeArg) {
    BioString path;
    uint8_t mode = (uint8_t)modeArg;
    if (!m_bLoaded || m_nCachedId != id || m_nCachedMode != mode) {
        if (m_bLoaded) {
            m_bLoaded = 0;
            m_pStream->Close();
        }
        switch (id) {
            case 0:
                path = "base0";
                break;
            case 1:
                path = "base1";
                break;
            case 0xfffe:
                path = "base_fffe";
                break;
            case 0xffff:
                path = "base_ffff";
                break;
            default:
                return BioString("");
        }
        if (id != 0xfffe && id != 0xffff) {
            switch (mode) {
                case 0:
                    path = path + "_m0";
                    break;
                case 1:
                    path = path + "_m1";
                    break;
                case 2:
                    path = path + "_m2";
                    break;
                default:
                    return BioString("");
            }
        }
        if (!LoadFile(path)) {
            return BioString("");
        }
        m_nCachedId = id;
        m_nCachedMode = mode;
    }
    return GetCurrentEntry();
}
