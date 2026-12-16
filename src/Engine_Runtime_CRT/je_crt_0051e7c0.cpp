// Function: je_crt_0051e7c0
// Address:  0x0051e7c0 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:13:35.465Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051e7c0
/*
 * Notes:
 * Subsystem & Purpose: CGuiScrollableControl::ComputeScaledSpan (VA 0x0051e7c0, 126 bytes, Aurora GUI control subsystem in Engine_Runtime_CRT.cpp, adjacent to CGuiObject::SetExtent at 0x0051e7a0 and CGuiControl neighbor accessors at 0x0051e840..0x0051e880) computes a rounded integer span/page count from a widget's floating-point base units when scaling is enabled, returning 1 as the default minimum when scaling is disabled.
 * 
 * Calling Convention & Registers: Leaf MSVC __thiscall method taking implicit this in ECX and zero stack parameters (plain ret, 8-byte local stack frame via sub esp, 0x8 for x87 FPU control-word save/restore and fistp scratch slots at [esp+0x2] and [esp+0x4]). Returns int in EAX.
 * 
 * Struct Layout & Offsets (CGuiScrollableControl* in ECX):
 * - +0x4ec (int m_bScalingEnabled): non-zero flag gating the scaled calculation; when 0, jumps directly to return 1.
 * - +0x508 (int m_nUnitDivisor): signed 32-bit divisor loaded directly via fidiv DWORD PTR [ecx+0x508].
 * - +0x50c (int m_nScaleFactor): signed 32-bit scale factor loaded via fild DWORD PTR [ecx+0x50c].
 * - +0x510 (float m_fBaseUnits): 32-bit float multiplied against m_nScaleFactor (fmul) and separately truncated via fld/fistp.
 * 
 * Algorithm, Edge Cases & MSVC .NET 2003 Codegen: When m_bScalingEnabled != 0, evaluates fScaled = (float)m_nScaleFactor * m_fBaseUnits / (float)m_nUnitDivisor, adds a 32-bit float rounding bias (fadd DWORD PTR, e.g. 0.5f), truncates both (fScaled + bias) and m_fBaseUnits toward zero using inline x87 control-word toggling (fnstcw / or ah, 0xc / fldcw / fistp / fldcw), and returns (int)(fScaled + bias) - (int)m_fBaseUnits + 1. Assumes m_nUnitDivisor != 0 when m_bScalingEnabled != 0 (no zero-division guard). Under cl.exe 13.10 (/O2 /Oi /Oy), binding float fScaled = (float)m_nScaleFactor * m_fBaseUnits / (float)m_nUnitDivisor as a local before adding the float bias resolves the x87/ALU scheduler tie so or ah, 0xc schedules strictly before fidiv DWORD PTR [ecx+0x508], matching all 32/32 instructions (126/126 bytes, stack_delta=0).
 */

#include "je_common.h"

class CGuiScrollableControl {
public:
    unsigned char m_pad00[0x4ec];
    int m_bScalingEnabled;
    unsigned char m_pad4f0[0x18];
    int m_nUnitDivisor;
    int m_nScaleFactor;
    float m_fBaseUnits;

    int ComputeScaledSpan();
};

int CGuiScrollableControl::ComputeScaledSpan() {
    if (m_bScalingEnabled) {
        float fScaled = (float)m_nScaleFactor * m_fBaseUnits / (float)m_nUnitDivisor;
        return (int)(fScaled + 0.5f) - (int)m_fBaseUnits + 1;
    }
    return 1;
}
