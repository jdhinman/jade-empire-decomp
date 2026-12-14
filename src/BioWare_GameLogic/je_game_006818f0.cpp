// Function: je_game_006818f0
// Address:  0x006818f0 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:12:38.228Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006818f0
/*
 * Notes:
 * CMiniGame::GetCameraPosition forwards a by-value CVector query directly to the active minigame camera's virtual GetPosition method (vtable slot +0x28).
 * 
 * Subsystem & Parameters:
 * - Part of the minigame subsystem (CMiniGame, __thiscall, cleans the 4-byte hidden return-value pointer via ret 0x4).
 * - Returns a 12-byte CVector by value via the MSVC hidden sret pointer passed at [esp+0x4] (copied into esi and returned in eax).
 * 
 * Key Struct Layout & Offsets:
 * - CMiniGame::m_pCamera (CAurCamera*) resides at +0x3FC.
 * - CAurCamera vtable slot +0x28 returns CVector by value.
 * 
 * Algorithm & Side Effects:
 * - Loads m_pCamera into ecx, dereferences its vtable into eax, saves esi, forwards the caller's hidden CVector* buffer ([esp+0x8]) directly to m_pCamera->GetPosition(), returns that buffer pointer in eax, restores esi, and returns via ret 0x4.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC 7.1 (/O2), returning m_pCamera->GetPosition() directly enables return-value optimization (RVO), forwarding the caller's sret pointer without constructing an intermediate local CVector and matching all 9 instructions identically.
 */

struct CVector {
    float x;
    float y;
    float z;
};

class CAurCamera {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1C();
    virtual void Pad20();
    virtual void Pad24();
    virtual CVector GetPosition();
};

class CMiniGame {
public:
    unsigned char m_pad00[0x3FC];
    CAurCamera* m_pCamera;

    CVector GetCameraPosition();
};

CVector CMiniGame::GetCameraPosition()
{
    return m_pCamera->GetPosition();
}
