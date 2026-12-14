// Function: je_render_005ca180
// Address:  0x005ca180 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:04:57.238Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ca180
/*
 * Notes:
 * Subsystem & Role:
 * SubmitRenderBatch() is a C-style global forwarding thunk in Aurora_Renderer_D3D9.cpp that dispatches a 5-argument rendering call to the active global CAuroraRenderDevice singleton (stored at 0x0076f74c) through virtual table slot 1 (+0x04).
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: __cdecl (caller cleans 20 bytes of stack arguments, plain ret, 32-bit integer result returned in EAX).
 * - Parameters: five 32-bit values (nType, nStart, nCount, nFlags, nStream) at [esp+0x04] through [esp+0x14] on entry.
 * - Global singleton: g_pRenderDevice (CAuroraRenderDevice* at 0x0076f74c), assumed non-null; virtual slot 1 (offset +0x04) is a 5-argument __thiscall method DrawPrimitiveBatch.
 * 
 * Algorithm & Side Effects:
 * Loads the global render device pointer into ECX, reads its vtable pointer into EAX, forwards all five parameters in right-to-left stack order, invokes vtable slot +0x04, and returns its result directly in EAX.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) streams all five parameters through EDX using a constant [esp+0x14] displacement (because each preceding push decrements ESP by 4 bytes, keeping the next argument at +0x14), interleaving the g_pRenderDevice and vtable loads after the first argument load, and relies on the __thiscall callee to clean the 20 pushed bytes before plain ret.
 */

class CAuroraRenderDevice {
public:
    virtual void VSlot00() = 0;
    virtual int DrawPrimitiveBatch(int nType, int nStart, int nCount, int nFlags, int nStream) = 0;
};

extern CAuroraRenderDevice* g_pRenderDevice;

int __cdecl SubmitRenderBatch(int nType, int nStart, int nCount, int nFlags, int nStream) {
    return g_pRenderDevice->DrawPrimitiveBatch(nType, nStart, nCount, nFlags, nStream);
}
