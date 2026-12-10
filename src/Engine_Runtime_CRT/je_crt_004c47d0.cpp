// Function: je_crt_004c47d0
// Address:  0x004c47d0 (873 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:10:27.750Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c47d0
/*
 * Notes:
 * CNWSCreature::SetBodyMorphLevel(int nLevel) updates a creature's body morph level and applies the corresponding body and cloth morph targets from 2DA table 0x4e (Engine_Runtime_CRT / Creature Appearance subsystem).
 * 
 * Parameters and State:
 * - Takes int nLevel (+0x08 on stack, __thiscall ret 4) and returns 1 on zero-level reset, the boolean result of CModelPart::ApplyMorphTargets on success, or 0 if prerequisites fail.
 * - Reads and updates m_nBodyMorphLevel at CNWSCreature+0x4e0. Uses virtual CNWSCreature::GetCreatureModel() (vtbl +0xcc) and CCreatureModel::GetModelPart(0xff) (vtbl +0x0c) to locate the body model part.
 * 
 * Algorithm and Side Effects:
 * - Returns 0 immediately if GetCreatureModel() is null.
 * - Clamps nLevel to [0, 5] (nLevel < 5 ? (nLevel < 0 ? 0 : nLevel) : 5) and stores the result in m_nBodyMorphLevel; returns 1 immediately if the clamped level is 0.
 * - Fetches 2DA table 0x4e via g_pRules->m_p2DATables->Get2DA(0x4e), validates the creature model and body model part 0xff, and constructs two CExoString outputs (sBody, sCloth), two CExoArrayList<int> lists (lstValues, lstSlots), and column prefix sCol("Body").
 * - Looks up column "Body" + m_nBodyMorphLevel at GetBodyAppearanceRow(); if non-empty, appends slot 0 and sBody.AsINT().
 * - Looks up column "Cloth_Misc" + m_nBodyMorphLevel at GetBodyAppearanceRow(); if non-empty, appends slot 2 and sCloth.AsINT().
 * - If lstSlots.m_nCount > 0, invokes pPart->ApplyMorphTargets(lstSlots, lstValues) (vtbl +0x204) and returns its boolean result; otherwise returns 0.
 * 
 * Compiler Codegen Notes:
 * - Omitting <new> keeps operator delete without throw(), reproducing the exact MSVC 7.1 SEH state transitions (states 2 and 1) before CExoArrayList<int> buffer deallocation.
 * - Implicit CExoString(int) conversion inside sCol + m_nBodyMorphLevel allocates the conversion temporary before the operator+ return temporary at [esp+0x4c] and [esp+0x58], matching all stack slots and scratch registers identically.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(const char* pStr);
    CExoString(int nVal);
    ~CExoString();

    CExoString operator+(const CExoString& other) const;
    CExoString& operator=(const CExoString& other);
    CExoString& operator=(const char* pStr);
    int AsINT() const;
};

template<typename T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nCount;
    int m_nAllocSize;

    CExoArrayList() {
        m_nCount = 0;
        m_nAllocSize = 0;
        m_pElements = 0;
    }
    ~CExoArrayList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }
    void Add(const T& item);
};

class C2DA {
public:
    void GetCExoStringEntry(int nRow, const CExoString& sColumn, CExoString* pOut);
};

class C2DATableList {
public:
    C2DA* Get2DA(int nTableId);
};

class CRules {
public:
    C2DATableList* m_p2DATables;
};

extern CRules* g_pRules;

class CModelPart {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1c();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2c();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3c();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4c();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    virtual void Pad5c();
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
    virtual void Pad6c();
    virtual void Pad70();
    virtual void Pad74();
    virtual void Pad78();
    virtual void Pad7c();
    virtual void Pad80();
    virtual void Pad84();
    virtual void Pad88();
    virtual void Pad8c();
    virtual void Pad90();
    virtual void Pad94();
    virtual void Pad98();
    virtual void Pad9c();
    virtual void PadA0();
    virtual void PadA4();
    virtual void PadA8();
    virtual void PadAc();
    virtual void PadB0();
    virtual void PadB4();
    virtual void PadB8();
    virtual void PadBc();
    virtual void PadC0();
    virtual void PadC4();
    virtual void PadC8();
    virtual void PadCc();
    virtual void PadD0();
    virtual void PadD4();
    virtual void PadD8();
    virtual void PadDc();
    virtual void PadE0();
    virtual void PadE4();
    virtual void PadE8();
    virtual void PadEc();
    virtual void PadF0();
    virtual void PadF4();
    virtual void PadF8();
    virtual void PadFc();
    virtual void Pad100();
    virtual void Pad104();
    virtual void Pad108();
    virtual void Pad10c();
    virtual void Pad110();
    virtual void Pad114();
    virtual void Pad118();
    virtual void Pad11c();
    virtual void Pad120();
    virtual void Pad124();
    virtual void Pad128();
    virtual void Pad12c();
    virtual void Pad130();
    virtual void Pad134();
    virtual void Pad138();
    virtual void Pad13c();
    virtual void Pad140();
    virtual void Pad144();
    virtual void Pad148();
    virtual void Pad14c();
    virtual void Pad150();
    virtual void Pad154();
    virtual void Pad158();
    virtual void Pad15c();
    virtual void Pad160();
    virtual void Pad164();
    virtual void Pad168();
    virtual void Pad16c();
    virtual void Pad170();
    virtual void Pad174();
    virtual void Pad178();
    virtual void Pad17c();
    virtual void Pad180();
    virtual void Pad184();
    virtual void Pad188();
    virtual void Pad18c();
    virtual void Pad190();
    virtual void Pad194();
    virtual void Pad198();
    virtual void Pad19c();
    virtual void Pad1A0();
    virtual void Pad1A4();
    virtual void Pad1A8();
    virtual void Pad1Ac();
    virtual void Pad1B0();
    virtual void Pad1B4();
    virtual void Pad1B8();
    virtual void Pad1Bc();
    virtual void Pad1C0();
    virtual void Pad1C4();
    virtual void Pad1C8();
    virtual void Pad1Cc();
    virtual void Pad1D0();
    virtual void Pad1D4();
    virtual void Pad1D8();
    virtual void Pad1Dc();
    virtual void Pad1E0();
    virtual void Pad1E4();
    virtual void Pad1E8();
    virtual void Pad1Ec();
    virtual void Pad1F0();
    virtual void Pad1F4();
    virtual void Pad1F8();
    virtual void Pad1Fc();
    virtual void Pad200();
    virtual bool ApplyMorphTargets(const CExoArrayList<int>& lstSlots, const CExoArrayList<int>& lstValues); // +0x204
};

class CCreatureModel {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual CModelPart* GetModelPart(int nPartId); // +0x0c
};

class CNWSCreature {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1c();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2c();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3c();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4c();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    virtual void Pad5c();
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
    virtual void Pad6c();
    virtual void Pad70();
    virtual void Pad74();
    virtual void Pad78();
    virtual void Pad7c();
    virtual void Pad80();
    virtual void Pad84();
    virtual void Pad88();
    virtual void Pad8c();
    virtual void Pad90();
    virtual void Pad94();
    virtual void Pad98();
    virtual void Pad9c();
    virtual void PadA0();
    virtual void PadA4();
    virtual void PadA8();
    virtual void PadAc();
    virtual void PadB0();
    virtual void PadB4();
    virtual void PadB8();
    virtual void PadBc();
    virtual void PadC0();
    virtual void PadC4();
    virtual void PadC8();
    virtual CCreatureModel* GetCreatureModel(); // +0xcc

    int m_nPad04[311];
    int m_nBodyMorphLevel; // +0x4e0

    int GetBodyAppearanceRow();
    int SetBodyMorphLevel(int nLevel);
};

int CNWSCreature::SetBodyMorphLevel(int nLevel) {
    if (!GetCreatureModel()) {
        return 0;
    }

    int nClamped;
    if (nLevel < 5) {
        nClamped = (nLevel < 0) ? 0 : nLevel;
    } else {
        nClamped = 5;
    }
    m_nBodyMorphLevel = nClamped;
    if (nClamped == 0) {
        return 1;
    }

    C2DA* p2DA = g_pRules->m_p2DATables->Get2DA(0x4e);
    if (p2DA && GetCreatureModel()) {
        CModelPart* pPart = GetCreatureModel()->GetModelPart(0xff);
        if (pPart) {
            CExoString sBody;
            CExoString sCloth;
            CExoArrayList<int> lstValues;
            CExoArrayList<int> lstSlots;
            CExoString sCol("Body");

            sCol = sCol + m_nBodyMorphLevel;
            p2DA->GetCExoStringEntry(GetBodyAppearanceRow(), sCol, &sBody);
            if (sBody.m_sString && sBody.m_sString[0] != '\0') {
                lstSlots.Add(0);
                lstValues.Add(sBody.AsINT());
            }

            sCol = "Cloth_Misc";
            sCol = sCol + m_nBodyMorphLevel;
            p2DA->GetCExoStringEntry(GetBodyAppearanceRow(), sCol, &sCloth);
            if (sCloth.m_sString && sCloth.m_sString[0] != '\0') {
                lstSlots.Add(2);
                lstValues.Add(sCloth.AsINT());
            }

            if (lstSlots.m_nCount > 0) {
                return pPart->ApplyMorphTargets(lstSlots, lstValues);
            }
        }
    }

    return 0;
}
