// Function: je_game_00423a60
// Address:  0x00423a60 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:15:08.392Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423a60
/*
 * Notes:
 * CResGFF::WriteFieldQuaternionIfNotDefault(CResStruct* pStruct, const CQuaternion& qValue, const char* szLabel, const CQuaternion& qDefault) is a conditional GFF serialization helper in the BioWare Aurora/Odyssey engine resource and game-logic layer. It reduces saved GFF file size by omitting orientation fields whose value matches a supplied default quaternion.
 * 
 * The method uses the __thiscall convention (this pointer in ECX preserved untouched across the fast-path check, 4 stack parameters, ret 0x10). Both qValue and qDefault are passed by const reference (pointers in EDX and ESI) to a 16-byte CQuaternion laid out in (w, x, y, z) float order (+0x00, +0x04, +0x08, +0x0c). The function compares the four components in (x, y, z, w) order using x87 floating-point equality (fld qDefault.c / fld qValue.c / fucompp / fnstsw ax / test ah, 0x44 / jp). If all four components match exactly (no NaN and all equal), it skips writing the field and immediately returns 1 (success).
 * 
 * If any component differs from qDefault (or is NaN), execution branches to the slow path, which forwards (pStruct, qValue, szLabel) with the original CResGFF this pointer in ECX to CResGFF::WriteFieldQuaternion (GFF field type 0x10, Orientation) and returns its integer status code. Under MSVC 7.1 /O2 /Oy, the function requires no local stack frame and saves only ESI.
 */

#include "je_common.h"

struct CResStruct;

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;
};

class CResGFF {
public:
    int WriteFieldQuaternion(CResStruct* pStruct, const CQuaternion& qValue, const char* szLabel);
    int WriteFieldQuaternionIfNotDefault(CResStruct* pStruct, const CQuaternion& qValue, const char* szLabel, const CQuaternion& qDefault);
};

int CResGFF::WriteFieldQuaternionIfNotDefault(CResStruct* pStruct, const CQuaternion& qValue, const char* szLabel, const CQuaternion& qDefault)
{
    if (qValue.x == qDefault.x &&
        qValue.y == qDefault.y &&
        qValue.z == qDefault.z &&
        qValue.w == qDefault.w)
    {
        return 1;
    }
    return WriteFieldQuaternion(pStruct, qValue, szLabel);
}
