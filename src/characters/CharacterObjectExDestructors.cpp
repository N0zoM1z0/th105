#include "RosterObjectPools.hpp"

template <typename FighterType, typename ObjectType>
CharacterObjectEx<FighterType, ObjectType>::~CharacterObjectEx()
{
    if (parent_object != 0) {
        typename std::deque<ObjectType *>::iterator it =
            parent_object->child_objects.begin();
        for (; it != parent_object->child_objects.end(); ++it) {
            if (*it == static_cast<ObjectType *>(this)) {
                parent_object->child_objects.erase(it);
                break;
            }
        }
    }

    if (!child_objects.empty()) {
        for (typename std::deque<ObjectType *>::iterator it = child_objects.begin();
             it != child_objects.end(); ++it) {
            (*it)->parent_object = 0;
        }
    }
}

typedef char CharacterObjectEx_Reimu_size_must_be_0x388[
    sizeof(CharacterObjectEx<Reimu, ReimuObject>) == 0x388 ? 1 : -1];
typedef char ReimuObject_size_must_be_0x388[
    sizeof(ReimuObject) == 0x388 ? 1 : -1];
typedef char AliceObject_size_must_be_0x38c[
    sizeof(AliceObject) == 0x38c ? 1 : -1];

template CharacterObjectEx<Reimu, ReimuObject>::~CharacterObjectEx();
template CharacterObjectEx<Marisa, MarisaObject>::~CharacterObjectEx();
template CharacterObjectEx<Sakuya, SakuyaObject>::~CharacterObjectEx();
template CharacterObjectEx<Alice, AliceObject>::~CharacterObjectEx();
template CharacterObjectEx<Patchouli, PatchouliObject>::~CharacterObjectEx();
template CharacterObjectEx<Youmu, YoumuObject>::~CharacterObjectEx();
template CharacterObjectEx<Remilia, RemiliaObject>::~CharacterObjectEx();
template CharacterObjectEx<Yuyuko, YuyukoObject>::~CharacterObjectEx();
template CharacterObjectEx<Yukari, YukariObject>::~CharacterObjectEx();
template CharacterObjectEx<Suika, SuikaObject>::~CharacterObjectEx();
template CharacterObjectEx<Udonge, UdongeObject>::~CharacterObjectEx();
template CharacterObjectEx<Komachi, KomachiObject>::~CharacterObjectEx();
template CharacterObjectEx<Aya, AyaObject>::~CharacterObjectEx();
template CharacterObjectEx<Iku, IkuObject>::~CharacterObjectEx();
template CharacterObjectEx<Tenshi, TenshiObject>::~CharacterObjectEx();
