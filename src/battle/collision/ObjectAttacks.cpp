#include "Collision.hpp"

namespace th105 {

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace {

unsigned frame_flags_50(const CollisionObject *object)
{
    return object->prepared_frame->flags_50;
}

} // namespace

void CBattleManagerBase::resolve_attacks_on_objects()
{
    Character **fighter = fighters;
    struct CheckedEndIterator {
        CollisionList *owner;
        CollisionListNode *node;
    };
    struct EndIteratorLocals {
        CheckedEndIterator source;
        CheckedEndIterator other;
        CheckedEndIterator same;
    } ends;
    int fighter_count = 2;

    do {
        const int source_slot =
            static_cast<int>((*fighter)->player_index);
        CollisionList *source_begin_list = &object_attackers[source_slot];
        CollisionList *source_end_list = &object_attackers[source_slot];
        CollisionListNode *source_it = source_begin_list->sentinel->next;
        ends.source.owner = source_end_list;
        ends.source.node = source_end_list->sentinel;

        for (;;) {
            if (source_begin_list != ends.source.owner) {
                _invalid_parameter_noinfo();
            }
            if (source_it == ends.source.node) {
                break;
            }
            if (source_it == source_begin_list->sentinel) {
                _invalid_parameter_noinfo();
            }

            if (static_cast<CollisionObject *>(
                    source_it->payload)->collision_result == 0) {
                if (source_it == source_begin_list->sentinel) {
                    _invalid_parameter_noinfo();
                }
                if (static_cast<CollisionObject *>(
                        source_it->payload)->remaining_hits != 0) {
                    Character *other_fighter = (*fighter)->attack_state.opponent;
                    const int other_slot =
                        static_cast<int>(other_fighter->player_index);
                    CollisionList *other_begin_list = &hittable_objects[other_slot];
                    CollisionList *other_end_list = &hittable_objects[other_slot];
                    CollisionListNode *other_it =
                        other_begin_list->sentinel->next;
                    ends.other.owner = other_end_list;
                    ends.other.node = other_end_list->sentinel;

                    for (;;) {
                        if (other_begin_list != ends.other.owner) {
                            _invalid_parameter_noinfo();
                        }
                        if (other_it == ends.other.node) {
                            break;
                        }
                        if (other_it == other_begin_list->sentinel) {
                            _invalid_parameter_noinfo();
                        }
                        if (source_it == source_begin_list->sentinel) {
                            _invalid_parameter_noinfo();
                        }
                        if (!try_group_b_pair_response(
                                static_cast<CollisionObject *>(
                                    source_it->payload),
                                static_cast<CollisionObject *>(
                                    other_it->payload))) {
                            if (other_it == other_begin_list->sentinel) {
                                _invalid_parameter_noinfo();
                            }
                            if (source_it == source_begin_list->sentinel) {
                                _invalid_parameter_noinfo();
                            }
                            try_group_a_vs_group_b_interaction(
                                static_cast<CollisionObject *>(
                                    source_it->payload),
                                static_cast<CollisionObject *>(
                                    other_it->payload));
                        }
                        if (other_it == other_begin_list->sentinel) {
                            _invalid_parameter_noinfo();
                        }
                        other_it = other_it->next;
                    }

                    if (source_it == source_begin_list->sentinel) {
                        _invalid_parameter_noinfo();
                    }
                    if ((frame_flags_50(static_cast<CollisionObject *>(
                            source_it->payload)) & 0x100000) != 0) {
                        CollisionList *same_begin_list = &hittable_objects[source_slot];
                        CollisionList *same_end_list = &hittable_objects[source_slot];
                        CollisionListNode *same_it =
                            same_begin_list->sentinel->next;
                        ends.same.owner = same_end_list;
                        ends.same.node = same_end_list->sentinel;

                        for (;;) {
                            if (same_begin_list != ends.same.owner) {
                                _invalid_parameter_noinfo();
                            }
                            if (same_it == ends.same.node) {
                                break;
                            }
                            if (source_it == source_begin_list->sentinel) {
                                _invalid_parameter_noinfo();
                            }
                            if (same_it == same_begin_list->sentinel) {
                                _invalid_parameter_noinfo();
                            }
                            if (source_it->payload != same_it->payload) {
                                if (same_it == same_begin_list->sentinel) {
                                    _invalid_parameter_noinfo();
                                }
                                if (source_it == source_begin_list->sentinel) {
                                    _invalid_parameter_noinfo();
                                }
                                if (!try_group_b_pair_response(
                                        static_cast<CollisionObject *>(
                                            source_it->payload),
                                        static_cast<CollisionObject *>(
                                            same_it->payload))) {
                                    if (same_it == same_begin_list->sentinel) {
                                        _invalid_parameter_noinfo();
                                    }
                                    if (source_it ==
                                        source_begin_list->sentinel) {
                                        _invalid_parameter_noinfo();
                                    }
                                    try_group_a_vs_group_b_interaction(
                                        static_cast<CollisionObject *>(
                                            source_it->payload),
                                        static_cast<CollisionObject *>(
                                            same_it->payload));
                                }
                            }
                            if (same_it == same_begin_list->sentinel) {
                                _invalid_parameter_noinfo();
                            }
                            same_it = same_it->next;
                        }
                    }
                }
            }

            if (source_it == source_begin_list->sentinel) {
                _invalid_parameter_noinfo();
            }
            source_it = source_it->next;
        }
        ++fighter;
    } while (--fighter_count != 0);
}

} // namespace th105
