// Function: je_game_004915a0
// Address:  0x004915a0 (588 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:14:09.360Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004915a0
/*
 * Notes:
 * Subsystem & Purpose: CNWVirtualMachineCommands::ExecuteCommandSetMaterial (sub_004915a0, VA 0x004915a0, 588 bytes) in BioWare_GameLogic.cpp is an NWScript virtual machine command handler that applies or resets a visual material override on a creature's primary mesh part (0xFF) and secondary/head mesh part (0xFE). It pops an object ID and material name CExoString from the script VM stack. If the supplied material string is empty, it falls back to looking up the creature's default material row (CNWSCreature::m_nMaterialRow at +0x4D4) in 2DA table 0x1D (column "Mat") via CNWRules::m_p2DATables; if a non-empty material name is available (either supplied directly or resolved from the 2DA), it calls SetMaterial(sMaterial.CStr()) on part 0xFF and, if successful and part 0xFE exists, on part 0xFE as well. Otherwise it resets both parts via SetMaterial(NULL). Finally it pushes the boolean success result onto the VM stack.
 * 
 * Calling Convention & Register Mapping: __thiscall member function (this in ECX, 2 unused stack arguments nCommandId and nNumParams, callee cleans 8 bytes via ret 0x8, returns VM status int in EAX: 0 on success, -99 / 0xFFFFFF9D if StackPushInteger fails, -100 / 0xFFFFFF9C if StackPopObject or StackPopString fails). Establishes a standard MSVC /EHsc SEH frame (0x2C-byte local frame, EH state 0 for CExoString sMaterial and state 1 for the conditional "Mat" CExoString temporary). EDI caches CVirtualMachine* initially and later holds CMeshPart* pMainPart / bApplied; ESI caches CNWSCreature* and later the return code; EBX is shrink-wrapped inside the StackPopString-succeeded scope.
 * 
 * Struct Layouts & Callees: CClientExoAppInternal holds CVirtualMachine* at +0x9C and CServerExoAppInternal* at +0xA0. CNWRules holds C2DATableList* at +0x00. CGameObject::AsCreature is vtable +0x18; CNWSCreature::GetVisualModel is vtable +0xCC with int m_nMaterialRow at +0x4D4; CVisualModel::GetMeshPart(int) is vtable +0x0C; CMeshPart::SetMaterial(const char*) is vtable +0x1F4 (returns 8-bit bool zero-extended via movzx edi, al). Direct callees: CExoString ctors/dtor/CStr (0x653480, 0x6534B0, 0x5A1A50, 0x653F10), CVirtualMachine::StackPopObject/StackPopString/StackPushInteger (0x694CA0, 0x694AF0, 0x694940), CServerExoAppInternal::GetGameObject (0x4610B0), C2DATableList::Get2DA (0x65E030), and C2DA::GetStringEntry (0x658370).
 * 
 * Edge Cases & Modding Notes: If the popped object ID fails lookup or is not a creature, the command silently returns 0 (success) without popping the second string argument or pushing a result. Modders adding custom creature materials can configure 2DA table 0x1D column "Mat" for default fallback behavior when passing an empty string.
 * 
 * MSVC .NET 2003 Codegen Rationale: Under /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope, writing clean structured nested if/else (duplicating the SetMaterial(sMaterial.CStr()) block in both the 2DA-hit inner branch and the non-empty outer else branch instead of using a goto) triggers MSVC 7.1's cross-jump/tail-merge optimization to merge both blocks into L119..L151 while simultaneously flipping all four merged __thiscall setups into mov ecx, reg; push arg order (L122, L132, L141, L148) while keeping the SetMaterial(0) branch (L91..L118) in push arg; mov ecx, reg order—achieving a 174/174 instruction, 100% byte-identical full-TU match.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();
    const char* CStr() const;
    inline bool IsEmpty() const {
        return !m_sString || m_sString[0] == '\0';
    }
};

class C2DA {
public:
    int GetStringEntry(int nRow, const CExoString& sColName, CExoString* pOutValue);
};

class C2DATableList {
public:
    C2DA* Get2DA(int nTableId);
};

struct CNWRules {
    C2DATableList* m_p2DATables;
    inline C2DATableList* Get2DATables() { return m_p2DATables; }
};

extern CNWRules* g_pRules;
extern unsigned char g_nObjLookupOk;

class CMeshPart {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4c();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5c();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6c();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7c();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8c();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9c();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAc();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBc();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCc();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDc();
    virtual void VFuncE0();
    virtual void VFuncE4();
    virtual void VFuncE8();
    virtual void VFuncEc();
    virtual void VFuncF0();
    virtual void VFuncF4();
    virtual void VFuncF8();
    virtual void VFuncFc();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10c();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual void VFunc118();
    virtual void VFunc11c();
    virtual void VFunc120();
    virtual void VFunc124();
    virtual void VFunc128();
    virtual void VFunc12c();
    virtual void VFunc130();
    virtual void VFunc134();
    virtual void VFunc138();
    virtual void VFunc13c();
    virtual void VFunc140();
    virtual void VFunc144();
    virtual void VFunc148();
    virtual void VFunc14c();
    virtual void VFunc150();
    virtual void VFunc154();
    virtual void VFunc158();
    virtual void VFunc15c();
    virtual void VFunc160();
    virtual void VFunc164();
    virtual void VFunc168();
    virtual void VFunc16c();
    virtual void VFunc170();
    virtual void VFunc174();
    virtual void VFunc178();
    virtual void VFunc17c();
    virtual void VFunc180();
    virtual void VFunc184();
    virtual void VFunc188();
    virtual void VFunc18c();
    virtual void VFunc190();
    virtual void VFunc194();
    virtual void VFunc198();
    virtual void VFunc19c();
    virtual void VFunc1A0();
    virtual void VFunc1A4();
    virtual void VFunc1A8();
    virtual void VFunc1Ac();
    virtual void VFunc1B0();
    virtual void VFunc1B4();
    virtual void VFunc1B8();
    virtual void VFunc1Bc();
    virtual void VFunc1C0();
    virtual void VFunc1C4();
    virtual void VFunc1C8();
    virtual void VFunc1Cc();
    virtual void VFunc1D0();
    virtual void VFunc1D4();
    virtual void VFunc1D8();
    virtual void VFunc1Dc();
    virtual void VFunc1E0();
    virtual void VFunc1E4();
    virtual void VFunc1E8();
    virtual void VFunc1Ec();
    virtual void VFunc1F0();
    virtual bool SetMaterial(const char* szMaterial); // +0x1f4
};

class CVisualModel {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual CMeshPart* GetMeshPart(int nPartId); // +0x0c
};

class CNWSCreature {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4c();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5c();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6c();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7c();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8c();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9c();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAc();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBc();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual CVisualModel* GetVisualModel(); // +0xcc

    int m_nPad04[308];
    int m_nMaterialRow; // +0x4d4
    inline int GetMaterialRow() { return m_nMaterialRow; }
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CNWSCreature* AsCreature(); // +0x18
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pOutId);
    int StackPopString(CExoString* pOutString);
    int StackPushInteger(int nValue);
};

class CServerExoAppInternal {
public:
    unsigned char GetGameObject(unsigned int* pId, CGameObject** ppOutObj);
};

struct CClientExoAppInternal {
    int m_nPad00[39];
    CVirtualMachine* m_pVirtualMachine;  // +0x9c
    CServerExoAppInternal* m_pServerApp; // +0xa0
    inline CServerExoAppInternal* GetServerApp() { return m_pServerApp; }
};

extern CClientExoAppInternal* g_pClientApp;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandSetMaterial(int nCommandId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandSetMaterial(int nCommandId, int nNumParams) {
    CExoString sMaterial;
    CVirtualMachine* pVM = g_pClientApp->m_pVirtualMachine;
    int nRet;
    unsigned int oidTarget;
    if (pVM->StackPopObject(&oidTarget)) {
        unsigned int oidLookup = oidTarget;
        CGameObject* pGameObj;
        CNWSCreature* pCreature;
        if (g_pClientApp->GetServerApp()->GetGameObject(&oidLookup, &pGameObj) == g_nObjLookupOk &&
            (pCreature = pGameObj->AsCreature()) != 0) {
            if (pVM->StackPopString(&sMaterial)) {
                CMeshPart* pMainPart = pCreature->GetVisualModel()->GetMeshPart(0xff);
                int bApplied;
                    if (sMaterial.IsEmpty()) {
                        if (pCreature->GetMaterialRow() && g_pRules->Get2DATables()->Get2DA(0x1d)->GetStringEntry(pCreature->GetMaterialRow(), "Mat", &sMaterial)) {
                            bApplied = pMainPart->SetMaterial(sMaterial.CStr());
                            if (bApplied && pCreature->GetVisualModel()->GetMeshPart(0xfe)) {
                                bApplied = pCreature->GetVisualModel()->GetMeshPart(0xfe)->SetMaterial(sMaterial.CStr());
                            }
                        } else {
                            bApplied = pMainPart->SetMaterial(0);
                            if (bApplied && pCreature->GetVisualModel()->GetMeshPart(0xfe)) {
                                bApplied = pCreature->GetVisualModel()->GetMeshPart(0xfe)->SetMaterial(0);
                            }
                        }
                    } else {
                        bApplied = pMainPart->SetMaterial(sMaterial.CStr());
                        if (bApplied && pCreature->GetVisualModel()->GetMeshPart(0xfe)) {
                            bApplied = pCreature->GetVisualModel()->GetMeshPart(0xfe)->SetMaterial(sMaterial.CStr());
                        }
                    }
                nRet = pVM->StackPushInteger(bApplied) ? 0 : -99;
            } else {
                nRet = -100;
            }
        } else {
            nRet = 0;
        }
    } else {
        nRet = -100;
    }
    return nRet;
}
