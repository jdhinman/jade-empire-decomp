// Function: je_game_006815b0
// Address:  0x006815b0 (153 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:02:14.997Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006815b0
/*
 * Notes:
 * Purpose: Virtual destructor for a derived game logic object in BioWare_GameLogic.cpp (size >= 0x278 bytes), responsible for resetting the object vtable pointer and destroying five owned member subobjects in reverse declaration order before invoking its polymorphic base-class destructor (je_game_00685d80).
 * 
 * Struct Layout & Offsets:
 * - +0x000..+0x127 (0x128 bytes): Polymorphic base class (vtable pointer at +0x000 overwritten on entry; base destructor je_game_00685d80 called last on `this`).
 * - +0x128 (4-byte pointer within owned buffer/array member): Heap buffer pointer freed unconditionally via C++ `delete[]` / `operator delete` (je_crt_006b2306) inside an inlined member destructor; followed by 0x7c bytes of POD fields/padding (+0x12c..+0x1a7).
 * - +0x1a8 and +0x1b4 (two 0x0c-byte render subobjects): Destroyed via `__thiscall` destructor je_render_005a1a50 in reverse order (+0x1b4 then +0x1a8).
 * - +0x1c0 and +0x21c (two 0x5c-byte audio subobjects): Destroyed via `__thiscall` destructor je_audio_006766e0 in reverse order (+0x21c then +0x1c0).
 * 
 * ABI & Codegen Rationale: Uses standard MSVC .NET 2003 `__thiscall` (`this` passed in `ecx`, preserved in `esi` and spilled to `[esp+0x4]` for SEH funclets) with `/EHsc` synchronous C++ exception handling (`fs:0x0`). Because the destructor body is empty, MSVC skips state 5 and enters EH state 4 directly before destroying `+0x21c`, stepping down through states 3 (`+0x1c0`), 2 (`+0x1b4`), 1 (`+0x1a8`), 0 (inlined `delete[]` on `+0x128`, stored at `[esp+0x14]` after `push eax`), and `-1` (`0xffffffff`) before calling the base destructor. Using C++ `delete[]` rather than `extern "C" free` is essential because `/EHsc` treats `operator delete` as potentially throwing and therefore emits the state-0 store before the call.
 * 
 * Edge Cases: `delete[]` / `operator delete` safely handles a null pointer at `+0x128` without an explicit branch; if any member destructor throws, the SEH unwind table cleanly destroys only the remaining earlier members and the base subobject.
 */

#include "je_common.h"

struct BaseGameObj {
    uint8_t pad[0x124];
    virtual ~BaseGameObj();
};

struct OwnedBuffer {
    uint8_t* data;
    ~OwnedBuffer() {
        delete[] data;
    }
};

struct RenderSlot {
    uint8_t raw[0x0c];
    ~RenderSlot();
};

struct AudioSlot {
    uint8_t raw[0x5c];
    ~AudioSlot();
};

class sub_006815b0 : public BaseGameObj {
public:
    OwnedBuffer m_buf;
    uint8_t m_pad12c[0x7c];
    RenderSlot m_render0;
    RenderSlot m_render1;
    AudioSlot m_audio0;
    AudioSlot m_audio1;

    virtual ~sub_006815b0();
};

sub_006815b0::~sub_006815b0() {
}
