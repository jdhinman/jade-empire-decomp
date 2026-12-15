// Function: je_audio_004b5dc0
// Address:  0x004b5dc0 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:07:04.065Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_004b5dc0
/*
 * Notes:
 * CAudioStreamCallback::OnSoundEvent(int nChannel, int nFlags, CSoundResourceHandle hResource, int nParam1, int nParam2) (Audio_Vorbis_Sound.cpp, __thiscall, 12 bytes) is an empty default callback/virtual method implementation in the Vorbis/audio subsystem whose sole runtime responsibility is running the destructor for its by-value resource-handle parameter before unwinding 24 bytes (0x18) of stack arguments.
 * 
 * Parameters & Layout:
 * - `this` (`CAudioStreamCallback*`, passed in `ecx`): unused by the no-op body.
 * - Stack arguments (`0x18` bytes total, `[esp+0x4]..[esp+0x1b]`): two 4-byte scalar arguments followed by an 8-byte by-value `CSoundResourceHandle` object at `[esp+0xc]` and two trailing 4-byte scalar arguments.
 * - `CSoundResourceHandle::~CSoundResourceHandle()` (at 0x004012a0): writes type tag `6` to `[this+0x0]` and debug poison sentinel `0xabacadab` to `[this+0x4]`.
 * 
 * Algorithm & Codegen Notes:
 * Under MSVC x86 `__thiscall` ABI, the callee owns destruction of by-value parameter objects with non-trivial destructors. With an empty body under MSVC 7.1 `/O2 /Oy`, the compiler emits no frame setup: it loads the address of `hResource` (`lea ecx, [esp+0xc]`), invokes `~CSoundResourceHandle()`, and returns while cleaning up 0x18 bytes (`ret 0x18`).
 */

struct CSoundResourceHandle {
    int m_nType;
    unsigned int m_nSentinel;
    ~CSoundResourceHandle();
};

class CAudioStreamCallback {
public:
    void OnSoundEvent(int nChannel, int nFlags, CSoundResourceHandle hResource, int nParam1, int nParam2);
};

void CAudioStreamCallback::OnSoundEvent(int nChannel, int nFlags, CSoundResourceHandle hResource, int nParam1, int nParam2) {
}
