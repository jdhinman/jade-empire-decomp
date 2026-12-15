// Function: je_render_00596c80
// Address:  0x00596c80 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:01:59.895Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00596c80
/*
 * Notes:
 * Switches the active Direct3D 9 render device instance in the Aurora D3D9 renderer subsystem, shutting down any previously bound device, initializing the newly selected device slot, and refreshing global render state (SelectRenderDevice, __cdecl, 1 stack argument, ret).
 * 
 * Parameters & Global State:
 * - nDeviceIndex ([esp+0x4] on entry): Zero-based index into g_pRendererArray, or -1 to detach the active renderer without binding a replacement.
 * - g_nCurrentDeviceIndex (0x75d050): Tracks the currently active device index (initialized to -1).
 * - g_pRenderer (0x76ea40): Pointer to the currently active CD3DRenderer instance (0x5f4 / 1524 bytes per element).
 * - g_pRendererArray (0x76ea34): Base pointer to the contiguous array of enumerated CD3DRenderer device slots.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nResult = 0 (S_OK).
 * 2. If nDeviceIndex differs from g_nCurrentDeviceIndex:
 *    a. If g_pRenderer is non-null, calls g_pRenderer->Shutdown(1) and clears g_pRenderer to null.
 *    b. Stores nDeviceIndex into g_nCurrentDeviceIndex.
 *    c. If nDeviceIndex != -1, binds g_pRenderer = &g_pRendererArray[nDeviceIndex] and calls nResult = g_pRenderer->Initialize().
 * 3. Whenever nResult >= 0 (including the no-op and detach paths where nResult remains 0), invokes RefreshRenderDeviceState() to synchronize renderer state caches.
 * 4. Returns nResult (an HRESULT-style status code where negative values indicate failure).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 multiplies nDeviceIndex by sizeof(CD3DRenderer) = 1524 via ((idx << 7) - idx) * 3 * 4 (shl 7 / sub / lea *3 / lea *4), homes nResult in EDI initialized with xor edi, edi, and threads both early-equal and detach branches directly to RefreshRenderDeviceState() since nResult is statically known to be 0.
 */

#include "je_common.h"

struct CD3DRenderer {
    unsigned char m_pad00[0x5f4];

    void Shutdown(int bReleaseAll);
    int Initialize();
};

extern int g_nCurrentDeviceIndex;
extern CD3DRenderer* g_pRenderer;
extern CD3DRenderer* g_pRendererArray;

extern void RefreshRenderDeviceState();

int SelectRenderDevice(int nDeviceIndex) {
    int nResult = 0;

    if (g_nCurrentDeviceIndex != nDeviceIndex) {
        if (g_pRenderer != 0) {
            g_pRenderer->Shutdown(1);
            g_pRenderer = 0;
        }
        g_nCurrentDeviceIndex = nDeviceIndex;
        if (nDeviceIndex != -1) {
            g_pRenderer = &g_pRendererArray[nDeviceIndex];
            nResult = g_pRenderer->Initialize();
        }
    }

    if (nResult >= 0) {
        RefreshRenderDeviceState();
    }

    return nResult;
}
