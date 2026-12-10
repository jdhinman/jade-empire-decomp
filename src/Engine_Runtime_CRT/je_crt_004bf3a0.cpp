// Function: je_crt_004bf3a0
// Address:  0x004bf3a0 (528 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:35:05.188Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bf3a0
/*
 * Notes:
 * Subsystem: Creature Rendering & Appearance Scaling (CCreature::ApplyCharacterScale).
 * Role: Computes a mirrored character scale value relative to the creature's baseline `CharacterScale` column in `appearances.2da` and applies it to both the primary (`0xff`) and secondary (`0xfe`) model parts of the creature's visual model group.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CCreature*`, passed in ECX): holds virtual `GetModelGroup()` at vtable offset `+0xcc`, `CCreatureResObject* m_pResObject` at `+0x1c` (which stores default `m_nAppearanceType` at `+0xe8`), and `int m_nAppearanceOverride` at `+0x4cc` (used directly when `>= 0`; otherwise falls back to `m_pResObject->m_nAppearanceType` with an assertion at `CCreature.h:0x40d`).
 * - `fScale` (stack arg 1, `float`): target reference scale used to compute the adjusted visual scale.
 * - Globals: `g_p2DAManager` (`0x76c928`) provides `appearances.2da` at table index 3 (`operator[]` asserts `exobase.h:0x72b`).
 * - Visual hierarchy: `CModelGroup::GetPart(int)` (vtable `+0x0c`) fetches part `0xff` (primary body model) and optional part `0xfe` (secondary/attachment model); `CModelPart::SetScale(float, int)` (vtable `+0x148`) applies the scale with flag `1`.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `fCharScale = 1.0f` and fetches `appearances.2da` (table index 3). Returns early if the table pointer is null.
 * 2. Queries `GetFLOATEntry(GetAppearanceType(), "CharacterScale", &fCharScale)`; resets `fCharScale = 1.0f` if the lookup fails.
 * 3. If `fCharScale > fScale`, computes `fScale - (fCharScale - fScale)` (`2 * fScale - fCharScale`) and applies it to part `0xff` and (if non-null) part `0xfe` whenever `GetModelGroup()` is non-null.
 * 4. Otherwise (`fCharScale <= fScale`), computes `(fScale - fCharScale) + fScale` and applies it to parts `0xff` and `0xfe`.
 * 
 * Compiler Codegen Notes:
 * Single SEH state (`0`) wraps the implicit temporary `CExoString("CharacterScale")` (`sub esp, 0x10`), with right-to-left argument evaluation constructing `"CharacterScale"` before calling the inlined `GetAppearanceType()`. Comparing `fCharScale > fScale` emits `fld/fcomp/fnstsw ax/test ah, 0x41/jne`, and `fScale - (fCharScale - fScale)` emits `fld fCharScale; fsub fScale; fsubr fScale`.
 */

struct CExoString
{
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString(const char* pText);
    ~CExoString();
};

struct CExoDebug
{
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

struct CAppGlobals
{
    int m_pad00[2];
    CExoDebug* m_pDebug;
};

extern CAppGlobals* g_pAppGlobals;

struct C2DA
{
    int GetFLOATEntry(int nRow, const CExoString& sCol, float* pOut);
};

struct C2DATableList
{
    int m_nPad00;
    int m_nCount;
    int m_nAllocated;
    C2DA** m_pData;

    C2DA* operator[](int nIndex)
    {
        if (nIndex >= m_nCount)
        {
            g_pAppGlobals->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

struct C2DAManager
{
    C2DATableList* m_pTables;
};

extern C2DAManager* g_p2DAManager;

struct CModelPart
{
    virtual void VStub00();
    virtual void VStub01();
    virtual void VStub02();
    virtual void VStub03();
    virtual void VStub04();
    virtual void VStub05();
    virtual void VStub06();
    virtual void VStub07();
    virtual void VStub08();
    virtual void VStub09();
    virtual void VStub10();
    virtual void VStub11();
    virtual void VStub12();
    virtual void VStub13();
    virtual void VStub14();
    virtual void VStub15();
    virtual void VStub16();
    virtual void VStub17();
    virtual void VStub18();
    virtual void VStub19();
    virtual void VStub20();
    virtual void VStub21();
    virtual void VStub22();
    virtual void VStub23();
    virtual void VStub24();
    virtual void VStub25();
    virtual void VStub26();
    virtual void VStub27();
    virtual void VStub28();
    virtual void VStub29();
    virtual void VStub30();
    virtual void VStub31();
    virtual void VStub32();
    virtual void VStub33();
    virtual void VStub34();
    virtual void VStub35();
    virtual void VStub36();
    virtual void VStub37();
    virtual void VStub38();
    virtual void VStub39();
    virtual void VStub40();
    virtual void VStub41();
    virtual void VStub42();
    virtual void VStub43();
    virtual void VStub44();
    virtual void VStub45();
    virtual void VStub46();
    virtual void VStub47();
    virtual void VStub48();
    virtual void VStub49();
    virtual void VStub50();
    virtual void VStub51();
    virtual void VStub52();
    virtual void VStub53();
    virtual void VStub54();
    virtual void VStub55();
    virtual void VStub56();
    virtual void VStub57();
    virtual void VStub58();
    virtual void VStub59();
    virtual void VStub60();
    virtual void VStub61();
    virtual void VStub62();
    virtual void VStub63();
    virtual void VStub64();
    virtual void VStub65();
    virtual void VStub66();
    virtual void VStub67();
    virtual void VStub68();
    virtual void VStub69();
    virtual void VStub70();
    virtual void VStub71();
    virtual void VStub72();
    virtual void VStub73();
    virtual void VStub74();
    virtual void VStub75();
    virtual void VStub76();
    virtual void VStub77();
    virtual void VStub78();
    virtual void VStub79();
    virtual void VStub80();
    virtual void VStub81();
    virtual void SetScale(float fScale, int bFlag); // +0x148 (82 * 4 = 0x148)
};

struct CModelGroup
{
    virtual void VStub00();
    virtual void VStub01();
    virtual void VStub02();
    virtual CModelPart* GetPart(int nPartId); // +0x0c (3 * 4 = 0x0c)
};

struct CCreatureResObject
{
    int m_pad00[58];
    int m_nAppearanceType; // +0xe8 (58 * 4 = 0xe8)
};

class CCreature
{
public:
    virtual void VStub00();
    virtual void VStub01();
    virtual void VStub02();
    virtual void VStub03();
    virtual void VStub04();
    virtual void VStub05();
    virtual void VStub06();
    virtual void VStub07();
    virtual void VStub08();
    virtual void VStub09();
    virtual void VStub10();
    virtual void VStub11();
    virtual void VStub12();
    virtual void VStub13();
    virtual void VStub14();
    virtual void VStub15();
    virtual void VStub16();
    virtual void VStub17();
    virtual void VStub18();
    virtual void VStub19();
    virtual void VStub20();
    virtual void VStub21();
    virtual void VStub22();
    virtual void VStub23();
    virtual void VStub24();
    virtual void VStub25();
    virtual void VStub26();
    virtual void VStub27();
    virtual void VStub28();
    virtual void VStub29();
    virtual void VStub30();
    virtual void VStub31();
    virtual void VStub32();
    virtual void VStub33();
    virtual void VStub34();
    virtual void VStub35();
    virtual void VStub36();
    virtual void VStub37();
    virtual void VStub38();
    virtual void VStub39();
    virtual void VStub40();
    virtual void VStub41();
    virtual void VStub42();
    virtual void VStub43();
    virtual void VStub44();
    virtual void VStub45();
    virtual void VStub46();
    virtual void VStub47();
    virtual void VStub48();
    virtual void VStub49();
    virtual void VStub50();
    virtual CModelGroup* GetModelGroup(); // +0xcc (51 * 4 = 0xcc)

    int m_pad04[6];
    CCreatureResObject* m_pResObject; // +0x1c
    int m_pad20[299];                 // 0x4cc - 0x20 = 0x4ac = 299 ints
    int m_nAppearanceOverride;        // +0x4cc

    int GetAppearanceType()
    {
        if (m_nAppearanceOverride >= 0)
        {
            return m_nAppearanceOverride;
        }
        if (m_pResObject == 0)
        {
            g_pAppGlobals->m_pDebug->Assert(0x40d, "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h", "CCreature::GetAppearanceType() Static CResObject is NULL");
        }
        return m_pResObject->m_nAppearanceType;
    }

    void ApplyCharacterScale(float fScale);
};

void CCreature::ApplyCharacterScale(float fScale)
{
    float fCharScale = 1.0f;
    C2DA* pAppearance2DA = (*g_p2DAManager->m_pTables)[3];
    if (pAppearance2DA == 0)
    {
        return;
    }

    if (!pAppearance2DA->GetFLOATEntry(GetAppearanceType(), "CharacterScale", &fCharScale))
    {
        fCharScale = 1.0f;
    }

    if (fCharScale > fScale)
    {
        if (GetModelGroup() != 0)
        {
            GetModelGroup()->GetPart(0xff)->SetScale(fScale - (fCharScale - fScale), 1);
            if (GetModelGroup()->GetPart(0xfe) != 0)
            {
                GetModelGroup()->GetPart(0xfe)->SetScale(fScale - (fCharScale - fScale), 1);
            }
        }
    }
    else
    {
        if (GetModelGroup() != 0)
        {
            GetModelGroup()->GetPart(0xff)->SetScale((fScale - fCharScale) + fScale, 1);
            if (GetModelGroup()->GetPart(0xfe) != 0)
            {
                GetModelGroup()->GetPart(0xfe)->SetScale((fScale - fCharScale) + fScale, 1);
            }
        }
    }
}
