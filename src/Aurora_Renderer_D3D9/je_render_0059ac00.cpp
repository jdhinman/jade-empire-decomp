// Function: je_render_0059ac00
// Address:  0x0059ac00 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:55:55.574Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059ac00
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora D3D9 animated/flipbook texture subsystem (`SetFlipbookTextureFrame` in `Aurora_Renderer_D3D9.cpp`). Resolves a texture handle to its `CAurFlipbookTexture` instance, computes total grid cells (`rows * cols`), wraps or clamps `nFrameIndex` according to `nWrapMode`, and commits the active frame via virtual `SetActiveFrame`.
 * 
 * Parameters & Key Struct Offsets:
 * - `nTextureHandle` (`int`, `[esp+0x4]`): handle passed to `FindFlipbookTexture` (`0x59a480`).
 * - `nFrameIndex` (`int`, `[esp+0x8]`): requested animated texture frame index.
 * - `nWrapMode` (`int`, `[esp+0xc]`): `0` = modulo wrap (`% nTotalFrames`), `1` = clamp `[0, nTotalFrames - 1]`, other = pass-through (`cdecl` `ret`).
 * - `CAurFlipbookTexture` vtable: `+0x78` `GetGridColumns()`, `+0x7c` `GetGridRows()`, `+0xd0` `SetActiveFrame(int)`.
 * 
 * Algorithm & Side Effects:
 * 1. Looks up `pTex = FindFlipbookTexture(nTextureHandle)`; returns immediately if `NULL`.
 * 2. Computes `nTotalFrames = pTex->GetGridRows() * pTex->GetGridColumns()`.
 * 3. Switches on `nWrapMode`:
 *    - `case 0`: sets `nFrameIndex %= nTotalFrames` (`cdq; idiv edi`).
 *    - `case 1`: clamps `nFrameIndex` to `[0, nTotalFrames - 1]`.
 * 4. Calls `pTex->SetActiveFrame(nFrameIndex)` (vtable `+0xd0`).
 * 
 * Modding & Codegen Notes:
 * Used by sprite-sheet and animated-material effects to select atlas frames safely without out-of-range UV lookups. MSVC 7.1 lowers `switch (nWrapMode)` to `sub eax, 0; je; sub eax, 1; jne` and tail-duplicates the final `SetActiveFrame` virtual call into the clamp branches.
 */

class CAurFlipbookTexture {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void Slot74();
    virtual int GetGridColumns();
    virtual int GetGridRows();
    virtual void Slot80();
    virtual void Slot84();
    virtual void Slot88();
    virtual void Slot8C();
    virtual void Slot90();
    virtual void Slot94();
    virtual void Slot98();
    virtual void Slot9C();
    virtual void SlotA0();
    virtual void SlotA4();
    virtual void SlotA8();
    virtual void SlotAC();
    virtual void SlotB0();
    virtual void SlotB4();
    virtual void SlotB8();
    virtual void SlotBC();
    virtual void SlotC0();
    virtual void SlotC4();
    virtual void SlotC8();
    virtual void SlotCC();
    virtual void SetActiveFrame(int nFrameIndex);
};

extern "C" CAurFlipbookTexture* FindFlipbookTexture(int nTextureHandle);

void SetFlipbookTextureFrame(int nTextureHandle, int nFrameIndex, int nWrapMode) {
    CAurFlipbookTexture* pTex = FindFlipbookTexture(nTextureHandle);
    if (pTex != 0) {
        int nTotalFrames = pTex->GetGridRows() * pTex->GetGridColumns();
        switch (nWrapMode) {
        case 0:
            nFrameIndex %= nTotalFrames;
            break;
        case 1:
            if (nFrameIndex < 0) {
                nFrameIndex = 0;
            } else if (nFrameIndex > nTotalFrames - 1) {
                nFrameIndex = nTotalFrames - 1;
            }
            break;
        }
        pTex->SetActiveFrame(nFrameIndex);
    }
}
