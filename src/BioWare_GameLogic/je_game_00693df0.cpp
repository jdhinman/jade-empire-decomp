// Function: je_game_00693df0
// Address:  0x00693df0 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:32:10.899Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00693df0
/*
 * Notes:
 * Role & Subsystem:
 * Default constructor for a polymorphic derived game-logic node class (CGameDerivedNode::CGameDerivedNode) in BioWare_GameLogic.cpp. Initializes the base class subobject via its constructor (0x686240), zeroes two derived 32-bit state fields at offsets +0xd4 and +0xd8, installs the derived class vtable (0x714fd8), and returns this in EAX.
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the uninitialized CGameDerivedNode instance (size >= 0xdc bytes).
 *   - Offset +0x00: Virtual table pointer (set to 0x714fd8 after base construction).
 *   - Offset +0x04..+0xd3: Base class CGameBaseNode data (0xd0 bytes), initialized by CGameBaseNode::CGameBaseNode (0x686240).
 *   - Offset +0xd4 (m_nStateA): Derived 32-bit state/pointer field, zero-initialized.
 *   - Offset +0xd8 (m_nStateB): Derived 32-bit state/pointer field, zero-initialized.
 * 
 * Algorithm & Side Effects:
 * Preserves this in ESI, delegates base initialization to CGameBaseNode::CGameBaseNode(), clears m_nStateA and m_nStateB to 0, writes the derived vtable pointer to [this], and returns this in EAX per the x86 MSVC __thiscall constructor ABI.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy /EHsc) omits SEH fs:[0] unwinding overhead because the base constructor/destructor are non-throwing. Under /O2, the optimizer reorders the vtable store (mov DWORD PTR [esi], <vtable>) immediately after the two zero stores (xor eax, eax; mov [esi+0xd4], eax; mov [esi+0xd8], eax) since no virtual calls occur during initialization.
 */

class CGameBaseNode {
public:
    unsigned char m_pad04[0xd0];

    CGameBaseNode() throw();
    virtual ~CGameBaseNode() throw();
};

class CGameDerivedNode : public CGameBaseNode {
public:
    unsigned int m_nStateA;
    unsigned int m_nStateB;

    CGameDerivedNode();
    virtual ~CGameDerivedNode() throw();
};

CGameDerivedNode::CGameDerivedNode()
    : m_nStateA(0)
    , m_nStateB(0)
{
}
