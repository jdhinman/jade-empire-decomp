// Function: je_game_00681770
// Address:  0x00681770 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:07:52.933Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00681770
/*
 * Notes:
 * CGameLogicSubObject::~CGameLogicSubObject is a virtual destructor for a derived game-logic class (BioWare Aurora game logic subsystem, VA 0x00681770, 15 bytes), invoked directly by its scalar deleting destructor thunk (0x00681790).
 * 
 * Parameters & Layout:
 * - this (ECX): pointer to CGameLogicSubObject, inheriting from polymorphic base CGameLogicBase (0x24 bytes total including the 4-byte vtable pointer at +0x00).
 * - Offset +0x00: vftable pointer, reset to the derived vtable (0x007138b4) on entry per C++ destructor semantics.
 * - Offset +0x24: 1-byte boolean/flag field m_bActive cleared to 0 before base teardown.
 * 
 * Algorithm & Side Effects:
 * Re-installs the derived class vtable at [this + 0x00], clears the derived-class state flag at [this + 0x24] to 0, and tail-jumps to the base class destructor CGameLogicBase::~CGameLogicBase (0x00685d80), which performs SEH-protected base member cleanup.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2, because the derived destructor body performs no throwing operations and requires no local stack frame, the compiler omits SEH frame setup and optimizes the trailing base destructor call into a direct tail jump (`mov dword ptr [ecx], vftable; mov byte ptr [ecx+24h], 0; jmp base_dtor`).
 */

class CGameLogicBase {
public:
    virtual ~CGameLogicBase();
    unsigned char m_pad04[0x20];
};

class CGameLogicSubObject : public CGameLogicBase {
public:
    unsigned char m_bActive;

    virtual ~CGameLogicSubObject();
};

CGameLogicSubObject::~CGameLogicSubObject() {
    m_bActive = 0;
}
