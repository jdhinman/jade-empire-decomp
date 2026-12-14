// Function: je_crt_00642ca0
// Address:  0x00642ca0 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:43:19.283Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642ca0
/*
 * Notes:
 * Sets the status/enabled integer field at offset 0x10 of the third parameter structure to 1 (CShaderEffectHandler::SetStateEnabled, Engine_Runtime_CRT.cpp).
 * 
 * Parameters & ABI:
 * - __thiscall (or __stdcall) function taking 3 32-bit stack arguments (callee cleans 0x0c bytes via `ret 0x0c`):
 *   - [esp+0x04]: nParam0 (unused)
 *   - [esp+0x08]: nParam1 (unused)
 *   - [esp+0x0c]: pState (pointer to target struct whose int32 field at offset +0x10 is set to 1).
 * 
 * Algorithm & Codegen Notes:
 * - Loads the third stack argument into EAX, stores immediate 1 into [eax+0x10], and returns with `ret 0x0c`. No frame pointer, register spills, or null-pointer check are generated; callers guarantee pState is non-null.
 */

struct CShaderStateBlock {
    unsigned char m_pad00[0x10];
    int m_bEnabled;
};

class CShaderEffectHandler {
public:
    void SetStateEnabled(int nParam0, int nParam1, CShaderStateBlock* pState);
};

void CShaderEffectHandler::SetStateEnabled(int nParam0, int nParam1, CShaderStateBlock* pState) {
    pState->m_bEnabled = 1;
}
