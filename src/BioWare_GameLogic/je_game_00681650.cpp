// Function: je_game_00681650
// Address:  0x00681650 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:42:52.681Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00681650
/*
 * Notes:
 * Subsystem & Role:
 * Delegation wrapper (`CSceneController::ForwardVector`, `__thiscall`, 54 bytes) in `BioWare_GameLogic.cpp` that forwards a 3D vector argument to an owned polymorphic scene/interface object (`ISceneNode*`) at offset `+0x10`, discarding the returned `Vector3`.
 * 
 * Parameters & Data Layout:
 * - `this` (`ECX`): pointer to `CSceneController`, holding `ISceneNode* m_pSceneNode` at byte offset `+0x10`.
 * - `vValue` (`[esp+0x4]` -> `EDX`): `const Vector3&` reference to a 12-byte `(float x, float y, float z)` structure.
 * - `ISceneNode` exposes virtual method `Vector3 ApplyVector(Vector3 vValue)` at vtable slot 39 (byte offset `+0x9c`).
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_pSceneNode` from `[this+0x10]` into `ECX` and reads its vtable pointer into `EAX`.
 * 2. Allocates a 12-byte stack temporary (`sub esp, 0xc`) to receive the hidden `sret` `Vector3` return value required by the MSVC x86 ABI for structs > 8 bytes.
 * 3. Reserves 12 bytes on the stack for the by-value `Vector3` argument and copies all three 32-bit components (`[edx]`, `[edx+0x4]`, `[edx+0x8]`) into the outgoing stack slot via `EDI`/`EDX`/`ESI`.
 * 4. Pushes the address of the local 12-byte temporary (`lea edx, [esp+0x14]; push edx`) as the hidden return-buffer pointer, invokes `call DWORD PTR [eax+0x9c]`, and discards the returned vector on return.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /Oy` (frame-pointer omitted), saving `ESI` and `EDI` for the 12-byte struct copy, releasing the 12-byte `sret` frame with `add esp, 0xc`, and cleaning the single reference parameter with `ret 0x4`.
 */

#include "je_common.h"

class ISceneNode {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual Vector3 ApplyVector(Vector3 vValue);
};

class CSceneController {
public:
    unsigned char m_pad00[0x10];
    ISceneNode* m_pSceneNode;

    void ForwardVector(const Vector3& vValue);
};

void CSceneController::ForwardVector(const Vector3& vValue) {
    m_pSceneNode->ApplyVector(vValue);
}
