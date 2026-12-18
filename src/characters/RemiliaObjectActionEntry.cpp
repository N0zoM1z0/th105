#include "characters/RemiliaObjectActionEntry.hpp"

namespace th105 {

__forceinline static float random_float(int limit) {
    return static_cast<float>(static_cast<unsigned>(selector_random_roll(limit)));
}

void RemiliaObjectEntryView::initialize_action_entry() {
    velocity_x = 0.0f;
    velocity_y = 0.0f;
    field_370 = 0.0f;
    field_374 = 0.0f;
    field_378 = 0.0f;
    field_37c = 0.0f;
    word_384 = 0;
    field_380 = 0.0f;
    word_386 = 0;
    remaining_hits = 0;
    word_364 = 0;
    word_366 = 0;
    word_368 = 0;
    word_36a = 0;
    word_36c = 0;
    switch (current_action) {
    case 800:
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0) {
            remaining_hits = 1;
            sprite_state.set_components(spawn_params[0], spawn_params[1]);
            rotation_z = spawn_params[0];
            float payload[3];
            payload[0] = spawn_params[0];
            payload[1] = 0.0f;
            payload[2] = 1.0f;
            spawn_parented(800, position_x, position_y, facing, -1,
                           reinterpret_cast<const unsigned *>(payload), 3);
        }
        if (sequence_index == 1)
            rotation_z = spawn_params[0];
        if (sequence_index == 2 || sequence_index == 3) {
            rotation_z = random_float(360);
            scale_y = scale_x = random_float(10) * 0.05f + 1.0f;
            sprite_state.set_components(spawn_params[0], spawn_params[1]);
        }
        return;
    case 801:
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0) {
            remaining_hits = 10;
            sprite_state.set_components(spawn_params[0], spawn_params[1]);
            rotation_z = spawn_params[0];
        }
        return;
    case 803:
        remaining_hits = 1;
        select_sequence(static_cast<int>(spawn_params[2]));
        return;
    case 810:
        skill_index = 0;
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0) {
            rotation_z = random_float(360);
            scale_y = scale_x = random_float(10) * 0.05f + 1.0f;
        }
        return;
    case 811:
        select_sequence(static_cast<int>(spawn_params[2]));
        return;
    case 815:
        remaining_hits = 1;
        rotation_z = spawn_params[0];
        skill_index = 1;
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0) {
            rotation_y = 70.0f;
            field_370 = 1.0f;
            field_374 = random_float(360) - 180.0f;
            field_37c = (field_374 < 0.0f) * 2;
            field_380 = 10.0f;
        }
        if (sequence_index == 1) {
            replace_secondary(991, 10.0f, 20, 1, 2);
            remaining_hits = 2;
            sprite_state.set_components(spawn_params[0], spawn_params[1]);
            rotation_z = spawn_params[0];
        }
        if (sequence_index == 2) {
            rotation_y = 70.0f;
            field_370 = 0.15f;
        }
        if (sequence_index == 3) {
            rotation_y = 70.0f;
            field_370 = 0.2f;
            field_374 = 12.0f;
        }
        return;
    case 816:
        remaining_hits = 1;
        rotation_z = spawn_params[0];
        skill_index = 5;
        select_sequence(static_cast<int>(spawn_params[2]));
        return;
    case 817:
        remaining_hits = 1;
        rotation_z = spawn_params[0];
        skill_index = 9;
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0)
            sprite_state.set_components(spawn_params[0], spawn_params[1]);
        return;
    case 820:
        select_sequence(static_cast<int>(spawn_params[2]));
        return;
    case 821:
        skill_index = 6;
        rotation_z = spawn_params[0];
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0)
            remaining_hits = 4;
        if (sequence_index == 3)
            remaining_hits = 4;
        if (sequence_index == 4)
            remaining_hits = 4;
        return;
    case 825:
        skill_index = 3;
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0) {
            center_x = 0.0f;
            center_y = 80.0f;
            rotation_z = spawn_params[0];
        }
        return;
    case 826:
        skill_index = 7;
        select_sequence(static_cast<int>(spawn_params[2]));
        switch (sequence_index) {
        case 0:
            rotation_z = random_float(360);
            rotation_x = 85 * facing;
            return;
        case 1:
            rotation_z = random_float(360);
            field_374 = random_float(20) * 0.1f - 1.0f;
            return;
        case 3:
            rotation_z = random_float(360);
            rotation_x = static_cast<float>(static_cast<unsigned>(selector_random_roll(20) + 50)) * facing;
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                rotation_y = 180.0f;
            scale_y = scale_x = random_float(40) * 0.01f + 0.8f;
            return;
        case 4:
        case 6:
            remaining_hits = 1;
            return;
        case 5:
            scale_x = static_cast<float>(random_float(200) * 0.01f) + 1.0f;
            scale_y = static_cast<float>(random_float(100) * 0.01f) + 1.0f;
            return;
        case 7:
            scale_x = static_cast<float>(random_float(200) * 0.01f) + 1.0f;
            scale_y = static_cast<float>(random_float(100) * 0.01f) + 1.0f;
            return;
        }
        return;
    case 848:
        rotation_z = spawn_params[0];
        select_sequence(static_cast<int>(spawn_params[2]));
        return;
    case 850:
        word_344 = 1;
        remaining_hits = 1;
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        return;
    case 851:
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0 || sequence_index == 1)
            word_344 = 1;
        if (sequence_index == 2 || sequence_index == 3) {
            double const angle = spawn_params[0];
            remaining_hits = 1;
            rotation_z = static_cast<float>(angle);
        }
        if (sequence_index == 4)
            field_370 = 0.25f;
        return;
    case 852:
        word_344 = 1;
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0 || sequence_index == 1) {
            rotation_z = random_float(360);
            rotation_y = 45.0f;
            rotation_x = -45 * facing;
            field_370 = 0.3f;
            field_374 = 12.0f;
        }
        return;
    case 853:
        word_344 = 1;
        remaining_hits = 1;
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 4)
            field_370 = 1.0f;
        if (sequence_index == 6) {
            scale_x = static_cast<float>(random_float(100) * 0.01f) + 0.25f;
            replace_auxiliary(990);
            aux_sprite->scale_x_f8 = 10.0f;
            aux_sprite->scale_y_fc = 10.0f;
            aux_sprite->x_e8 = position_x;
            aux_sprite->y_ec = position_y;
            aux_sprite->facing = facing;
            velocity_y = 30.0f;
        }
        return;
    case 854:
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0 || sequence_index == 1)
            word_344 = 1;
        if (sequence_index == 2) {
            rotation_z = spawn_params[0];
            remaining_hits = 5;
            float payload[3];
            payload[0] = spawn_params[0];
            payload[1] = 0.0f;
            payload[2] = 6.0f;
            spawn_parented(854, position_x, position_y, facing, 1,
                           reinterpret_cast<const unsigned *>(payload), 3);
        }
        if (sequence_index == 3)
            rotation_z = spawn_params[0];
        if (sequence_index == 4)
            field_370 = 0.25f;
        if (sequence_index == 5) {
            rotation_y = 70.0f;
            field_370 = 0.4f;
            field_374 = 12.0f;
        }
        if (sequence_index == 6)
            rotation_z = spawn_params[0];
        if (sequence_index == 7)
            field_370 = 0.4f;
        return;
    case 855:
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0 || sequence_index == 1) {
            rotation_z = random_float(360);
            rotation_y = 60.0f;
            rotation_x = -50 * facing;
            field_370 = 0.6f;
            field_374 = 12.0f;
        }
        if (sequence_index == 2) {
            rotation_z = -120.0f;
            field_370 = 1.0f;
        }
        return;
    case 856:
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0 || sequence_index == 1) {
            rotation_z = random_float(360);
            rotation_y = 60.0f;
            rotation_x = 50 * facing;
            field_370 = 0.6f;
            field_374 = 12.0f;
        }
        if (sequence_index == 2) {
            rotation_z = -60.0f;
            field_370 = 1.0f;
        }
        return;
    case 857:
        remaining_hits = 1;
        rotation_z = spawn_params[0];
        select_sequence(static_cast<int>(spawn_params[2]));
        return;
    case 900:
        remaining_hits = 1;
        rotation_z = spawn_params[0];
        select_sequence(static_cast<int>(spawn_params[2]));
        return;
    case 901:
        select_sequence(static_cast<int>(spawn_params[2]));
        switch (sequence_index) {
        case 0:
            rotation_z = random_float(360);
            rotation_x = 85 * facing;
            return;
        case 1:
            rotation_z = random_float(360);
            field_374 = random_float(20) * 0.1f - 1.0f;
            return;
        case 2:
            rotation_z = spawn_params[0];
            return;
        case 3:
            rotation_z = random_float(360);
            rotation_x = static_cast<float>(static_cast<unsigned>(selector_random_roll(20) + 50)) * facing;
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                rotation_y = 180.0f;
            scale_y = scale_x = random_float(40) * 0.01f + 0.8f;
            return;
        case 4:
            remaining_hits = 1;
            return;
        case 5:
            scale_x = static_cast<float>(random_float(200) * 0.01f) + 1.0f;
            scale_y = static_cast<float>(random_float(100) * 0.01f) + 1.0f;
            return;
        case 6:
            scale_y = scale_x = 3.0f;
            color_alpha = 0;
            rotation_x = 85.0f;
            return;
        case 7:
            remaining_hits = 1;
            sprite_state.set_components(spawn_params[0], spawn_params[1]);
            return;
        case 8:
            rotation_z = spawn_params[0];
            return;
        case 9:
            rotation_z = spawn_params[0];
            return;
        case 10:
            rotation_z = random_float(360);
            rotation_y = static_cast<float>(static_cast<unsigned>(selector_random_roll(20) + 50));
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                rotation_x = 180.0f;
            scale_y = scale_x = random_float(40) * 0.01f + 0.8f;
            return;
        }
        return;
    case 902:
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0 || sequence_index == 5) {
            remaining_hits = 1;
            rotation_z = spawn_params[0];
            sprite_state.set_components(spawn_params[0], spawn_params[1]);
        }
        if (sequence_index == 1) {
            color_alpha = 0;
            remaining_hits = 0;
            rotation_z = spawn_params[0];
            sprite_state.set_components(spawn_params[0], spawn_params[1]);
        }
        if (sequence_index == 2) {
            field_370 = 1.0f;
            rotation_z = random_float(360);
            rotation_x = random_float(140) - 70.0f;
            rotation_y = random_float(140) - 70.0f;
        }
        if (sequence_index == 3)
            scale_y = scale_x = random_float(10) * 0.1f + 0.5f;
        return;
    case 903:
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0)
            rotation_z = spawn_params[0];
        if (sequence_index == 1)
            remaining_hits = 1;
        if (sequence_index == 2)
            scale_y = scale_x = random_float(10) * 0.1f + 0.5f;
        if (sequence_index == 3) {
            remaining_hits = 1;
            rotation_z = spawn_params[0];
            sprite_state.set_components(spawn_params[0], spawn_params[1]);
        }
        if (sequence_index == 5)
            scale_y = scale_x = random_float(15) * 0.1f + 0.25f;
        if (sequence_index == 6) {
            field_370 = 1.0f;
            rotation_z = random_float(360);
            rotation_x = random_float(140) - 70.0f;
            rotation_y = random_float(140) - 70.0f;
        }
        if (sequence_index == 7) {
            field_370 = 1.0f;
            color_alpha = 0;
        }
        return;
    case 980:
        continue_action_980();
        return;
    case 998:
        return;
    }
}

} // namespace th105
