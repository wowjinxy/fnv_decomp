void __cdecl ShadowSceneNode_RemoveLightsFromGeom(void* object);

// @fnv 0x00b5b150
void ShadowSceneNode::RemoveObjectLightsRecursive(NiNode* node)
{
    // The span at +A6 includes gaps. Reload the child array and span
    // after each visit, and borrow the entries without taking a reference.
    for (unsigned i = 0; i < node->m_kChildren.m_usSize; ++i) {
        auto* child = node->m_kChildren.m_pBase[i].m_pObject;
        if (!child)
            continue;
        if (child->IsTriBasedGeometry()) // +1C, not the generic geometry slot
            ShadowSceneNode_RemoveLightsFromGeom(child);
        else if (auto* sub = child->IsSceneNode())
            RemoveObjectLightsRecursive(sub);
    }
}

// @fnv 0x00b5b1c0
void ShadowSceneNode::RemoveObjectLights(NiAVObject* object)
{
    if (object)
        if (auto* root = object->IsSceneNode())
            RemoveObjectLightsRecursive(root);
}
