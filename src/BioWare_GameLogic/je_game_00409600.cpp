// Function: je_game_00409600
// Address:  0x00409600 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:06:04.902Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00409600
/*
 * Notes:
 * CClientExoApp::SetStateBuffer (0x00409600, BioWare_GameLogic.cpp) is a __thiscall setter on the client application object that frees any previously owned heap allocation at offset +0xEB94 before storing a replacement pointer.
 * 
 * Layout & Parameters:
 * - ECX: CClientExoApp* this. Offset +0xEB94 holds m_pStateBuffer (void*, an owned heap-allocated buffer/POD object freed via CRT operator delete at 0x006B2306).
 * - [esp+0x4]: void* pNewBuffer (new pointer stored into m_pStateBuffer, may be NULL).
 * - [esp+0x8]: int bUnused (second stack parameter unused by this implementation; callee cleans 8 bytes via ret 0x8).
 * 
 * Behavior & Side Effects:
 * - If m_pStateBuffer is non-null, releases it via operator delete (0x006B2306) and then assigns m_pStateBuffer = pNewBuffer.
 * - If m_pStateBuffer is NULL, skips the deallocation call and directly stores pNewBuffer.
 * - Does not guard against self-assignment (pNewBuffer == m_pStateBuffer); callers (0x00409B00, 0x0040D9B0, 0x00429BA0, 0x00429DE0, 0x00448FC0, 0x004A0850) pass a freshly allocated buffer or NULL.
 * 
 * Codegen Notes:
 * - Under MSVC 7.1 /O2, the compiler tail-duplicates the final store and epilogue ('mov [esi+0xEB94], reg; pop esi; ret 8') into both the post-delete path (using EAX) and the null-skip path (using ECX) to eliminate an unconditional jump.
 */

class CClientExoApp {
public:
    uint8_t m_pad0000[0xEB94];
    void* m_pStateBuffer;

    void SetStateBuffer(void* pNewBuffer, int bUnused);
};

void CClientExoApp::SetStateBuffer(void* pNewBuffer, int bUnused) {
    if (m_pStateBuffer) {
        delete[] (char*)m_pStateBuffer;
    }
    m_pStateBuffer = pNewBuffer;
}
