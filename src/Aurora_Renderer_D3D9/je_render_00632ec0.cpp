// Function: je_render_00632ec0
// Address:  0x00632ec0 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:53:25.397Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00632ec0
/*
 * Notes:
 * Role and Subsystem:
 * CAurRenderCommand::ExecuteCommand (Aurora_Renderer_D3D9.cpp, VA 0x00632ec0) executes a synchronous 4-byte render stream/command payload bracketed by a lock pair, saving and restoring the stream's state around the write and incrementing two global renderer statistics counters before returning 1.
 * 
 * Parameters and Key Layout:
 * - this (ECX): CAurRenderCommand* command object.
 *   - +0x04: CRenderStream* m_pStream (stream/state object supporting SaveState at 0x006323f0 and RestoreState at 0x00632740).
 *   - +0x08: int m_nCommandData (4-byte payload passed by pointer to WriteRenderData at 0x005ca5a0).
 * - nParam ([esp+4], int, callee-cleaned via ret 4): unused virtual command parameter.
 * - Globals: 0x007ee0f0 (g_nRenderOpCount) and 0x0079e284 (g_nFrameOpCount), both 32-bit counters incremented by 1 on completion.
 * - Return value (EAX): always returns 1 (success).
 * 
 * Algorithm and Side Effects:
 * 1. Acquires the renderer lock via BeginRenderLock (0x00632260).
 * 2. Saves current stream state into a 4-byte stack local via m_pStream->SaveState(&nSavedState) (0x006323f0).
 * 3. Calls __cdecl WriteRenderData(&m_nCommandData, 4) (0x005ca5a0) to emit the 4-byte command payload.
 * 4. Restores stream state via m_pStream->RestoreState(nSavedState) (0x00632740).
 * 5. Releases the renderer lock via EndRenderLock (0x00632310).
 * 6. Increments both global counters (0x007ee0f0 and 0x0079e284) by 1 and returns 1.
 * 
 * Edge Cases and Invariants:
 * Straight-line execution with no error branches; assumes m_pStream (+0x04) is non-NULL and that SaveState/RestoreState are always balanced inside the BeginRenderLock/EndRenderLock critical section.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 (/O2 /Ob2 /Oi /Oy /G7): reserves the 4-byte stack local nSavedState with push ecx / pop ecx, reloads nSavedState from [esp+0xc] prior to cleaning up the 8-byte __cdecl arguments to 0x005ca5a0, and uses mov eax, 1 followed by two add [global], eax instructions (reusing EAX as the return value 1 under Pentium 4 /G7 tuning).
 */

#include "je_common.h"

extern "C" void BeginRenderLock();
extern "C" void EndRenderLock();
extern "C" void WriteRenderData(void* pData, int nSize);

class CRenderStream {
public:
    void SaveState(int* pOutState);
    void RestoreState(int nState);
};

extern int g_nRenderOpCount;
extern int g_nFrameOpCount;

class CAurRenderCommand {
public:
    unsigned char m_pad00[0x04];
    CRenderStream* m_pStream;
    int m_nCommandData;

    int ExecuteCommand(int nParam);
};

int CAurRenderCommand::ExecuteCommand(int nParam) {
    int nSavedState;
    BeginRenderLock();
    m_pStream->SaveState(&nSavedState);
    WriteRenderData(&m_nCommandData, 4);
    m_pStream->RestoreState(nSavedState);
    EndRenderLock();
    g_nRenderOpCount += 1;
    g_nFrameOpCount += 1;
    return 1;
}
