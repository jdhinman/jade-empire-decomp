// Function: je_crt_004c4b40
// Address:  0x004c4b40 (874 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:10:52.624Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c4b40
/*
 * Notes:
 * CNWSCreature::SetHeadMorphLevel(int nLevel) updates a creature's head morph level and applies the corresponding head morph targets from 2DA tables 0x4e (body) and 0x4f (head) (Engine_Runtime_CRT / Creature Appearance subsystem).
 * 
 * Parameters and State:
 * - Takes int nLevel (+0x08 on stack, __thiscall ret 4) and returns 1 on zero-level reset, the boolean result of CModelPart::ApplyMorphTargets on success, or 0 if prerequisites fail.
 * - Reads m_nBodyMorphLevel at CNWSCreature+0x4e0 (for single-piece creatures without a separate head part) and updates m_nHeadMorphLevel at +0x4e4 (for creatures with a separate head model part 0xfe).
 * 
 * Algorithm and Side Effects:
 * - Fetches 2DA tables 0x4e (pBody2DA) and 0x4f (pHead2DA) via g_pRules->m_p2DATables->Get2DA and returns 0 if the creature model or either 2DA is unavailable.
 * - Queries CCreatureModel::GetModelPart(0xfe) to detect a separate head part:
 *   - If no separate head exists (pPart == 0), checks m_nBodyMorphLevel (returning 1 if 0), builds column "Head" + m_nBodyMorphLevel, fetches body part 0xff, and reads from pBody2DA at GetBodyAppearanceRow().
 *   - If a separate head exists, sets bHasSeparateHead = 1, clamps nLevel to [0, 5], stores it in m_nHeadMorphLevel (returning 1 if 0), builds column "Head" + nClamped, and reads from pHead2DA at GetHeadAppearanceRow().
 * - If pPart is valid and !sHead.IsEmpty(), constructs two CExoArrayList<int> containers (lstValues, lstSlots), appends slot 0 (when bHasSeparateHead is set) and slot 1 with sHead.AsINT(), and calls pPart->ApplyMorphTargets(lstSlots, lstValues) (vtbl +0x204).
 * 
 * Compiler Codegen Notes:
 * - Ternary initialization of pPart produces the exact jne/jmp/xor edi,edi control flow, while omitting <new> preserves the SEH cleanup transitions around CExoArrayList<int> deallocation.
 * - Implicit CExoString(int) conversion inside sCol + level matches both temporary stack slots and scratch-register allocation across all 252 instructions.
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
    int IsEmpty() const;
    int AsINT() const;
};

template<typename T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nCount;
    int m_nAllocSize;

    CExoArrayList(int nInitialSize = 0);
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
    int m_nHeadMorphLevel; // +0x4e4

    int GetBodyAppearanceRow();
    int GetHeadAppearanceRow();
    int SetHeadMorphLevel(int nLevel);
};

int CNWSCreature::SetHeadMorphLevel(int nLevel) {
    CExoString sHead;
    C2DA* pBody2DA = g_pRules->m_p2DATables->Get2DA(0x4e);
    C2DA* pHead2DA = g_pRules->m_p2DATables->Get2DA(0x4f);

    if (!GetCreatureModel() || !pBody2DA || !pHead2DA) {
        return 0;
    }

    CModelPart* pPart = GetCreatureModel() ? GetCreatureModel()->GetModelPart(0xfe) : 0;

    int bHasSeparateHead = 0;
    CExoString sCol("Head");

    if (!pPart) {
        if (m_nBodyMorphLevel == 0) {
            return 1;
        }
        sCol = sCol + m_nBodyMorphLevel;
        pPart = GetCreatureModel()->GetModelPart(0xff);
        pBody2DA->GetCExoStringEntry(GetBodyAppearanceRow(), sCol, &sHead);
    } else {
        bHasSeparateHead = 1;
        int nClamped;
        if (nLevel < 5) {
            nClamped = (nLevel < 0) ? 0 : nLevel;
        } else {
            nClamped = 5;
        }
        m_nHeadMorphLevel = nClamped;
        if (nClamped == 0) {
            return 1;
        }
        sCol = sCol + nClamped;
        pHead2DA->GetCExoStringEntry(GetHeadAppearanceRow(), sCol, &sHead);
    }

    if (pPart && !sHead.IsEmpty()) {
        CExoArrayList<int> lstValues(0);
        CExoArrayList<int> lstSlots(0);
        if (bHasSeparateHead) {
            lstSlots.Add(0);
            lstValues.Add(sHead.AsINT());
        }
        lstSlots.Add(1);
        lstValues.Add(sHead.AsINT());
        return pPart->ApplyMorphTargets(lstSlots, lstValues);
    }

    return 0;
}
