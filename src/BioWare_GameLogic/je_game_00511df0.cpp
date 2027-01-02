// Function: je_game_00511df0
// Address:  0x00511df0 (190 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T10:00:33.407Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00511df0
/*
 * Notes:
 * Member function, this in ECX, no stack arguments. It looks up two objects through app+0xa0 from the ids at +0x3c and +0x40, each copied to a temporary that is passed by address. If both exist and the pointer at +0x50 is set, it gets each object's visual through virtual slot +0xcc and that visual's node 0xff through slot +0x0c. The object at +0x50 then receives (node of the +0x40 object, string at +0x00, 0, 0) through slot +0x90 and (node of the +0x3c object, string at +0x0c) through slot +0x100. Nothing happens if any pointer is missing. Calling the target a beam with a source and a target end is an inference from the paired calls; offsets, slots and argument order come from the listing.
 */

class CObjectId {
public:
    unsigned long m_nId;
    CObjectId(const CObjectId& other) { m_nId = other.m_nId; }
};

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    char* CStr() const;
};

class CVisualNode;

class CAurObject {
public:
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08();
    virtual CVisualNode* GetChildNode(int nIndex); // +0x0c
};

class CGameObject {
public:
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0c();
    virtual void Slot10(); virtual void Slot14(); virtual void Slot18(); virtual void Slot1c();
    virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2c();
    virtual void Slot30(); virtual void Slot34(); virtual void Slot38(); virtual void Slot3c();
    virtual void Slot40(); virtual void Slot44(); virtual void Slot48(); virtual void Slot4c();
    virtual void Slot50(); virtual void Slot54(); virtual void Slot58(); virtual void Slot5c();
    virtual void Slot60(); virtual void Slot64(); virtual void Slot68(); virtual void Slot6c();
    virtual void Slot70(); virtual void Slot74(); virtual void Slot78(); virtual void Slot7c();
    virtual void Slot80(); virtual void Slot84(); virtual void Slot88(); virtual void Slot8c();
    virtual void Slot90(); virtual void Slot94(); virtual void Slot98(); virtual void Slot9c();
    virtual void Slota0(); virtual void Slota4(); virtual void Slota8(); virtual void Slotac();
    virtual void Slotb0(); virtual void Slotb4(); virtual void Slotb8(); virtual void Slotbc();
    virtual void Slotc0(); virtual void Slotc4(); virtual void Slotc8();
    virtual CAurObject* GetVisual(); // +0xcc
};

class CBeamEffect {
public:
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0c();
    virtual void Slot10(); virtual void Slot14(); virtual void Slot18(); virtual void Slot1c();
    virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2c();
    virtual void Slot30(); virtual void Slot34(); virtual void Slot38(); virtual void Slot3c();
    virtual void Slot40(); virtual void Slot44(); virtual void Slot48(); virtual void Slot4c();
    virtual void Slot50(); virtual void Slot54(); virtual void Slot58(); virtual void Slot5c();
    virtual void Slot60(); virtual void Slot64(); virtual void Slot68(); virtual void Slot6c();
    virtual void Slot70(); virtual void Slot74(); virtual void Slot78(); virtual void Slot7c();
    virtual void Slot80(); virtual void Slot84(); virtual void Slot88(); virtual void Slot8c();
    virtual void SetSource(CVisualNode* pRoot, const char* sNodeName, int nFlags, int nUser); // +0x90
    virtual void Slot94(); virtual void Slot98(); virtual void Slot9c(); virtual void Slota0();
    virtual void Slota4(); virtual void Slota8(); virtual void Slotac(); virtual void Slotb0();
    virtual void Slotb4(); virtual void Slotb8(); virtual void Slotbc(); virtual void Slotc0();
    virtual void Slotc4(); virtual void Slotc8(); virtual void Slotcc(); virtual void Slotd0();
    virtual void Slotd4(); virtual void Slotd8(); virtual void Slotdc(); virtual void Slote0();
    virtual void Slote4(); virtual void Slote8(); virtual void Slotec(); virtual void Slotf0();
    virtual void Slotf4(); virtual void Slotf8(); virtual void Slotfc();
    virtual void SetTarget(CVisualNode* pRoot, const char* sNodeName); // +0x100
};

class CClientExoApp {
public:
    CGameObject* GetGameObject(const CObjectId& oidObject);
};

class CAppManager {
public:
    char m_pad00[0xa0];
    CClientExoApp* m_pClientExoApp; // +0xa0

    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

class CBeamAttachment {
public:
    CExoString m_sSourceNode; // +0x00
    CExoString m_sTargetNode; // +0x0c
    char m_pad18[0x24];
    CObjectId m_oidTarget;    // +0x3c
    CObjectId m_oidSource;    // +0x40
    char m_pad44[0x0c];
    CBeamEffect* m_pBeam;     // +0x50

    void AttachBeam();
};

void CBeamAttachment::AttachBeam() {
    CGameObject* pTarget = g_pAppManager->GetClientExoApp()->GetGameObject(CObjectId(m_oidTarget));
    CGameObject* pSource = g_pAppManager->GetClientExoApp()->GetGameObject(CObjectId(m_oidSource));
    if (pTarget && pSource && m_pBeam) {
        m_pBeam->SetSource(pSource->GetVisual()->GetChildNode(0xff), m_sSourceNode.CStr(), 0, 0);
        m_pBeam->SetTarget(pTarget->GetVisual()->GetChildNode(0xff), m_sTargetNode.CStr());
    }
}
