// Function: je_game_00467de0
// Address:  0x00467de0 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:33:43.151Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00467de0
/*
 * Notes:
 * Subsystem & Role:
 * Thin forwarding wrapper (`CAreaObject::DispatchRoomAction`, adjacent to `Area`, `Room`, and `animloop1..3`) in `BioWare_GameLogic.cpp` that extracts four parameters from a 6-argument call (dereferencing the 5th argument pointer) and forwards them to `m_pRoomController->ExecuteAction` (`0x00433000`).
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` convention (`this` in `ECX`, six 4-byte stack parameters cleaned via `ret 0x18`):
 * - `nParam1` (`[esp+0x4]`), `nParam2` (`[esp+0x8]`): forwarded as arguments 1 and 2.
 * - `nUnused3` (`[esp+0xc]`), `nUnused4` (`[esp+0x10]`): unused parameters.
 * - `pTargetId` (`[esp+0x14]`): pointer dereferenced (`*pTargetId`) and forwarded as argument 3.
 * - `nFlags` (`[esp+0x18]`): forwarded as argument 4.
 * - `this + 0x34` (`m_pRoomController`): target sub-object pointer loaded into `ECX`.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `nFlags` (`[esp+0x18]`) into `EAX`, `pTargetId` (`[esp+0x14]`) into `EDX`, and `m_pRoomController` (`[ecx+0x34]`) into `ECX`.
 * 2. Pushes `nFlags`, `*pTargetId`, `nParam2`, and `nParam1` onto the stack right-to-left.
 * 3. Calls `CAreaRoomController::ExecuteAction` (`0x00433000`) and returns its `EAX` result via `ret 0x18`.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, forwarding `nParam1, nParam2, *pTargetId, nFlags` to `m_pRoomController->ExecuteAction` emits this exact 12-instruction, 33-byte frameless wrapper with zero stack delta.
 */

class CAreaRoomController {
public:
    int ExecuteAction(int nParam1, int nParam2, int nTargetId, int nFlags);
};

class CAreaObject {
public:
    unsigned char m_pad00[0x34];
    CAreaRoomController* m_pRoomController;

    int DispatchRoomAction(int nParam1, int nParam2, int nUnused3, int nUnused4, const int* pTargetId, int nFlags);
};

int CAreaObject::DispatchRoomAction(int nParam1, int nParam2, int nUnused3, int nUnused4, const int* pTargetId, int nFlags) {
    (void)nUnused3;
    (void)nUnused4;
    return m_pRoomController->ExecuteAction(nParam1, nParam2, *pTargetId, nFlags);
}
