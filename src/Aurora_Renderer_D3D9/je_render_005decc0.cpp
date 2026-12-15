// Function: je_render_005decc0
// Address:  0x005decc0 (175 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:54:23.477Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005decc0
/*
 * Notes:
 * Role & Subsystem: CAurNodeAttachment::~CAurNodeAttachment (Aurora_Renderer_D3D9.cpp) is the virtual destructor for a render-scene node attachment object derived from CAurRenderAttachment. It detaches its attached node from the target model if not already owned by the model's controller root, notifies the target model of removal, unregisters its tracked smart pointer, and chains to the base destructor.
 * 
 * Parameters & Key Offsets:
 * - this (ecx): CAurNodeAttachment instance derived from CAurRenderAttachment (base size 0x10).
 * - +0x10: m_pAttachNode (void* scene node attached to target).
 * - +0x14: m_pTarget (CAurTrackedPtr holding CAurModel* m_pObject).
 * - +0x24: m_nAttachParam (int parameter forwarded to CAurModel::OnAttachmentRemoved at vtable +0x70).
 * - CAurModel: m_refList at +0x04 (CAurRefList), m_pController at +0x20C (CAurController* with GetRootNode() at vtable +0x14; CAurAttachRoot::m_pAttachNode at +0x14).
 * 
 * Algorithm & Compiler Codegen Notes:
 * 1. Restores the CAurNodeAttachment vtable, sets EH state 1 (unwinding ~CAurTrackedPtr then ~CAurRenderAttachment), and checks m_pTarget.m_pObject.
 * 2. If m_pAttachNode is non-null, queries m_pController->GetRootNode() once and calls pTarget->DetachNode(m_pAttachNode) unless the root's attachment node already matches m_pAttachNode, using split if/else branches that tail-merge at push ecx; call DetachNode.
 * 3. Calls pTarget->OnAttachmentRemoved(m_nAttachParam).
 * 4. Inlines ~CAurTrackedPtr() calling m_refList.Remove(this) (marked throw() so MSVC reuses the [esp+0x0C] this slot via push ecx and omits the dead EH state-0 write) before calling ~CAurRenderAttachment() at state -1.
 */

class CAurTrackedPtr;

class CAurRefList {
public:
    void Remove(CAurTrackedPtr* const& rpPtr) throw();
};

class CAurAttachRoot {
public:
    unsigned char m_pad00[0x14];
    void* m_pAttachNode;
};

class CAurController {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual CAurAttachRoot* GetRootNode(); // +0x14
};

class CAurModel {
public:
    virtual void Pad00(); virtual void Pad04(); virtual void Pad08(); virtual void Pad0C();
    virtual void Pad10(); virtual void Pad14(); virtual void Pad18(); virtual void Pad1C();
    virtual void Pad20(); virtual void Pad24(); virtual void Pad28(); virtual void Pad2C();
    virtual void Pad30(); virtual void Pad34(); virtual void Pad38(); virtual void Pad3C();
    virtual void Pad40(); virtual void Pad44(); virtual void Pad48(); virtual void Pad4C();
    virtual void Pad50(); virtual void Pad54(); virtual void Pad58(); virtual void Pad5C();
    virtual void Pad60(); virtual void Pad64(); virtual void Pad68(); virtual void Pad6C();
    virtual void OnAttachmentRemoved(int nParam); // +0x70

    CAurRefList m_refList;             // +0x04
    unsigned char m_pad08[0x204];      // +0x08..+0x20b
    CAurController* m_pController;     // +0x20c

    void DetachNode(void* pNode);
};

class CAurTrackedPtr {
public:
    CAurModel* m_pObject;

    ~CAurTrackedPtr() {
        if (m_pObject != 0) {
            CAurRefList* pList = &m_pObject->m_refList;
            pList->Remove(this);
        }
    }
};

class CAurRenderAttachment {
public:
    unsigned char m_basePad[0x0c];

    virtual ~CAurRenderAttachment();
};

class CAurNodeAttachment : public CAurRenderAttachment {
public:
    void* m_pAttachNode;               // +0x10
    CAurTrackedPtr m_pTarget;          // +0x14
    unsigned char m_pad18[0x0c];       // +0x18..+0x23
    int m_nAttachParam;                // +0x24

    virtual ~CAurNodeAttachment();
};

CAurNodeAttachment::~CAurNodeAttachment() {
    CAurModel* pTarget = m_pTarget.m_pObject;
    if (pTarget != 0) {
        if (m_pAttachNode != 0) {
            CAurAttachRoot* pRoot = 0;
            if (pTarget->m_pController != 0 && (pRoot = pTarget->m_pController->GetRootNode()) != 0) {
                void* pRootAttach = pRoot->m_pAttachNode;
                if (pRootAttach != m_pAttachNode) {
                    pTarget->DetachNode(m_pAttachNode);
                }
            } else {
                pTarget->DetachNode(m_pAttachNode);
            }
        }
        pTarget->OnAttachmentRemoved(m_nAttachParam);
    }
}
