// Function: je_audio_0067676f
// Address:  0x0067676f (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:06:51.761Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_0067676f
/*
 * Notes:
 * CSoundObject::GetPosition() is a const getter method in Audio_Vorbis_Sound.cpp (BioWare Aurora Engine audio subsystem) that returns the 3D world-space position vector of a sound source object by value.
 * 
 * Parameters & Layout:
 * - this (ECX): Pointer to a CSoundObject instance.
 * - Hidden return-value pointer ([esp+0x4]): Caller-allocated 12-byte Vector3 buffer (x, y, z floats) passed on the stack per the MSVC x86 __thiscall struct-return ABI for aggregates larger than 8 bytes.
 * - Offset +0x268: Vector3 m_vPosition (three contiguous 32-bit floats at +0x268, +0x26c, and +0x270).
 * 
 * Algorithm & Side Effects:
 * Performs a pure, read-only 12-byte copy of m_vPosition from this + 0x268 into the caller-supplied Vector3 destination buffer, then returns the destination pointer in EAX. No object state is mutated and no external functions are called.
 * 
 * Edge Cases & Codegen:
 * Assumes a valid non-null this pointer and valid hidden return storage. Under MSVC 7.1 /O2 /Oy, the compiler advances ecx by 0x268, saves esi to copy the first two dwords into [edx] and [edx+0x4] while preserving the hidden return pointer in eax, copies the third dword via ecx into [edx+0x8], restores esi, and cleans the 4-byte hidden pointer argument with ret 0x4.
 */

#include "je_common.h"

class CSoundObject {
public:
    unsigned char m_pad00[0x268];
    Vector3 m_vPosition;

    Vector3 GetPosition() const;
};

Vector3 CSoundObject::GetPosition() const
{
    return m_vPosition;
}
