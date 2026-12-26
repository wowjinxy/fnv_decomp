#pragma once

class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
hkClass* __fastcall InitializeClass(hkClass*, void*, char*, hkClass*, int, const void*, int,
                                    hkClassEnum*, int, hkClassMember*, int, void*, hkCustomAttributes*,
                                    unsigned, int);
extern hkClass g_01268748; // hkReferencedObject
extern hkClass g_012691c8; // hkBaseObject

const hkClass* __fastcall GetParent(const hkClass*);
int __fastcall GetDefaultValue(const hkClass*, void*, int, char**, const hkClassMember**);
int __fastcall GetObjectSize(const hkClass*);
int __fastcall GetDescribedVersion(const hkClass*);
