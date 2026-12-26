#pragma once
class hkpWorld;

namespace FnvWorld {
void addEntityListener(hkpWorld*, void*);
void addPhantomListener(hkpWorld*, void*);
void addConstraintListener(hkpWorld*, void*);
void addActionListener(hkpWorld*, void*);
void removeEntityListener(hkpWorld*, void*);
void removePhantomListener(hkpWorld*, void*);
void removeConstraintListener(hkpWorld*, void*);
void removeActionListener(hkpWorld*, void*);
void removeWorldDeletionListener(hkpWorld*, void*);
}
