// Function: je_game_004b6170
// Address:  0x004b6170 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:47:58.290Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b6170
/*
 * Notes:
 * Subsystem & Role:
 * CGameCreature::StartAnimation() is a convenience forwarding wrapper on a Jade Empire game-logic creature/actor class in BioWare_GameLogic.cpp. It delegates a three-argument animation request to an embedded controller subobject at offset 0x1f8, supplying default values for the trailing playback speed (-1.0f) and force-restart flag (0).
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall (this pointer in ECX, 3 32-bit stack arguments, callee cleans 12 bytes via ret 0xc, integer result returned in EAX).
 * - Parameters:
 *   - nAnimId ([esp+0x4]): animation identifier.
 *   - nLoopFlags ([esp+0x8]): looping/playback flags.
 *   - nBlendMode ([esp+0xc]): transition/blend mode.
 * - CGameCreature layout: embeds CAnimationController m_AnimController at byte offset 0x1f8.
 * 
 * Algorithm & Side Effects:
 * Forwards directly to this->m_AnimController.PlayAnimation(nAnimId, nLoopFlags, nBlendMode, -1.0f, 0) and returns its result unmodified in EAX. No fields on CGameCreature outside the embedded controller are modified directly.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) loads nBlendMode and nLoopFlags into EAX and EDX, pushes the two constant trailing arguments (0 and IEEE-754 -1.0f = 0xbf800000 as an immediate dword), then pushes the three forwarded arguments while reloading nAnimId from the adjusted [esp+0x10], adds 0x1f8 to ECX for the embedded subobject this pointer, invokes the 5-arg callee, and returns with ret 0xc.
 */

class CAnimationController {
public:
    int PlayAnimation(int nAnimId, int nLoopFlags, int nBlendMode, float fSpeed, int bForceRestart);
};

class CGameCreature {
public:
    int StartAnimation(int nAnimId, int nLoopFlags, int nBlendMode);

    unsigned char m_pad00[0x1f8];
    CAnimationController m_AnimController;
};

int CGameCreature::StartAnimation(int nAnimId, int nLoopFlags, int nBlendMode) {
    return m_AnimController.PlayAnimation(nAnimId, nLoopFlags, nBlendMode, -1.0f, 0);
}
