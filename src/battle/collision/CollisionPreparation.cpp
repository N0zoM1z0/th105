#include "battle/animation/AttackObject.hpp"

#include <math.h>
#include <vector>
#include <stddef.h>

namespace th105 {

float __cdecl lookup_orientation_sine(int angle);
float __cdecl lookup_orientation_cosine(int angle);

namespace {

// Flat view of the AttackObject fields used here. Accessing the composed
// owner directly changes the VC8 encoding in the mirrored descriptor path.
struct CollisionGeometryObject {
    unsigned char unaccessed_head[0xec];
    float position_x;
    float position_y;
    unsigned char unaccessed_before_facing[0x10];
    signed char facing;
    float center_x;
    float center_y;
    unsigned char unaccessed_before_rotation[0x1c];
    float rotation_z;
    unsigned char unaccessed_before_action[0x0c];
    short current_action;
    unsigned char unaccessed_before_frame[0x1a];
    CharacterFrameData *collision_frame;
    PatGroup *sequence_block;
    unsigned char unaccessed_before_health[0x14];
    short health;
    unsigned char unaccessed_before_result[0x0a];
    unsigned collision_result;
    signed char remaining_hits;
    unsigned char unaccessed_before_bounds[0x0f];
    AttackBounds *bounds;
    short prepared_health;
    unsigned prepared_collision_result;
    unsigned char prepared_remaining_hits;
    unsigned short unread_prepared_word;
    CharacterFrameData *prepared_frame;
    PatGroup *prepared_sequence;
    short prepared_action;
    signed char prepared_facing;
    signed char attack_box_count;
    signed char hurt_box_count;
    LocalAabb hurt_boxes[5];
    LocalAabb attack_boxes[5];
    ShapeWords attack_box_shapes[5];
    ShapeWords hurt_box_shapes[5];
    LocalAabb collision_box;
    ShapeWords *attack_box_shape_ptrs[5];
    ShapeWords *hurt_box_shape_ptrs[5];
    LocalAabb *collision_box_ptr;

    void transform_box_from_local_frame(LocalAabb *record, LocalAabb *out_box);
    void transform_box_from_local_frame_flipped_y(LocalAabb *record, LocalAabb *out_box);
    void build_oriented_box_and_descriptor(
        const LocalAabb *record, short angle, short pivot_x, short pivot_y,
        LocalAabb *out_box, ShapeWords *out_descriptor);
};

typedef char CollisionFrameGeometryLayout[
    offsetof(CharacterFrameData, state_flags) == 0x4c &&
    offsetof(CharacterFrameData, primary_collision_box) == 0x54 &&
    offsetof(CharacterFrameData, local_hurt_boxes) == 0x58 &&
    offsetof(CharacterFrameData, local_attack_boxes) == 0x68 &&
    offsetof(CharacterFrameData, attack_box_descriptors) == 0x78 ? 1 : -1];
typedef char CollisionBoundsGeometryLayout[
    offsetof(AttackBounds, box) == 0 &&
    offsetof(AttackBounds, angle) == 0x10 &&
    offsetof(AttackBounds, pivot_x) == 0x12 &&
    offsetof(AttackBounds, pivot_y) == 0x14 ? 1 : -1];
typedef char CollisionGeometryObject_size[
    sizeof(CollisionGeometryObject) == 0x330 ? 1 : -1];
typedef char CollisionGeometrySnapshotLayout[
    offsetof(CollisionGeometryObject, collision_frame) == offsetof(AttackObject, attack_state) &&
    offsetof(CollisionGeometryObject, prepared_health) == 0x198 &&
    offsetof(CollisionGeometryObject, prepared_collision_result) == 0x19c &&
    offsetof(CollisionGeometryObject, prepared_remaining_hits) == 0x1a0 &&
    offsetof(CollisionGeometryObject, unread_prepared_word) == 0x1a2 &&
    offsetof(CollisionGeometryObject, prepared_frame) == 0x1a4 &&
    offsetof(CollisionGeometryObject, prepared_sequence) == 0x1a8 &&
    offsetof(CollisionGeometryObject, prepared_action) == 0x1ac &&
    offsetof(CollisionGeometryObject, prepared_facing) == 0x1ae ? 1 : -1];
typedef char CollisionGeometryObject_group_a_shapes_offset[
    offsetof(CollisionGeometryObject, attack_box_shapes) == 0x254 ? 1 : -1];
typedef char CollisionGeometryObject_shape_pointers_offset[
    offsetof(CollisionGeometryObject, attack_box_shape_ptrs) == 0x304 ? 1 : -1];

} // namespace

namespace {

void CollisionGeometryObject::transform_box_from_local_frame(
    LocalAabb *record,
    LocalAabb *out_box)
{
    if (facing == 1) {
        out_box->left =
            static_cast<int>(static_cast<float>(ceil(position_x))) + record->left;
        out_box->right =
            static_cast<int>(static_cast<float>(ceil(position_x))) + record->right;
    } else {
        out_box->left =
            static_cast<int>(static_cast<float>(ceil(position_x))) - record->right;
        out_box->right =
            static_cast<int>(static_cast<float>(ceil(position_x))) - record->left;
    }
    out_box->top =
        record->top - static_cast<int>(static_cast<float>(ceil(position_y)));
    out_box->bottom =
        record->bottom - static_cast<int>(static_cast<float>(ceil(position_y)));
}

// For a reversed facing, this variant also swaps the Y endpoints; it does
// not normalize the result to a conventional min/max AABB.
void CollisionGeometryObject::transform_box_from_local_frame_flipped_y(
    LocalAabb *record,
    LocalAabb *out_box)
{
    if (facing == 1) {
        out_box->left =
            static_cast<int>(static_cast<float>(ceil(position_x))) + record->left;
        out_box->right =
            static_cast<int>(static_cast<float>(ceil(position_x))) + record->right;
        out_box->top =
            record->top - static_cast<int>(static_cast<float>(ceil(position_y)));
        out_box->bottom =
            record->bottom - static_cast<int>(static_cast<float>(ceil(position_y)));
        return;
    }

    out_box->left =
        static_cast<int>(static_cast<float>(ceil(position_x))) - record->right;
    out_box->right =
        static_cast<int>(static_cast<float>(ceil(position_x))) - record->left;
    out_box->top =
        record->bottom - static_cast<int>(static_cast<float>(ceil(position_y)));
    out_box->bottom =
        record->top - static_cast<int>(static_cast<float>(ceil(position_y)));
}

void CollisionGeometryObject::build_oriented_box_and_descriptor(
    const LocalAabb *record,
    short angle,
    short pivot_x,
    short pivot_y,
    LocalAabb *out_box,
    ShapeWords *out_descriptor)
{
    float cosine = lookup_orientation_cosine(angle);
    float sine = lookup_orientation_sine(angle);

    if (sine >= 0.0f) {
        if (cosine >= 0.0f) {
            out_box->left =
                static_cast<int>((record->left - pivot_x) * cosine) -
                static_cast<int>((record->bottom - pivot_y) * sine) + pivot_x;
            out_box->top =
                static_cast<int>((record->left - pivot_x) * sine) +
                static_cast<int>((record->bottom - pivot_y) * cosine) + pivot_y;
            out_box->right =
                static_cast<int>((record->right - pivot_x) * cosine) -
                static_cast<int>((record->top - pivot_y) * sine) + pivot_x;
            out_box->bottom =
                static_cast<int>((record->right - pivot_x) * sine) +
                static_cast<int>((record->top - pivot_y) * cosine) + pivot_y;
            out_descriptor->x0 =
                static_cast<int>((record->bottom - record->top) * sine);
            out_descriptor->y0 =
                -static_cast<int>((record->bottom - record->top) * cosine);
            out_descriptor->x1 =
                static_cast<int>((record->right - record->left) * cosine);
            out_descriptor->y1 =
                static_cast<int>((record->right - record->left) * sine);
        } else {
            out_box->left =
                static_cast<int>((record->right - pivot_x) * cosine) -
                static_cast<int>((record->bottom - pivot_y) * sine) + pivot_x;
            out_box->top =
                static_cast<int>((record->right - pivot_x) * sine) +
                static_cast<int>((record->bottom - pivot_y) * cosine) + pivot_y;
            out_box->right =
                static_cast<int>((record->left - pivot_x) * cosine) -
                static_cast<int>((record->top - pivot_y) * sine) + pivot_x;
            out_box->bottom =
                static_cast<int>((record->left - pivot_x) * sine) +
                static_cast<int>((record->top - pivot_y) * cosine) + pivot_y;
            out_descriptor->x0 =
                -static_cast<int>((record->right - record->left) * cosine);
            out_descriptor->y0 =
                -static_cast<int>((record->right - record->left) * sine);
            out_descriptor->x1 =
                static_cast<int>((record->bottom - record->top) * sine);
            out_descriptor->y1 =
                -static_cast<int>((record->bottom - record->top) * cosine);
        }
    } else {
        if (cosine >= 0.0f) {
            out_box->left =
                static_cast<int>((record->left - pivot_x) * cosine) -
                static_cast<int>((record->top - pivot_y) * sine) + pivot_x;
            out_box->top =
                static_cast<int>((record->left - pivot_x) * sine) +
                static_cast<int>((record->top - pivot_y) * cosine) + pivot_y;
            out_box->right =
                static_cast<int>((record->right - pivot_x) * cosine) -
                static_cast<int>((record->bottom - pivot_y) * sine) + pivot_x;
            out_box->bottom =
                static_cast<int>((record->right - pivot_x) * sine) +
                static_cast<int>((record->bottom - pivot_y) * cosine) + pivot_y;
            out_descriptor->x0 =
                static_cast<int>((record->right - record->left) * cosine);
            out_descriptor->y0 =
                static_cast<int>((record->right - record->left) * sine);
            out_descriptor->x1 =
                -static_cast<int>((record->bottom - record->top) * sine);
            out_descriptor->y1 =
                static_cast<int>((record->bottom - record->top) * cosine);
        } else {
            out_box->left =
                static_cast<int>((record->right - pivot_x) * cosine) -
                static_cast<int>((record->top - pivot_y) * sine) + pivot_x;
            out_box->top =
                static_cast<int>((record->right - pivot_x) * sine) +
                static_cast<int>((record->top - pivot_y) * cosine) + pivot_y;
            out_box->right =
                static_cast<int>((record->left - pivot_x) * cosine) -
                static_cast<int>((record->bottom - pivot_y) * sine) + pivot_x;
            out_box->bottom =
                static_cast<int>((record->left - pivot_x) * sine) +
                static_cast<int>((record->bottom - pivot_y) * cosine) + pivot_y;
            out_descriptor->x0 =
                -static_cast<int>((record->bottom - record->top) * sine);
            out_descriptor->y0 =
                static_cast<int>((record->bottom - record->top) * cosine);
            out_descriptor->x1 =
                -static_cast<int>((record->right - record->left) * cosine);
            out_descriptor->y1 =
                -static_cast<int>((record->right - record->left) * sine);
        }
    }
}

} // namespace

void __fastcall prepare_collision_geometry_from_frame(::AttackObject *object)
{
    CollisionGeometryObject *self = reinterpret_cast<CollisionGeometryObject *>(object);
    // Capture the inputs before collision resolution can change them.
    self->prepared_health = self->health;
    self->prepared_collision_result = self->collision_result;
    self->prepared_remaining_hits = self->remaining_hits;
    self->unread_prepared_word = 0;
    self->prepared_action = self->current_action;
    self->prepared_facing = self->facing;
    self->prepared_sequence = self->sequence_block;

    // Frame changes refresh the PAT box counts and shape slots. Positions,
    // edges, and any script-attached box are transformed on every call.
    if (self->prepared_frame != self->collision_frame) {
        self->prepared_frame = self->collision_frame;
        self->attack_box_count =
            static_cast<signed char>(self->collision_frame->local_attack_boxes.size());
        self->hurt_box_count =
            static_cast<signed char>(self->collision_frame->local_hurt_boxes.size());

        for (int i = 0; i < self->attack_box_count; ++i) {
            if (self->collision_frame->attack_box_descriptors[i] == 0 &&
                (self->collision_frame->state_flags & PatRotateLocalAttackBoxes) == 0) {
                self->attack_box_shape_ptrs[i] = 0;
            } else {
                self->attack_box_shape_ptrs[i] =
                    &self->attack_box_shapes[i];
            }
        }
        for (int i = 0; i < self->hurt_box_count; ++i) {
            if ((self->collision_frame->state_flags & PatRotateLocalHurtBoxes) != 0) {
                self->hurt_box_shape_ptrs[i] =
                    &self->hurt_box_shapes[i];
            } else {
                self->hurt_box_shape_ptrs[i] = 0;
            }
        }
    }

    LocalAabb local_box;
    ShapeWords local_shape;
    int index;
    for (index = 0;
         index < static_cast<int>(self->collision_frame->local_attack_boxes.size());
         ++index) {
        if (self->collision_frame->attack_box_descriptors[index] != 0) {
            self->transform_box_from_local_frame_flipped_y(
                &self->collision_frame->local_attack_boxes.at(index),
                &self->attack_boxes[index]);
            if (self->facing > 0) {
                *self->attack_box_shape_ptrs[index] =
                    *self->collision_frame->attack_box_descriptors[index];
            } else {
                self->attack_box_shape_ptrs[index]->x0 =
                    self->collision_frame->attack_box_descriptors[index]->x1;
                self->attack_box_shape_ptrs[index]->y0 =
                    -self->collision_frame->attack_box_descriptors[index]->y1;
                self->attack_box_shape_ptrs[index]->x1 =
                    self->collision_frame->attack_box_descriptors[index]->x0;
                self->attack_box_shape_ptrs[index]->y1 =
                    -self->collision_frame->attack_box_descriptors[index]->y0;
            }
        } else if ((self->collision_frame->state_flags & PatRotateLocalAttackBoxes) != 0) {
            self->build_oriented_box_and_descriptor(
                &self->collision_frame->local_attack_boxes.at(index),
                static_cast<short>(self->rotation_z),
                static_cast<short>(self->center_x),
                -static_cast<short>(self->center_y),
                &local_box,
                &local_shape);
            self->transform_box_from_local_frame_flipped_y(
                &local_box,
                &self->attack_boxes[index]);
            if (self->facing > 0) {
                *self->attack_box_shape_ptrs[index] = local_shape;
            } else {
                self->attack_box_shape_ptrs[index]->x0 = local_shape.x1;
                self->attack_box_shape_ptrs[index]->y0 = -local_shape.y1;
                self->attack_box_shape_ptrs[index]->x1 = local_shape.x0;
                self->attack_box_shape_ptrs[index]->y1 = -local_shape.y0;
            }
        } else {
            self->transform_box_from_local_frame(
                &self->collision_frame->local_attack_boxes.at(index),
                &self->attack_boxes[index]);
        }
    }

    if ((self->collision_frame->state_flags & PatRotateLocalHurtBoxes) != 0) {
        for (index = 0;
             index < static_cast<int>(self->collision_frame->local_hurt_boxes.size());
             ++index) {
            self->build_oriented_box_and_descriptor(
                &self->collision_frame->local_hurt_boxes.at(index),
                static_cast<short>(self->rotation_z),
                static_cast<short>(self->center_x),
                -static_cast<short>(self->center_y),
                &local_box,
                &local_shape);
            self->transform_box_from_local_frame_flipped_y(
                &local_box,
                &self->hurt_boxes[index]);
            if (self->facing > 0) {
                *self->hurt_box_shape_ptrs[index] = local_shape;
            } else {
                self->hurt_box_shape_ptrs[index]->x0 =
                    local_shape.x1;
                self->hurt_box_shape_ptrs[index]->y0 =
                    -local_shape.y1;
                self->hurt_box_shape_ptrs[index]->x1 =
                    local_shape.x0;
                self->hurt_box_shape_ptrs[index]->y1 =
                    -local_shape.y0;
            }
        }
    } else {
        for (index = 0;
             index < static_cast<int>(self->collision_frame->local_hurt_boxes.size());
             ++index) {
            self->transform_box_from_local_frame(
                &self->collision_frame->local_hurt_boxes.at(index),
                &self->hurt_boxes[index]);
        }
    }

    if (self->bounds != 0) {
        signed char a_count = static_cast<signed char>(
            self->collision_frame->local_attack_boxes.size());
        self->attack_box_count = static_cast<signed char>(a_count + 1);
        if (self->bounds->angle != 0) {
            self->attack_box_shape_ptrs[a_count] =
                &self->attack_box_shapes[a_count];
            self->build_oriented_box_and_descriptor(
                &self->bounds->box,
                self->bounds->angle,
                self->bounds->pivot_x,
                self->bounds->pivot_y,
                &local_box,
                &local_shape);
            self->transform_box_from_local_frame_flipped_y(
                &local_box,
                &self->attack_boxes[a_count]);
            if (self->facing > 0) {
                *self->attack_box_shape_ptrs[a_count] = local_shape;
            } else {
                self->attack_box_shape_ptrs[a_count]->x0 = local_shape.x1;
                self->attack_box_shape_ptrs[a_count]->y0 = -local_shape.y1;
                self->attack_box_shape_ptrs[a_count]->x1 = local_shape.x0;
                self->attack_box_shape_ptrs[a_count]->y1 = -local_shape.y0;
            }
        } else {
            self->attack_box_shape_ptrs[a_count] = 0;
            self->transform_box_from_local_frame(
                &self->bounds->box,
                &self->attack_boxes[a_count]);
        }
        if ((self->collision_frame->state_flags & PatCopyAttackBoxesToHurtBoxes) != 0) {
            int b_count = static_cast<int>(self->collision_frame->local_hurt_boxes.size());
            self->hurt_box_count = static_cast<signed char>(a_count + 1);
            self->hurt_boxes[b_count] = self->attack_boxes[a_count];
            self->hurt_box_shape_ptrs[b_count] =
                self->attack_box_shape_ptrs[a_count];
        }
    }

    if (self->collision_frame->primary_collision_box != 0) {
        self->collision_box_ptr = &self->collision_box;
        self->transform_box_from_local_frame(
            self->collision_frame->primary_collision_box,
            self->collision_box_ptr);
    } else {
        self->collision_box_ptr = 0;
    }
}

} // namespace th105
