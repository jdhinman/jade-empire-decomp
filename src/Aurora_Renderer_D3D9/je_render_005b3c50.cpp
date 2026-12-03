// Function: je_render_005b3c50
// Address:  0x005b3c50 (539 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:06:19.580Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b3c50
/*
 * Notes:
 * Purpose: Constructor for an Aurora D3D9 renderer particle emitter node (node type 5) in Aurora_Renderer_D3D9.cpp. It constructs its 0x3c-byte base node (CAuroraNodeBase via je_render_005a2740), default-constructs embedded vector and dynamic-array subobjects, and populates default emitter configuration parameters.
 * 
 * Struct Layout & Offsets:
 * - 0x00..0x3b: CAuroraNodeBase (m_nType at +0x00 set to 5).
 * - 0x3c..0x58: Eight 32-bit emitter state/parameter fields zeroed.
 * - 0x5c, 0x7c, 0x9c, 0xbc: Four 32-byte fixed string buffers (update/render/blend/spawn modes) null-terminated at byte 0.
 * - 0xdc..0xeb: 16-byte texture/ResRef buffer zero-filled via memset(m_resRef, 0, 16) followed by m_resRef[0] = 0.
 * - 0xec..0xfc: Control flags and indices (int32 at +0xec and +0xf0, uint16 at +0xf4, uint8 at +0xf6, sentinel -1 at +0xf8, int32 at +0xfc).
 * - 0x100..0x12c: Nine zeroed floats (+0x100..+0x120) and an RGB color triplet (+0x124..+0x12c) defaulted to 255.0f (0x437f0000).
 * - 0x130..0x150: Three 12-byte 3D vector members default-constructed to (0, 0, 0) in member declaration order before +0x1d8.
 * - 0x154..0x1d4: Emitter float parameters (+0x154..+0x1d0), with +0x1a0 and +0x1c0 set to 1.0f (0x3f800000), plus a boolean/byte flag at +0x1d4.
 * - 0x1d8..0x1e3: Dynamic array container (m_pData, m_nCount, m_nCapacity) zeroed and initialized by calling Allocate(0) (je_render_0059a1d0).
 * - 0x1e4: Trailing 32-bit field zeroed.
 * 
 * ABI & Codegen Rationale: Under MSVC .NET 2003 /O2 /Oi /EHsc, inheriting from a base class with a non-trivial destructor generates the fs:0x0 SEH frame, saves this at [esp+0xc], and advances trylevel from -1 to 0 right before the potentially throwing Allocate(0) call on m_1d8. No trylevel increment is needed afterward because all remaining statements are non-throwing memory stores. Intrinsic memset on the 16-byte buffer at +0xdc emits the 4-dword zero loop via edx/ecx while preserving eax for the trailing byte store.
 * 
 * Edge Cases & Modding Notes: Because Allocate(0) can throw after CAuroraNodeBase has been constructed, binary mods hooking or extending this class must preserve the 0x3c base layout and SEH unwinding contract. Tweaking default emitter color (+0x124..+0x12c) or unit scale factors (+0x1a0, +0x1c0) affects newly instantiated emitters before MDL/controller overrides are applied.
 */

#include "je_common.h"
#include <string.h>

struct CAuroraNodeBase {
    int32_t m_nType;
    uint8_t m_padBase[0x38];
    CAuroraNodeBase(void* pParent);
    ~CAuroraNodeBase();
};

struct ZeroVec3 {
    float x, y, z;
    ZeroVec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct EmitterArray {
    void* m_pData;
    int32_t m_nCount;
    int32_t m_nCapacity;
    void Allocate(int32_t nSize);
    EmitterArray() {
        m_nCount = 0;
        m_nCapacity = 0;
        m_pData = 0;
        Allocate(0);
    }
};

struct sub_005b3c50 : public CAuroraNodeBase {
    int32_t m_3c;
    int32_t m_40;
    int32_t m_44;
    int32_t m_48;
    int32_t m_4c;
    int32_t m_50;
    int32_t m_54;
    int32_t m_58;
    char m_sz5c[32];
    char m_sz7c[32];
    char m_sz9c[32];
    char m_szbc[32];
    char m_resRef[16];
    int32_t m_ec;
    int32_t m_f0;
    uint16_t m_f4;
    uint8_t m_f6;
    uint8_t m_padF7;
    int32_t m_f8;
    int32_t m_fc;
    float m_100[9];
    float m_124[3];
    ZeroVec3 m_130;
    ZeroVec3 m_13c;
    ZeroVec3 m_148;
    float m_154[15];
    float m_190[4];
    float m_1a0;
    float m_1a4[7];
    float m_1c0;
    float m_1c4[4];
    uint8_t m_1d4;
    uint8_t m_pad1d5[3];
    EmitterArray m_1d8;
    int32_t m_1e4;

    sub_005b3c50(void* pParent);
};

sub_005b3c50::sub_005b3c50(void* pParent)
    : CAuroraNodeBase(pParent)
{
    m_nType = 5;
    m_f0 = 0;
    memset(m_resRef, 0, sizeof(m_resRef));
    m_resRef[0] = 0;
    m_58 = 0;
    m_3c = 0;
    m_ec = 0;
    m_40 = 0;
    m_44 = 0;
    m_f6 = 0;
    m_48 = 0;
    m_1e4 = 0;
    m_f4 = 0;
    m_4c = 0;
    m_50 = 0;
    m_54 = 0;
    m_sz5c[0] = 0;
    m_sz7c[0] = 0;
    m_sz9c[0] = 0;
    m_szbc[0] = 0;
    m_fc = 0;
    m_f8 = -1;
    m_100[0] = 0.0f;
    m_100[1] = 0.0f;
    m_100[2] = 0.0f;
    m_100[3] = 0.0f;
    m_100[4] = 0.0f;
    m_100[5] = 0.0f;
    m_100[6] = 0.0f;
    m_100[7] = 0.0f;
    m_100[8] = 0.0f;
    m_124[0] = 255.0f;
    m_124[1] = 255.0f;
    m_124[2] = 255.0f;
    m_154[0] = 0.0f;
    m_154[1] = 0.0f;
    m_154[2] = 0.0f;
    m_154[3] = 0.0f;
    m_154[4] = 0.0f;
    m_154[5] = 0.0f;
    m_154[6] = 0.0f;
    m_154[7] = 0.0f;
    m_154[8] = 0.0f;
    m_154[9] = 0.0f;
    m_154[10] = 0.0f;
    m_154[11] = 0.0f;
    m_154[12] = 0.0f;
    m_154[13] = 0.0f;
    m_154[14] = 0.0f;
    m_1a0 = 1.0f;
    m_1c0 = 1.0f;
    m_190[0] = 0.0f;
    m_190[1] = 0.0f;
    m_190[2] = 0.0f;
    m_190[3] = 0.0f;
    m_1a4[0] = 0.0f;
    m_1a4[1] = 0.0f;
    m_1a4[2] = 0.0f;
    m_1a4[3] = 0.0f;
    m_1a4[4] = 0.0f;
    m_1a4[5] = 0.0f;
    m_1a4[6] = 0.0f;
    m_1c4[0] = 0.0f;
    m_1c4[1] = 0.0f;
    m_1c4[2] = 0.0f;
    m_1c4[3] = 0.0f;
    m_1d4 = 0;
}
