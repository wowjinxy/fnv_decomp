namespace FnvPhysics {
void attach(hkpWorld*, hkpWorldPostSimulationListener*);
void detach(hkpWorld*, hkpWorldPostSimulationListener*);
}

// DE2950 / DE2980: context listener at +20h, post-simulation at +28h.
void hkpContactPointViewer::WorldAddedCallback(hkpWorld* world) {
    FnvPhysics::attach(world, this);
}
void hkpContactPointViewer::WorldRemovedCallback(hkpWorld* world) {
    FnvPhysics::detach(world, this);
}
