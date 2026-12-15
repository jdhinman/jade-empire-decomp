// Function: je_render_005e1610
// Address:  0x005e1610 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:10:33.621Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e1610
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraRenderState::SetRenderMode is a validated setter method in the Aurora Direct3D 9 renderer subsystem (Aurora_Renderer_D3D9.cpp). It validates and applies a discrete 4-state mode value (0..3) to the object's byte mode field at offset +0x5C, returning a boolean integer status indicating whether the requested mode was valid.
 * 
 * Parameters & Layout:
 * - this (ECX): CAuroraRenderState* (__thiscall, callee-cleaned 4 bytes).
 * - nMode ([esp+0x4]): signed char mode selector; sign-extended via movsx edx, BYTE PTR [esp+0x4] before an unsigned range check (cmp edx, 3; ja default), rejecting negative values as well as values >= 4.
 * - CAuroraRenderState+0x5C (m_nRenderMode): unsigned char field updated only when nMode is in {0, 1, 2, 3}.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes bSuccess = 1.
 * 2. Dispatches on nMode via a 4-entry dense jump table for cases 0, 1, 2, and 3, writing the corresponding literal byte value to this->m_nRenderMode (+0x5C).
 * 3. On any out-of-range input (default), leaves m_nRenderMode unmodified and sets bSuccess = 0.
 * 4. Returns bSuccess (1 on valid mode, 0 on invalid mode).
 * 
 * Compiler Codegen Notes:
 * Initializing int bSuccess = 1 prior to the switch and breaking out of each case causes MSVC 7.1 (/O2) to allocate bSuccess in EAX (hoisting mov eax, 1 ahead of the range jump), place the sign-extended switch index in EDX, reuse AL for the case 1 store (mov BYTE PTR [ecx+0x5C], al), and tail-duplicate ret 0x4 into every case block.
 */

#include "je_common.h"

class CAuroraRenderState {
public:
    unsigned char m_pad000[0x5c];
    unsigned char m_nRenderMode;

    int SetRenderMode(signed char nMode);
};

int CAuroraRenderState::SetRenderMode(signed char nMode) {
    int bSuccess = 1;
    switch (nMode) {
    case 0:
        m_nRenderMode = 0;
        break;
    case 1:
        m_nRenderMode = 1;
        break;
    case 2:
        m_nRenderMode = 2;
        break;
    case 3:
        m_nRenderMode = 3;
        break;
    default:
        bSuccess = 0;
        break;
    }
    return bSuccess;
}
