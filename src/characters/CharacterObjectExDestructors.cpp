#include "RosterObjectPools.hpp"

template <typename FighterType, typename ObjectType>
CharacterObjectEx<FighterType, ObjectType>::~CharacterObjectEx()
{
    if (parent_34c != 0) {
        typename std::deque<ObjectType *>::iterator it =
            parent_34c->child_refs_350.begin();
        for (; it != parent_34c->child_refs_350.end(); ++it) {
            if (*it == static_cast<ObjectType *>(this)) {
                parent_34c->child_refs_350.erase(it);
                break;
            }
        }
    }

    if (!child_refs_350.empty()) {
        for (typename std::deque<ObjectType *>::iterator it = child_refs_350.begin();
             it != child_refs_350.end(); ++it) {
            (*it)->parent_34c = 0;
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
