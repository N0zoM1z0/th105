#include "WeatherEffectState.hpp"
namespace th105 {
extern unsigned char g_battle_stage;
extern int g_event_runtime_state;
int __cdecl selector_random_roll(int);
float __cdecl lookup_orientation_sine(int);
float __cdecl lookup_orientation_cosine(int);
float __cdecl lookup_orientation_cosine_quantized_abs(float);
float __cdecl lookup_orientation_sine_quantized_abs(float);
struct WeatherMotionView { void set_components(float, float); };
struct WeatherEffectUpdateView : WeatherEffectState {
    void update_663b70();
    unsigned char advance_frame_and_dispatch();
    void set_sprite_uv_size(float, float);
};
void WeatherEffectUpdateView::update_663b70()
{
    short category = 0;
    switch (static_cast<signed char>(g_battle_stage)) {
    case 4: case 6: case 14: case 16: category = 1; break;
    case 5: category = 2; break;
    case 0: category = 0; break;
    case 1: category = 0; break;
    case 2: category = 0; break;
    case 3: category = 0; break;
    case 10: category = 0; break;
    case 11: category = 0; break;
    case 12: category = 0; break;
    case 13: category = 0; break;
    case 15: category = 0; break;
    case 17: category = 0; break;
    case 18: category = 0; break;
    }
    switch (current_action) {
    case 1: {
        if (g_event_runtime_state != 0 || category) retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 20) { --state_158; return; }
        color_alpha -= 20;
        } else color_alpha = static_cast<unsigned char>(lookup_orientation_sine(sequence_time) * 255.0);
        if (advance_frame_and_dispatch()) --state_158;
        position_x = static_cast<float>(position_x - 1.0);
        if (sequence_time >= 180) --state_158;
        return;
    }
    case 2: {
        if (g_event_runtime_state != 0 || category) retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 20) { --state_158; return; }
        color_alpha -= 20;
        } else color_alpha = static_cast<unsigned char>(lookup_orientation_sine(sequence_time) * 255.0);
        if (advance_frame_and_dispatch()) --state_158;
        position_x = static_cast<float>(position_x + 1.0);
        if (sequence_time >= 180) --state_158;
        return;
    }
    case 3: {
        if (g_event_runtime_state != 0 || category) retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 20) { --state_158; return; }
        color_alpha -= 20;
        } else color_alpha = static_cast<unsigned char>(lookup_orientation_sine(sequence_time) * 255.0);
        if (advance_frame_and_dispatch()) --state_158;
        position_x = static_cast<float>(position_x - 1.0);
        if (sequence_time >= 180) --state_158;
        return;
    }
    case 4: {
        if (g_event_runtime_state != 0 || category) retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha >= 20) color_alpha -= 20; else { --state_158; return; }
        } else color_alpha = static_cast<unsigned char>(lookup_orientation_sine(sequence_time) * 255.0);
        position_x = static_cast<float>(position_x + 1.0);
        if (advance_frame_and_dispatch()) --state_158;
        if (sequence_time >= 180) --state_158;
        return;
    }
    case 5: {
        if (g_event_runtime_state != 0 || category) retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 20) { --state_158; return; }
        color_alpha -= 20;
        } else if (color_alpha <= 235) color_alpha += 20;
        else color_alpha = 255;
        return;
    }
    case 11: {
        if (g_event_runtime_state != 1 || category) retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 20) { --state_158; return; }
        color_alpha -= 20;
        }
        if (advance_frame_and_dispatch()) --state_158;
        position_y = static_cast<float>(lookup_orientation_sine(-100) * 6.0 + position_y);
        const double cos_dir = lookup_orientation_cosine(-100);
        const double drift_x = cos_dir * 6.0;
        const double next_x = drift_x + position_x;
        position_x = static_cast<float>(next_x);
        if (sequence_time <= 60) {
            if (color_alpha < 250) color_alpha += 5;
            else color_alpha = 255;
        }
        if (sequence_time >= 180 || position_y < 480.0) {
            if (color_alpha <= 10) --state_158;
            else color_alpha -= 10;
        }
        return;
    }
    case 41: {
        if (g_event_runtime_state != 4 || category) retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 20) { --state_158; return; }
        color_alpha -= 20;
        }
        if (frame_index == 0) {
            if (velocity_y + position_y <= -100.0) {
                frame_index = 1; frame_timer = 0;
                velocity_x = static_cast<float>(velocity_x * 0.5);
                velocity_y = static_cast<float>(-velocity_y * 0.15f);
                return;
            }
            if (position_y <= 0.0 && static_cast<unsigned>(selector_random_roll(100)) <= 30) {
                frame_index = 1; frame_timer = 0;
                velocity_x = static_cast<float>(velocity_x * 0.5);
                velocity_y = static_cast<float>(-velocity_y * 0.25);
                return;
            }
        }
        if (frame_index == 1) {
        velocity_y = static_cast<float>(velocity_y - 0.75);
        if (color_alpha < 10) { --state_158; return; }
        color_alpha -= 10;
        }
        position_y = velocity_y + position_y;
        position_x = velocity_x + position_x;
        if (advance_frame_and_dispatch()) --state_158;
        return;
    }
    case 42: {
        if (g_event_runtime_state != 4 || category) retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 20) { --state_158; return; }
        color_alpha -= 20;
        }
        if (frame_index == 0) {
            if (velocity_y + position_y <= 0.0) {
                frame_index = 1; frame_timer = 0;
                velocity_x = static_cast<float>(velocity_x * 0.5);
                velocity_y = static_cast<float>(-velocity_y * 0.15f);
                return;
            }
            if (position_y < 50.0 && static_cast<unsigned>(selector_random_roll(100)) <= 30) {
                frame_index = 1; frame_timer = 0;
                velocity_x = static_cast<float>(velocity_x * 0.5);
                velocity_y = static_cast<float>(-velocity_y * 0.15f);
                return;
            }
        }
        if (frame_index == 1) {
        velocity_y = static_cast<float>(velocity_y - 0.5);
        if (color_alpha < 10) { --state_158; return; }
        color_alpha -= 10;
        }
        position_y = velocity_y + position_y;
        position_x = velocity_x + position_x;
        if (advance_frame_and_dispatch()) --state_158;
        return;
    }
    case 61: {
        if (g_event_runtime_state != 6 || category) retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 10) { --state_158; return; }
        color_alpha -= 10;
        } else if (color_alpha <= 125) color_alpha += 3;
        else color_alpha = 128;
        drift_178 = static_cast<float>(drift_178 + 0.25);
        set_sprite_uv_size(drift_178, 0.0f);
        if (advance_frame_and_dispatch()) --state_158;
        return;
    }
    case 62: case 63: {
        if (g_event_runtime_state != 6 || category) retiring_170 = 1;
        if (retiring_170 == 1 || sequence_time > 180) {
        if (color_alpha >= 3) color_alpha -= 3; else { --state_158; return; }
        } else if (color_alpha <= 125) color_alpha += 3;
        else color_alpha = 128;
        position_x = static_cast<float>(position_x - 0.6f);
        if (advance_frame_and_dispatch()) --state_158;
        return;
    }
    case 71: {
        if (g_event_runtime_state != 7 || category) retiring_170 = 1;
        if (retiring_170 == 1 || sequence_time > 240) {
        if (color_alpha >= 3) color_alpha -= 3; else { --state_158; return; }
        } else if (color_alpha <= 252) color_alpha += 3;
        else color_alpha = 255;
        if (position_y < -200.0) { --state_158; return; }
        velocity_x = static_cast<float>(lookup_orientation_sine(4 * sequence_time) * 0.02f + velocity_x);
        position_x = velocity_x * facing + position_x;
        position_y = velocity_y + position_y;
        if (advance_frame_and_dispatch()) --state_158;
        return;
    }
    case 72: {
        rotation_z = static_cast<float>(rotation_z + 1.0);
        if (g_event_runtime_state != 7 || category) retiring_170 = 1;
        if (retiring_170 == 1 || sequence_time > 240) {
        if (color_alpha >= 3) color_alpha -= 3; else { --state_158; return; }
        } else if (color_alpha <= 252) color_alpha += 3;
        else color_alpha = 255;
        if (position_y < -200.0) { --state_158; return; }
        velocity_x = static_cast<float>(lookup_orientation_sine(4 * sequence_time) * 0.05f + velocity_x);
        position_x = velocity_x * facing + position_x;
        position_y = velocity_y + position_y;
        if (advance_frame_and_dispatch()) --state_158;
        return;
    }
    case 81: {
        if (g_event_runtime_state != 8 || category) retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 20) { --state_158; return; }
        color_alpha -= 20;
        } else if (color_alpha <= 252) color_alpha += 3;
        else color_alpha = 255;
        if (advance_frame_and_dispatch()) --state_158;
        return;
    }
    case 82: {
        if (g_event_runtime_state != 8 || category) retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 20) { --state_158; return; }
        color_alpha -= 20;
        } else color_alpha = static_cast<unsigned char>(lookup_orientation_sine(sequence_time) * 255.0);
        if (advance_frame_and_dispatch()) --state_158;
        position_x = static_cast<float>(position_x - 1.0);
        if (sequence_time >= 180) --state_158;
        return;
    }
    case 83: {
        if (g_event_runtime_state != 8 || category) retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 20) { --state_158; return; }
        color_alpha -= 20;
        } else color_alpha = static_cast<unsigned char>(lookup_orientation_sine(sequence_time) * 255.0);
        if (advance_frame_and_dispatch()) --state_158;
        position_x = static_cast<float>(position_x + 1.0);
        if (sequence_time >= 180) --state_158;
        return;
    }
    case 84: {
        if (g_event_runtime_state != 8 || category) retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 20) { --state_158; return; }
        color_alpha -= 20;
        } else color_alpha = static_cast<unsigned char>(lookup_orientation_sine(sequence_time) * 255.0);
        if (advance_frame_and_dispatch()) --state_158;
        position_x = static_cast<float>(position_x - 1.0);
        if (sequence_time >= 180) --state_158;
        return;
    }
    case 85: {
        if (g_event_runtime_state != 8 || category) retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha >= 20) color_alpha -= 20; else { --state_158; return; }
        } else color_alpha = static_cast<unsigned char>(lookup_orientation_sine(sequence_time) * 255.0);
        position_x = static_cast<float>(position_x + 1.0);
        if (advance_frame_and_dispatch()) --state_158;
        if (sequence_time >= 180) --state_158;
        return;
    }
    case 86: {
        if (g_event_runtime_state != 8 || category) retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 20) { --state_158; return; }
        color_alpha -= 20;
        } else if (color_alpha <= 235) color_alpha += 20;
        else color_alpha = 255;
        return;
    }
    case 91: {
        if (g_event_runtime_state != 9 || category) retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 20) { --state_158; return; }
        color_alpha -= 20;
        }
        if (advance_frame_and_dispatch()) --state_158;
        position_y = static_cast<float>(lookup_orientation_sine_quantized_abs(-rotation_z) * 60.0 + position_y);
        position_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(-rotation_z) * 60.0 * facing + position_x);
        if (sequence_time <= 20) {
            if (color_alpha < 240) color_alpha += 15;
            else color_alpha = 255;
        }
        if (sequence_time >= 180 || position_y < 480.0) {
            if (color_alpha <= 25) --state_158;
            else color_alpha -= 25;
        }
        return;
    }
    case 101: {
        if (g_event_runtime_state != 17 || category) retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 20) { --state_158; return; }
        color_alpha -= 20;
        } else if (color_alpha <= 125) color_alpha += 3;
        else color_alpha = 128;
        drift_178 = static_cast<float>(drift_178 + 0.25);
        set_sprite_uv_size(drift_178, 0.0f);
        return;
    }
    case 111: {
        if (g_event_runtime_state != 10 || category) retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 20) { --state_158; return; }
        color_alpha -= 20;
        }
        if (advance_frame_and_dispatch()) --state_158;
        position_y = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(-rotation_z - 90.0)) * 40.0 + position_y);
        position_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(-rotation_z - 90.0)) * 40.0 + position_x);
        if (sequence_time <= 20) {
            if (color_alpha < 240) color_alpha += 15;
            else color_alpha = 255;
        }
        if (sequence_time >= 180 || position_y < 480.0) {
            if (color_alpha <= 25) --state_158;
            else color_alpha -= 25;
        }
        return;
    }
    case 121: {
        reinterpret_cast<WeatherMotionView *>(reinterpret_cast<unsigned char *>(this)+4)->set_components(-10.0f,100.0f);
        if (position_x > 1880.0) { --state_158; return; }
        position_x = velocity_x + position_x;
        position_y = velocity_y + position_y;
        return;
    }
    case 131: {
        if (g_event_runtime_state != 12 || category) retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 20) { --state_158; return; }
        color_alpha -= 20;
        } else if (color_alpha <= 125) color_alpha += 3;
        else color_alpha = 128;
        drift_178 = static_cast<float>(drift_178 - 0.5);
        set_sprite_uv_size(drift_178, 0.0f);
        return;
    }
    case 132: {
        if (g_event_runtime_state != 12 || category) retiring_170 = 1;
        if (retiring_170 == 1 || sequence_time > 180) {
        if (color_alpha >= 3) color_alpha -= 3; else { --state_158; return; }
        } else if (color_alpha <= 252) color_alpha += 3;
        else color_alpha = 255;
        position_x = static_cast<float>(position_x - 0.8f);
        if (advance_frame_and_dispatch()) --state_158;
        return;
    }
    case 141: {
        if (g_event_runtime_state != 13 || category) retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 20) { --state_158; return; }
        color_alpha -= 20;
        }
        if (advance_frame_and_dispatch()) --state_158;
        position_y = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(-rotation_z - 90.0)) * 60.0 + position_y);
        position_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(-rotation_z - 90.0)) * 60.0 + position_x);
        if (sequence_time <= 20) {
            if (color_alpha < 240) color_alpha += 15;
            else color_alpha = 255;
        }
        if (sequence_time >= 180 || position_y < 480.0) {
            if (color_alpha <= 25) --state_158;
            else color_alpha -= 25;
        }
        return;
    }
    case 151: {
        if (event_174 != g_event_runtime_state ||
            (g_event_runtime_state != 14 && g_battle_stage != 5) ||
            (g_event_runtime_state == 16 && g_battle_stage == 5) ||
            g_event_runtime_state == 15)
            retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 20) { --state_158; return; }
        color_alpha -= 20;
        } else if (color_alpha <= 252) color_alpha += 3;
        else color_alpha = 255;
        if (advance_frame_and_dispatch()) --state_158;
        return;
    }
    case 152: {
        if ((g_event_runtime_state != 14 && g_battle_stage != 5) ||
            (g_event_runtime_state == 16 && g_battle_stage == 5) ||
            g_event_runtime_state == 15)
            retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 20) { --state_158; return; }
        color_alpha -= 20;
        } else color_alpha = static_cast<unsigned char>(lookup_orientation_sine(sequence_time) * 255.0);
        if (advance_frame_and_dispatch()) --state_158;
        rotation_z = drift_178 + rotation_z;
        scale_y = static_cast<float>(scale_y + 0.01f);
        if (sequence_time >= 180) --state_158;
        return;
    }
    case 153: {
        if ((g_event_runtime_state != 14 && g_battle_stage != 5) ||
            (g_event_runtime_state == 16 && g_battle_stage == 5) ||
            g_event_runtime_state == 15)
            retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 20) { --state_158; return; }
        color_alpha -= 20;
        } else color_alpha = static_cast<unsigned char>(lookup_orientation_sine(sequence_time) * 255.0);
        if (advance_frame_and_dispatch()) --state_158;
        rotation_z = drift_178 + rotation_z;
        scale_y = static_cast<float>(scale_y + 0.01f);
        if (sequence_time >= 180) --state_158;
        return;
    }
    case 154: {
        if ((g_event_runtime_state != 14 && g_battle_stage != 5) ||
            (g_event_runtime_state == 16 && g_battle_stage == 5) ||
            g_event_runtime_state == 15)
            retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha < 20) { --state_158; return; }
        color_alpha -= 20;
        } else color_alpha = static_cast<unsigned char>(lookup_orientation_sine(sequence_time) * 255.0);
        if (advance_frame_and_dispatch()) --state_158;
        rotation_z = drift_178 + rotation_z;
        scale_y = static_cast<float>(scale_y + 0.01f);
        if (sequence_time >= 180) --state_158;
        return;
    }
    case 155: {
        if ((g_event_runtime_state != 14 && g_battle_stage != 5) ||
            (g_event_runtime_state == 16 && g_battle_stage == 5) ||
            g_event_runtime_state == 15)
            retiring_170 = 1;
        if (retiring_170 == 1) {
        if (color_alpha >= 20) color_alpha -= 20; else { --state_158; return; }
        } else color_alpha = static_cast<unsigned char>(lookup_orientation_sine(sequence_time) * 255.0);
        rotation_z = drift_178 + rotation_z;
        scale_y = static_cast<float>(scale_y + 0.01f);
        if (advance_frame_and_dispatch()) --state_158;
        if (sequence_time >= 180) --state_158;
        return;
    }
    case 170: {
        if (color_alpha >= 3) color_alpha -= 3; else { --state_158; return; }
        if (advance_frame_and_dispatch()) --state_158;
        return;
    }
    }
}
}
