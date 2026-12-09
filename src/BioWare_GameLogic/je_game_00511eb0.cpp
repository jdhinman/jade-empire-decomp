// Function: je_game_00511eb0
// Address:  0x00511eb0 (99 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:39:07.210Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00511eb0
/*
 * Notes:
 * Small state-machine step on an id-addressed game object (BioWare GameLogic TU, MSVC .NET 2003 /O2). Receiver layout: +0x24 is a 16-byte value (four floats) copied through an out-of-line copy constructor into the stack temporary at [esp+0x10]; +0x3c is the integer id; +0x84 is an unsigned byte state/step value that the method sets to 20 (0x14) before anything else. The id is copied into a stack slot and passed by address to a lookup helper reached through the global manager pointer (ds-relative, member at +0xa0); the lookup returns 0 for an unknown key, which guards the rest of the body. The found object's vtable slot +0xcc yields a second object (child/node); when non-null, the method copies this+0x24 into a local and calls the node's vtable slot +0x6c with that value and the float 0.02 (0x3ca3d70a) as a rate or tolerance. Register plan: this stays in ESI for the whole body, the child lives in EDI, and ESI is saved before EDI because the first guard is tested before EDI is ever needed. Both indirect calls use __thiscall convention (this in ECX, callee pops the stack arguments), the float is pushed immediately as imm32 because the prototype takes float rather than double, and the method is void, so the epilogue returns whatever the last call left in EAX. Anyone re-implementing this should keep the two vtable offsets and the byte state write together: the state byte is written before the lookup, which is visible in the generated code order, and changing the order of those two statements breaks the match.
 */

struct CVector4 {
    float x, y, z, w;
    CVector4(CVector4 const& src);
};

class CGameObject {
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27(CVector4* value, float rate);
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual CGameObject* slot51();
};

struct CIdTable {
    CGameObject* Lookup(int* id);
};

struct CGameGlobal {
    char pad_000[0xa0];
    CIdTable* m_idTable;
};

extern CGameGlobal* g_pGameGlobal;

class CObjectBase {
public:
    void Update();

private:
    char m_pad000[0x24];
    CVector4 m_value;
    char m_pad034[0x08];
    int m_id;
    char m_pad040[0x44];
    unsigned char m_state;
};

void CObjectBase::Update()
{
    int id = m_id;
    m_state = 0x14;
    CIdTable* table = g_pGameGlobal->m_idTable;
    CGameObject* obj = table->Lookup(&id);
    if (obj != 0)
    {
        CGameObject* node = obj->slot51();
        if (node != 0)
        {
            CVector4 value(m_value);
            node->slot27(&value, 0.02f);
        }
    }
}
