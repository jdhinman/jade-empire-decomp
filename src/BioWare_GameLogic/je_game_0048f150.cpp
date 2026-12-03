// Function: je_game_0048f150
// Address:  0x0048f150 (597 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:08:40.463Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048f150
/*
 * Notes:
 * NWScript virtual machine math command dispatcher (BioWare ExecuteCommandMath, BioWare_GameLogic.cpp), handling script command IDs 0x43..0x4d (67..77): 0x43=fabs, 0x44=cos, 0x45=sin, 0x46=tan, 0x47=acos, 0x48=asin, 0x49=atan, 0x4a=log, 0x4b=pow, 0x4c=sqrt, and 0x4d=abs (integer). Struct/global layout: dereferences global manager pointer g_pScriptManager at offset +0x9c to obtain the CVirtualMachine* instance, then invokes __thiscall stack helpers StackPopInteger (0x006948f0), StackPushInteger (0x00694940), StackPopFloat (0x00694970), and StackPushFloat (0x006949c0). Return codes: 0 on success, -100 (0xffffff9c) on stack underflow (pop failure), and -99 (0xffffff9d) on stack overflow (push failure). Edge cases and units: trig inputs (cos/sin/tan) are in degrees and multiplied by double PI/180.0 (fmul QWORD); inverse trig outputs (acos/asin/atan) are converted from radians to degrees using float 180.0f/PI (fmul DWORD). Out-of-domain inputs clamp safely to 0.0f without raising floating-point exceptions: |x| > 1.0 for acos/asin, x <= 0.0f for log/sqrt (note sqrt(0.0f) takes the else path and returns 0.0f), and base == 0.0 with exponent < 0.0f for pow. ABI & codegen: __stdcall with two 4-byte stack arguments (ret 0x8; nParameters unused) and 8-byte local frame holding fValue ([esp+0x8]) and fExponent ([esp+0xc]); MSVC 2003 reuses dead arg slot [esp+0x14] for nValue and fResult, emits /Oi intrinsics (cdq/xor/sub for abs, x87 fcos/fsin/fptan/fpatan/fyl2x/fsqrt, and CRT _CIacos/_CIasin/_CIpow), preserves branchy StackPush checks via a shared trailing return 0, and tail-merges all invalid-domain fResult = 0.0f branches.
 */

#include "je_common.h"
#include <math.h>
#include <stdlib.h>

struct CVirtualMachine {
    int StackPopInteger(int* pValue);
    int StackPushInteger(int nValue);
    int StackPopFloat(float* pValue);
    int StackPushFloat(float fValue);
};

struct CScriptManager {
    uint8_t pad_00[0x9c];
    CVirtualMachine* m_pVM;
};

extern CScriptManager* g_pScriptManager;

int __stdcall sub_0048f150(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pScriptManager->m_pVM;
    if (nCommandId == 0x4d) {
        int nValue;
        if (!pVM->StackPopInteger(&nValue)) {
            return -100;
        }
        if (!pVM->StackPushInteger(abs(nValue))) {
            return -99;
        }
    } else {
        float fValue;
        float fResult = 0.0f;
        if (!pVM->StackPopFloat(&fValue)) {
            return -100;
        }
        switch (nCommandId) {
        case 0x43: /* fabs */
            fResult = fabs(fValue);
            break;
        case 0x44: /* cos (degrees) */
            fResult = (float)cos(fValue * (3.14159265358979323846 / 180.0));
            break;
        case 0x45: /* sin (degrees) */
            fResult = (float)sin(fValue * (3.14159265358979323846 / 180.0));
            break;
        case 0x46: /* tan (degrees) */
            fResult = (float)tan(fValue * (3.14159265358979323846 / 180.0));
            break;
        case 0x47: /* acos (degrees) */
            if (fabs((double)fValue) <= 1.0) {
                fResult = acos(fValue) * 57.29578f;
            } else {
                fResult = 0.0f;
            }
            break;
        case 0x48: /* asin (degrees) */
            if (fabs((double)fValue) <= 1.0) {
                fResult = asin(fValue) * 57.29578f;
            } else {
                fResult = 0.0f;
            }
            break;
        case 0x49: /* atan (degrees) */
            fResult = atan(fValue) * 57.29578f;
            break;
        case 0x4a: /* log */
            if (fValue > 0.0f) {
                fResult = log(fValue);
            } else {
                fResult = 0.0f;
            }
            break;
        case 0x4b: { /* pow */
            float fExponent;
            if (!pVM->StackPopFloat(&fExponent)) {
                return -100;
            }
            if (fValue != 0.0 || fExponent >= 0.0f) {
                fResult = pow(fValue, fExponent);
            } else {
                fResult = 0.0f;
            }
            break;
        }
        case 0x4c: /* sqrt */
            if (fValue > 0.0f) {
                fResult = sqrt(fValue);
            } else {
                fResult = 0.0f;
            }
            break;
        }
        if (!pVM->StackPushFloat(fResult)) {
            return -99;
        }
    }
    return 0;
}
