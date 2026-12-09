// Function: je_anim_0045ec30
// Address:  0x0045ec30 (1455 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:11:57.082Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0045ec30
/*
 * Notes:
 * Subsystem & Role:
 * `CGameObjectPool::Initialize` (`Animation_Skeleton.cpp`) allocates, reallocates, and assigns packed `CObjectID` handles for a typed pool of static and dynamic BioWare Aurora Engine game objects (modules, areas, creatures, doors, triggers, placeables, waypoints, sounds, cameras, stores, encounters).
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, `CGameObjectPool*`): `m_ppObjects` (`+0x00`), `m_nStaticCount` (`+0x04`), `m_nDynamicCount` (`+0x08`), `m_pFlags` (`+0x0c`), `m_nFreeCount` (`+0x10`), and `m_pObjectIDs` (`+0x14`).
 * - `nAreaIndex` (`unsigned long`): area index packed into bits 19..26 (unless `nObjectType == 7`, where each pooled entry uses its slot index as area index).
 * - `nObjectType` (`unsigned long`): Aurora object type ID (`2, 4, 5, 7, 8, 9, 11..15`), packed into bits 27..31.
 * - `nStaticCount` (`unsigned long`): number of static object slots.
 * - `nDynamicCount` (`unsigned long`): number of dynamic object slots; sentinel `0xffffffff` defaults to `8`.
 * 
 * Algorithm & Side Effects:
 * Defaults `nDynamicCount` to `8` when `0xffffffff`. If `nStaticCount + nDynamicCount != m_nStaticCount + m_nDynamicCount`, destroys all existing objects via their virtual deleting destructor (`vtable[0]`), frees `m_ppObjects`, `m_pFlags`, and `m_pObjectIDs`, updates `m_nStaticCount` and `m_nDynamicCount`, and when `nTotal != 0`, allocates fresh arrays (`new CGameObject*[nTotal]`, `new unsigned long[nTotal]`, `new CObjectID[nTotal]`), zero-fills `m_ppObjects`, and constructs each `m_ppObjects[i]` via an 11-case `switch (nObjectType)` factory. Finally resets every object (`vtable+0x08`) and assigns packed `CObjectID`s (`vtable+0x98`): static slots `[0, m_nStaticCount)` get the static bit (`0x20000`) and 17-bit index `i`, while dynamic slots `[m_nStaticCount, nTotal)` clear the static bit, set dynamic bit (`0x40000`), generation `1` (bits 14..16), and 14-bit index `j - m_nStaticCount`.
 * 
 * Codegen Notes:
 * Writing `if (nStaticCount + nDynamicCount != m_nStaticCount + m_nDynamicCount)` directly before declaring `nTotal` reproduces MSVC 7.1's `mov ecx,[esi+0x8]; mov eax,[esi+0x4]; add eax,ecx` scheduling and cleanup-loop scratch register coloring. Inline `CObjectID` bit-packing helpers using external bitmask/shift globals emit exact guarded `OBJECT_INVALID` checks and shift/mask sequences, and the 11 `new Derived()` cases in source order `(2, 4, 5, 7, 9, 11, 12, 13, 8, 14, 15)` match all 12 SEH states (`0..11`) and the 14-entry jump table.
 */

// CGameObjectPool::Initialize - BioWare Aurora Engine Typed Game Object Pool Allocation & ID Assignment

extern "C" void* __cdecl memset(void* pDst, int nVal, unsigned int nSize);

extern unsigned long g_nObjectInvalid;
extern unsigned long g_nObjectTypeMask;
extern unsigned long g_nObjectTypeShift;
extern unsigned long g_nObjectAreaMask;
extern unsigned long g_nObjectAreaShift;
extern unsigned long g_nObjectDynamicBit;
extern unsigned long g_nObjectStaticBit;
extern unsigned long g_nObjectGenMask;
extern unsigned long g_nObjectGenShift;
extern unsigned long g_nObjectDynIndexMask;
extern unsigned long g_nObjectDynIndexShift;
extern unsigned long g_nObjectStaticIndexMask;
extern unsigned long g_nObjectStaticIndexShift;

class CObjectID {
public:
    unsigned long m_nID;

    CObjectID() {
        m_nID = g_nObjectInvalid;
    }

    void SetObjectType(unsigned long nType) {
        if (m_nID == g_nObjectInvalid) {
            m_nID = 0;
        }
        m_nID = (m_nID & ~g_nObjectTypeMask) | ((nType << g_nObjectTypeShift) & g_nObjectTypeMask);
    }

    void SetAreaIndex(unsigned long nArea) {
        if (m_nID == g_nObjectInvalid) {
            m_nID = 0;
        }
        m_nID = (m_nID & ~g_nObjectAreaMask) | ((nArea << g_nObjectAreaShift) & g_nObjectAreaMask);
    }

    void SetStaticFlag(int bStatic) {
        if (m_nID == g_nObjectInvalid) {
            m_nID = 0;
        }
        if (bStatic) {
            m_nID |= g_nObjectStaticBit;
        } else {
            m_nID &= ~g_nObjectStaticBit;
        }
    }

    void SetDynamicFlag(int bDynamic) {
        if (m_nID == g_nObjectInvalid) {
            m_nID = 0;
        }
        if (bDynamic) {
            m_nID |= g_nObjectDynamicBit;
        } else {
            m_nID &= ~g_nObjectDynamicBit;
        }
    }

    void SetGeneration(unsigned long nGen) {
        if (m_nID == g_nObjectInvalid) {
            m_nID = 0;
        }
        if (!(m_nID & g_nObjectStaticBit)) {
            m_nID = (m_nID & ~g_nObjectGenMask) | ((nGen << g_nObjectGenShift) & g_nObjectGenMask);
        }
    }

    void SetIndex(unsigned long nIndex) {
        if (m_nID == g_nObjectInvalid) {
            m_nID = 0;
        }
        if (m_nID & g_nObjectStaticBit) {
            m_nID = (m_nID & ~g_nObjectStaticIndexMask) | ((nIndex << g_nObjectStaticIndexShift) & g_nObjectStaticIndexMask);
        } else {
            m_nID = (m_nID & ~g_nObjectDynIndexMask) | ((nIndex << g_nObjectDynIndexShift) & g_nObjectDynIndexMask);
        }
    }
};

class CGameObject {
public:
    virtual ~CGameObject() {}
    virtual void VSlot04() {}
    virtual void Reset() {}
    virtual void VSlot0C() {}
    virtual void VSlot10() {}
    virtual void VSlot14() {}
    virtual void VSlot18() {}
    virtual void VSlot1C() {}
    virtual void VSlot20() {}
    virtual void VSlot24() {}
    virtual void VSlot28() {}
    virtual void VSlot2C() {}
    virtual void VSlot30() {}
    virtual void VSlot34() {}
    virtual void VSlot38() {}
    virtual void VSlot3C() {}
    virtual void VSlot40() {}
    virtual void VSlot44() {}
    virtual void VSlot48() {}
    virtual void VSlot4C() {}
    virtual void VSlot50() {}
    virtual void VSlot54() {}
    virtual void VSlot58() {}
    virtual void VSlot5C() {}
    virtual void VSlot60() {}
    virtual void VSlot64() {}
    virtual void VSlot68() {}
    virtual void VSlot6C() {}
    virtual void VSlot70() {}
    virtual void VSlot74() {}
    virtual void VSlot78() {}
    virtual void VSlot7C() {}
    virtual void VSlot80() {}
    virtual void VSlot84() {}
    virtual void VSlot88() {}
    virtual void VSlot8C() {}
    virtual void VSlot90() {}
    virtual void VSlot94() {}
    virtual void SetObjectID(const CObjectID& rID) {}
};

class CGameObjectModule : public CGameObject { public: unsigned char m_aPad[0x7e4]; CGameObjectModule(); };
class CGameObjectWaypoint : public CGameObject { public: unsigned char m_aPad[0x1bc]; CGameObjectWaypoint(); };
class CGameObjectArea : public CGameObject { public: unsigned char m_aPad[0x12ec]; CGameObjectArea(); };
class CGameObjectTrigger : public CGameObject { public: unsigned char m_aPad[0x254]; CGameObjectTrigger(); };
class CGameObjectDoor : public CGameObject { public: unsigned char m_aPad[0x5a4]; CGameObjectDoor(); };
class CGameObjectSound : public CGameObject { public: unsigned char m_aPad[0x84]; CGameObjectSound(); };
class CGameObjectPlaceable : public CGameObject { public: unsigned char m_aPad[0x23c]; CGameObjectPlaceable(); };
class CGameObjectCreature : public CGameObject { public: unsigned char m_aPad[0x1f5c]; CGameObjectCreature(); };
class CGameObjectCamera : public CGameObject { public: unsigned char m_aPad[0x3ac]; CGameObjectCamera(); };
class CGameObjectStore : public CGameObject { public: unsigned char m_aPad[0x98]; CGameObjectStore(); };
class CGameObjectEncounter : public CGameObject { public: unsigned char m_aPad[0x6c]; CGameObjectEncounter(); };

class CGameObjectPool {
public:
    CGameObject** m_ppObjects;      // +0x00
    unsigned long m_nStaticCount;   // +0x04
    unsigned long m_nDynamicCount;  // +0x08
    unsigned long* m_pFlags;        // +0x0c
    unsigned long m_nFreeCount;     // +0x10
    CObjectID* m_pObjectIDs;        // +0x14

    void Initialize(unsigned long nAreaIndex, unsigned long nObjectType, unsigned long nStaticCount, unsigned long nDynamicCount);
};

void CGameObjectPool::Initialize(unsigned long nAreaIndex, unsigned long nObjectType, unsigned long nStaticCount, unsigned long nDynamicCount) {
    if (nDynamicCount == 0xffffffff) {
        nDynamicCount = 8;
    }

    if (nStaticCount + nDynamicCount != m_nStaticCount + m_nDynamicCount) {
        if (m_ppObjects != 0) {
            for (unsigned long i = 0; i < m_nStaticCount + m_nDynamicCount; i++) {
                if (m_ppObjects[i] != 0) {
                    delete m_ppObjects[i];
                }
            }
            delete[] m_ppObjects;
            m_ppObjects = 0;
        }

        delete[] m_pFlags;
        m_pFlags = 0;
        m_nFreeCount = 0;

        if (m_pObjectIDs != 0) {
            delete[] m_pObjectIDs;
            m_pObjectIDs = 0;
        }

        m_nStaticCount = nStaticCount;
        m_nDynamicCount = nDynamicCount;

        unsigned long nTotal = nStaticCount + nDynamicCount;
        if (nTotal != 0) {
            m_ppObjects = new CGameObject*[nTotal];
            m_pFlags = new unsigned long[nTotal];
            m_pObjectIDs = new CObjectID[nTotal];
            memset(m_ppObjects, 0, nTotal * sizeof(CGameObject*));

            for (unsigned long i = 0; i < nTotal; i++) {
                m_pFlags[i] = 0;
                switch (nObjectType) {
                case 2:
                    m_ppObjects[i] = new CGameObjectModule();
                    break;
                case 4:
                    m_ppObjects[i] = new CGameObjectWaypoint();
                    break;
                case 5:
                    m_ppObjects[i] = new CGameObjectArea();
                    break;
                case 7:
                    m_ppObjects[i] = new CGameObjectTrigger();
                    break;
                case 9:
                    m_ppObjects[i] = new CGameObjectDoor();
                    break;
                case 11:
                    m_ppObjects[i] = new CGameObjectSound();
                    break;
                case 12:
                    m_ppObjects[i] = new CGameObjectPlaceable();
                    break;
                case 13:
                    m_ppObjects[i] = new CGameObjectCreature();
                    break;
                case 8:
                    m_ppObjects[i] = new CGameObjectCamera();
                    break;
                case 14:
                    m_ppObjects[i] = new CGameObjectStore();
                    break;
                case 15:
                    m_ppObjects[i] = new CGameObjectEncounter();
                    break;
                }
            }
        }
    }

    CObjectID cObjID;
    cObjID.SetObjectType(nObjectType);

    for (unsigned long i = 0; i < m_nStaticCount; i++) {
        m_ppObjects[i]->Reset();
        if (nObjectType == 7) {
            cObjID.SetAreaIndex(i);
        } else {
            cObjID.SetAreaIndex(nAreaIndex);
        }
        cObjID.SetStaticFlag(1);
        cObjID.SetIndex(i);
        m_ppObjects[i]->SetObjectID(cObjID);
    }

    for (unsigned long j = m_nStaticCount; j < m_nStaticCount + m_nDynamicCount; j++) {
        m_ppObjects[j]->Reset();
        if (nObjectType == 7) {
            cObjID.SetAreaIndex(j);
        } else {
            cObjID.SetAreaIndex(nAreaIndex);
        }
        cObjID.SetStaticFlag(0);
        cObjID.SetDynamicFlag(1);
        cObjID.SetGeneration(1);
        cObjID.SetIndex(j - m_nStaticCount);
        m_ppObjects[j]->SetObjectID(cObjID);
    }
}
