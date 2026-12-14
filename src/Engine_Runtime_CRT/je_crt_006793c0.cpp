// Function: je_crt_006793c0
// Address:  0x006793c0 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:53:42.140Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006793c0
/*
 * Notes:
 * CAudioController::IsChannelActive tests whether the global audio subsystem currently holds an active channel pointer. Using the __thiscall convention with one unused 32-bit stack parameter nUnused (cleaned via ret 0x4), the method loads the global g_pAudioSystem pointer and compares the pointer field m_pActiveChannel at offset +0x260 against zero.
 * 
 * It returns true (1 in al) if m_pActiveChannel is non-null and false (0 in al) otherwise. The method performs no writes, locks, or calls, and does not reference the this pointer.
 * 
 * Under MSVC 7.1 /O2, returning g_pAudioSystem->m_pActiveChannel != 0 as a bool compiles to the exact 5-instruction sequence (mov ecx, [g_pAudioSystem]; xor eax, eax; cmp [ecx+0x260], eax; setne al; ret 0x4) matching all 20 bytes.
 */

struct CAudioSystem {
    unsigned char m_pad000[0x260];
    void* m_pActiveChannel;
};

extern CAudioSystem* g_pAudioSystem;

class CAudioController {
public:
    bool IsChannelActive(int nUnused);
};

bool CAudioController::IsChannelActive(int nUnused) {
    return g_pAudioSystem->m_pActiveChannel != 0;
}
