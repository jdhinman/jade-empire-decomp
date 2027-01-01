// Function: je_crt_004f11a0
// Address:  0x004f11a0 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:24:11.969Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f11a0
/*
 * Notes:
 * Resets all thirteen henchman slots on a player creature. The slot array begins at offset +0xA68 and each slot is 0x8C bytes, with the object id in the first dword. For each index 0 through 12 the function resolves the live creature through GetHenchmanObject. Empty slots are skipped. For a live slot it calls ClearHenchmanSlot with flag 0, writes the global invalid object id into the slot, then invokes virtual method +0xB0 on the creature with argument 0 to clear its current action. The inlined bounds check is redundant with the loop counter but remains in the binary. Modders who change the henchman count must update both the loop bound and the 0x8C stride. The function is thiscall with plain ret and does not allocate memory. Calling it while a henchman is mid-action will forcibly clear that action through the virtual slot.
 */

extern unsigned long g_oidInvalid;

class CGameObject {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void ClearAction(int nFlag);
};

struct SHenchmanSlot {
    unsigned long m_oidHenchman;
    unsigned char m_pad[0x88];
};

class CPlayerCreature {
public:
    unsigned char m_pad[0xa68];
    SHenchmanSlot m_aHenchmen[13];
    CGameObject* GetHenchmanObject(int nSlot);
    void ClearHenchmanSlot(int nSlot, int nFlag);
    CGameObject* GetHenchmanChecked(int nSlot) {
        if (nSlot < 0 || nSlot >= 13) {
            return 0;
        }
        return GetHenchmanObject(nSlot);
    }
    void ResetHenchmen();
};

void CPlayerCreature::ResetHenchmen() {
    int i;
    CGameObject* pObj;
    for (i = 0; i < 13; ++i) {
        pObj = GetHenchmanChecked(i);
        if (pObj) {
            ClearHenchmanSlot(i, 0);
            m_aHenchmen[i].m_oidHenchman = g_oidInvalid;
            pObj->ClearAction(0);
        }
    }
}
