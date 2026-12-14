// Function: je_audio_00676a90
// Address:  0x00676a90 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:00:12.583Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00676a90
/*
 * Notes:
 * CSoundStreamHost::AttachStreamBuffer (0x00676a90, 17 B) in the Jade Empire audio streaming subsystem binds a CSoundStreamBuffer instance to the host object and resets the buffer's playback read offset to zero.
 * 
 * Parameters & Layout:
 * - this (ecx): CSoundStreamHost instance storing CSoundStreamBuffer* m_pStreamBuffer at offset +0x20.
 * - pBuffer (CSoundStreamBuffer*): non-null stream buffer object with unsigned int m_nReadOffset at offset +0x1c.
 * 
 * Behavior & Invariants:
 * 1. Stores pBuffer into this->m_pStreamBuffer (+0x20).
 * 2. Resets pBuffer->m_nReadOffset (+0x1c) to 0 so subsequent audio decoding or streaming reads begin at the start of the buffer.
 * 3. Assumes pBuffer is non-null (no null check is performed before dereferencing [eax+0x1c]).
 * 
 * Compiler Codegen Notes:
 * Compiles to a 4-instruction __thiscall leaf function (mov eax,[esp+4]; mov [ecx+0x20],eax; mov dword ptr [eax+0x1c],0; ret 4) with zero stack frame and no callee-saved register spills.
 */

struct CSoundStreamBuffer {
    unsigned char m_pad00[0x1c];
    unsigned int m_nReadOffset;
};

struct CSoundStreamHost {
    unsigned char m_pad00[0x20];
    CSoundStreamBuffer* m_pStreamBuffer;

    void AttachStreamBuffer(CSoundStreamBuffer* pBuffer);
};

void CSoundStreamHost::AttachStreamBuffer(CSoundStreamBuffer* pBuffer) {
    m_pStreamBuffer = pBuffer;
    pBuffer->m_nReadOffset = 0;
}
