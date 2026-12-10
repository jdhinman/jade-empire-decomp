// Function: je_game_00666150
// Address:  0x00666150 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:10:29.196Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00666150
/*
 * Notes:
 * CInputAxisMapper::ComputeSignedAxisDelta (0x00666150, 116 B) in BioWare_GameLogic.cpp maps a 4-way directional input axis ID (0..3) to its paired opposite axis and polarity sign, returning either the signed primary axis delta or the negated signed value queried from the opposite axis.
 * 
 * Parameters & Jump Table:
 * - this (ECX): CInputAxisMapper* controller/input mapping object (QueryOppositeAxisValue at 0x00665c80).
 * - nAxisId (int, [esp+4]): directional axis selector (0..3 dispatched via 4-entry direct jump table at 0x006661b4).
 * - nPrimaryValue (int, [esp+8] -> EDX): primary axis input magnitude.
 * - nDeviceIndex (int, [esp+0xc]): device/controller index passed to QueryOppositeAxisValue.
 * 
 * Algorithm & Side Effects:
 * - Switches on nAxisId:
 *   - 0 -> paired axis 1, sign +1
 *   - 1 -> paired axis 0, sign -1
 *   - 2 -> paired axis 3, sign -1
 *   - 3 -> paired axis 2, sign +1
 *   - default -> paired axis -1, sign 0
 * - If nPrimaryValue == 0, queries QueryOppositeAxisValue(nDeviceIndex, nMappedAxis), multiplies by nSign, and negates the result.
 * - Otherwise multiplies nSign * nPrimaryValue and returns the signed delta.
 * 
 * Compiler Codegen & Modding Notes:
 * - Assigning to a local int nResult in both branches of if (nPrimaryValue == 0) / else before a single return nResult causes MSVC 7.1 to emit imul esi, edx; mov eax, esi instead of mov eax, esi; imul eax, edx, matching all 34 instructions and the 4-entry jump table byte-for-byte.
 * - Modders inverting gamepad/mouse stick axes can flip the sign assignments (+1/-1) in cases 0..3 here.
 */

class CInputAxisMapper {
public:
    int QueryOppositeAxisValue(int nDeviceIndex, int nMappedAxis);
    int ComputeSignedAxisDelta(int nAxisId, int nPrimaryValue, int nDeviceIndex);
};

int CInputAxisMapper::ComputeSignedAxisDelta(int nAxisId, int nPrimaryValue, int nDeviceIndex) {
    int nMappedAxis;
    int nSign;

    switch (nAxisId) {
    case 0:
        nMappedAxis = 1;
        nSign = 1;
        break;
    case 1:
        nMappedAxis = 0;
        nSign = -1;
        break;
    case 2:
        nMappedAxis = 3;
        nSign = -1;
        break;
    case 3:
        nMappedAxis = 2;
        nSign = 1;
        break;
    default:
        nSign = 0;
        nMappedAxis = -1;
        break;
    }

    int nResult;
    if (nPrimaryValue == 0) {
        nResult = -(QueryOppositeAxisValue(nDeviceIndex, nMappedAxis) * nSign);
    } else {
        nResult = nSign * nPrimaryValue;
    }
    return nResult;
}
