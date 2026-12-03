// Function: je_crt_00563a90
// Address:  0x00563a90 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:49:19.064Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00563a90
/*
 * Notes:
 * Function je_crt_00563a90 (sub_00563a90, 143 bytes) is a non-virtual __thiscall C++ destructor for a composite runtime object of total size at least 0xd00 bytes (0xa3c + 0x2c4). It tears down six non-trivially destructible subobjects in reverse declaration order: LargeSubobj m_large2 at offset 0xa3c (je_crt_00517f60), LargeSubobj m_large1 at offset 0x778 (je_crt_00517f60), LargeSubobj m_large0 at offset 0x4b4 (je_crt_00517f60), MidSubobj m_mid1 at offset 0x2c4 (je_game_00513df0), MidSubobj m_mid0 at offset 0x0d4 (je_game_00513df0), and BaseSubobj at offset 0x000 (je_crt_0051e490). The stride between the two mid subobjects is 0x1f0 bytes (496 B) and between the three large subobjects is 0x2c4 bytes (708 B), while the base subobject occupies 0x0d4 bytes (212 B). Under MSVC .NET 2003 (/O2 /EHsc), the empty destructor installs a standard fs:0x0 SEH frame, spills `this` (esi) to [esp+0x4] for unwind funclets, initializes the EH try-state dword to 4 before calling the first subobject destructor, narrows subsequent decrements (3, 2, 1, 0) to byte stores, and writes 0xffffffff before destroying the base subobject. There is no vftable write, confirming non-polymorphic destruction, and no conditional branches or null checks; modders hooking or extending this layout must preserve member ordering and sizes to keep unwind states and offsets aligned.
 */

#include "je_common.h"

struct BaseSubobj {
    uint8_t m_data[0xd4];
    ~BaseSubobj();
};

struct MidSubobj {
    uint8_t m_data[0x1f0];
    ~MidSubobj();
};

struct LargeSubobj {
    uint8_t m_data[0x2c4];
    ~LargeSubobj();
};

struct sub_00563a90 : public BaseSubobj {
    MidSubobj m_mid0;
    MidSubobj m_mid1;
    LargeSubobj m_large0;
    LargeSubobj m_large1;
    LargeSubobj m_large2;
    ~sub_00563a90();
};

sub_00563a90::~sub_00563a90() {
}
