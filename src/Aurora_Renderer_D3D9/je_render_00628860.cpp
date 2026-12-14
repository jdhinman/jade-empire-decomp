// Function: je_render_00628860
// Address:  0x00628860 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:22:45.213Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00628860
/*
 * Notes:
 * ShutdownAurMeshBatchManager is a renderer teardown helper in Aurora_Renderer_D3D9.cpp (called from renderer shutdown at 0x005d4740) that safely destroys the global CAurMeshBatchManager singleton stored at 0x007ed760.
 * 
 * Parameters and globals: takes no parameters (plain cdecl void() returning via ret) and operates directly on the global singleton pointer g_pAurMeshBatchManager (0x007ed760). It invokes the non-virtual destructor CAurMeshBatchManager::~CAurMeshBatchManager (0x00628120) and CRT operator delete (0x006b2306).
 * 
 * Algorithm and invariants: loads g_pAurMeshBatchManager and returns immediately if it is already NULL, making repeated shutdown calls idempotent. When non-null, it destroys the object via C++ delete (running the destructor first, then freeing the heap block) and resets the global pointer to NULL so subsequent renderer passes or shutdown hooks cannot dereference freed memory.
 * 
 * Codegen: compiled as a 39-byte function with zero local stack frame. MSVC 7.1 shrink-wraps PUSH ESI / POP ESI inside the non-null branch, preserving the singleton pointer across the destructor call so it can be passed directly to operator delete before zeroing the global pointer.
 */

#include "je_common.h"

class CAurMeshBatchManager {
public:
    ~CAurMeshBatchManager();
};

extern CAurMeshBatchManager* g_pAurMeshBatchManager;

void ShutdownAurMeshBatchManager() {
    if (g_pAurMeshBatchManager != 0) {
        delete g_pAurMeshBatchManager;
        g_pAurMeshBatchManager = 0;
    }
}
