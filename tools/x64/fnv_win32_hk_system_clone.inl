// D06720. Local call views: the shared headers still have unrelated names
// or void return types at the body +18, phantom +2c and action +1c slots.
namespace {
struct BodyCloneSlots : hkReferencedObject {
    virtual void slot0c() = 0;
    virtual void slot10() = 0;
    virtual void slot14() = 0;
    virtual hkpRigidBody* cloneBody() const = 0;
};
struct PhantomCloneSlots : hkReferencedObject {
    virtual void slot0c() = 0;
    virtual void slot10() = 0;
    virtual void slot14() = 0;
    virtual void slot18() = 0;
    virtual void slot1c() = 0;
    virtual void slot20() = 0;
    virtual void slot24() = 0;
    virtual void slot28() = 0;
    virtual hkpPhantom* clonePhantom() const = 0;
};
struct ActionCloneSlots : hkReferencedObject {
    virtual void slot0c() = 0;
    virtual void getEntities(hkArray<hkpEntity*>&) = 0;
    virtual void getPhantoms(hkArray<hkpPhantom*>&) = 0;
    virtual void slot18() = 0;
    virtual hkpAction* cloneAction(const hkArray<hkpEntity*>&, const hkArray<hkpPhantom*>&) const = 0;
};
}

hkpPhysicsSystem* hkpPhysicsSystem::clone() const throw()
{
    auto* copy = new hkpPhysicsSystem();
    copy->m_name.UpdateState_00cb0c30(&m_name);
    copy->m_userData = m_userData;
    copy->m_active = m_active;
    copy->m_rigidBodies.setSize(m_rigidBodies.GetLogicalSize());
    copy->m_phantoms.setSize(m_phantoms.GetLogicalSize());
    copy->m_constraints.setSize(m_constraints.GetLogicalSize());
    copy->m_actions.setSize(m_actions.GetLogicalSize());

    for (int i = 0; i < m_rigidBodies.GetLogicalSize(); ++i)
        copy->m_rigidBodies[i] = reinterpret_cast<BodyCloneSlots*>(m_rigidBodies[i])->cloneBody();
    for (int i = 0; i < m_phantoms.GetLogicalSize(); ++i)
        copy->m_phantoms[i] = reinterpret_cast<PhantomCloneSlots*>(m_phantoms[i])->clonePhantom();

    const auto remap = [&](hkpEntity* entity) {
        const int index = m_rigidBodies.indexOf(reinterpret_cast<hkpRigidBody*>(entity));
        return reinterpret_cast<hkpEntity*>(copy->m_rigidBodies[index]);
    };
    for (int i = 0; i < m_constraints.GetLogicalSize(); ++i) {
        auto* c = m_constraints[i];
        auto* a = remap(c->m_entities[0]);
        auto* b = c->isConstrainedToWorld() ? nullptr : remap(c->m_entities[1]);
        copy->m_constraints[i] = c->clone_00cf3fa0(a, b, 0);
    }

    for (int i = 0; i < m_actions.GetLogicalSize(); ++i) {
        auto* action = reinterpret_cast<ActionCloneSlots*>(m_actions[i]);
        if (!action) {
            copy->m_actions[i] = nullptr;
            continue;
        }
        hkArray<hkpEntity*> entities, clonedEntities;
        action->getEntities(entities);
        clonedEntities.setSize(entities.GetLogicalSize());
        for (int j = 0; j < entities.GetLogicalSize(); ++j)
            clonedEntities[j] = remap(entities[j]);
        hkArray<hkpPhantom*> phantoms, clonedPhantoms;
        action->getPhantoms(phantoms);
        clonedPhantoms.setSize(phantoms.GetLogicalSize());
        for (int j = 0; j < phantoms.GetLogicalSize(); ++j)
            clonedPhantoms[j] = copy->m_phantoms[m_phantoms.indexOf(phantoms[j])];
        copy->m_actions[i] = action->cloneAction(clonedEntities, clonedPhantoms);
    }
    return copy;
}
