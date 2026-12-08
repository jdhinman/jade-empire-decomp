// Function: je_audio_00676e40
// Address:  0x00676e40 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T20:09:38.854Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00676e40
/*
 * Notes:
 * CAudioChannel::Reset is a tiny setter in Audio_Vorbis_Sound.cpp: it writes 0 into the lock/state counter at offset 0x20 of the object and ignores its int argument (the argument exists only to preserve the callee-cleanup ABI, hence ret 0x4). It is a leaf function: no calls, no stack frame, no /GS cookie, no SEH. The field is a 32-bit int, so the store is a single mov dword ptr [ecx+0x20],0. Declaring it as an out-of-line member function (not a constructor and not inline) is what keeps the object pointer in ECX; the constructor variant emits mov eax,ecx first because MSVC constructors return the object pointer in EAX. Useful when modding audio code: the field at +0x20 is a per-channel counter that Reset clears, so hooking Reset before a mix pass gives a clean locked-state baseline.
 */

class CAudioChannel
{
public:
    void Reset(int nFlags);

private:
    char m_pad[0x20];
    int  m_nLockCount;
};

void CAudioChannel::Reset(int nFlags)
{
    m_nLockCount = 0;
}
