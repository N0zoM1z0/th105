#include <stddef.h>

namespace th105 {

class FighterActionScratchView {
public:
    void reset_fighter_action_scratch();
};

class AliceActionEntryView {
public:
    virtual void slot_00();

    void zero_velocity_acceleration();
    void dispatch_indexed_event_member(unsigned index);
    void initialize_common_action_state();
    void initialize_action_entry();

    unsigned char unknown_004[0xe8];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    float acceleration_x;
    float acceleration_y;
    signed char facing;
    unsigned char unknown_105[3];
    float center_x;
    float center_y;
    unsigned char unknown_110[0x2c];
    short current_action;
    unsigned char unknown_13e[0x42];
    int collision_result;
    signed char remaining_hits;
    unsigned char unknown_185[0x2f9];
    signed char landing_slide;
    unsigned char unknown_47f[0x2b1];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    short work_short_4;
    unsigned char unknown_73a[2];
    float work_float_0;
    unsigned char unknown_740[0x0c];
    float work_float_4;
    signed char work_flag_0;
    unsigned char unknown_751[0x7f];
    signed char state_7d0;

    FighterActionScratchView *action_scratch()
    {
        return reinterpret_cast<FighterActionScratchView *>(
            reinterpret_cast<unsigned char *>(this) + 4);
    }
};

typedef char AliceActionEntry_field108_offset[
    offsetof(AliceActionEntryView, center_x) == 0x108 ? 1 : -1];
typedef char AliceActionEntry_field10c_offset[
    offsetof(AliceActionEntryView, center_y) == 0x10c ? 1 : -1];
typedef char AliceActionEntry_action_offset[
    offsetof(AliceActionEntryView, current_action) == 0x13c ? 1 : -1];
typedef char AliceActionEntry_state180_offset[
    offsetof(AliceActionEntryView, collision_result) == 0x180 ? 1 : -1];
typedef char AliceActionEntry_gate_offset[
    offsetof(AliceActionEntryView, landing_slide) == 0x47e ? 1 : -1];
typedef char AliceActionEntry_state730_offset[
    offsetof(AliceActionEntryView, work_short_0) == 0x730 ? 1 : -1];
typedef char AliceActionEntry_state7d0_offset[
    offsetof(AliceActionEntryView, state_7d0) == 0x7d0 ? 1 : -1];

void AliceActionEntryView::initialize_action_entry()
{
    int action = static_cast<short>(current_action);

    if (action <= 500) {
        if (action != 500) {
            switch (current_action) {
            case 4:
                velocity_x = 6.0f;
                return;

            case 5:
                velocity_x = -6.0f;
                return;

            case 197:
                zero_velocity_acceleration();
                velocity_x = 15.0f;
                return;

            case 198:
            zero_velocity_acceleration();
            velocity_x = -15.0f;
            return;

            case 214:
            action_scratch()->reset_fighter_action_scratch();
            velocity_x = 0.0f;
            work_short_3 = 0;
            velocity_y = 0.0f;
            acceleration_y = 0.6000000238418579f;
            center_x = 0.0f;
            center_y = 95.0f;
            work_float_0 = 12.0f;
            work_float_4 = 0.0f;
            return;

            case 300:
            case 303:
            case 321:
            if (!landing_slide)
            zero_velocity_acceleration();
            collision_result = 0;
            remaining_hits = 1;
            return;

            case 301:
            case 302:
            if (!landing_slide)
            zero_velocity_acceleration();
            collision_result = 0;
            return;

            case 304:
            landing_slide = 0;
            remaining_hits = 0;
            collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            return;

            case 305:
            velocity_y = 0.0f;
            velocity_x = 15.0f;
            acceleration_y = 0.0f;
            // fall through
            case 320:
            landing_slide = 0;
            collision_result = 0;
            remaining_hits = 1;
            return;

            case 306:
            work_short_0 = 0;
            collision_result = 0;
            remaining_hits = 1;
            return;

            case 307:
            collision_result = 0;
            velocity_x = static_cast<float>(velocity_x * 0.25f);
            velocity_y = static_cast<float>(0.25f * velocity_y);
            return;

            case 308:
            collision_result = 0;
            work_short_0 = 0;
            work_short_1 = 0;
            remaining_hits = 4;
            return;

            case 309:
            collision_result = 0;
            work_short_0 = 0;
            work_short_1 = 0;
            remaining_hits = 4;
            velocity_x = static_cast<float>(velocity_x * 0.2f);
            velocity_y = static_cast<float>(0.2f * velocity_y);
            acceleration_y = 0.0f;
            return;

            case 310:
            velocity_x = 0.0f;
            work_short_0 = 0;
            velocity_y = 0.0f;
            collision_result = 0;
            remaining_hits = 99;
            acceleration_y = 0.5f;
            return;

            case 322:
            zero_velocity_acceleration();
            landing_slide = 0;
            collision_result = 0;
            remaining_hits = 1;
            work_flag_0 = 1;
            return;

            case 400:
            case 401:
            case 410:
            case 411:
            case 412:
            collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            work_short_4 = 0;
            work_flag_0 = 1;
            return;

            case 402:
            collision_result = 0;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            work_short_4 = 0;
            return;

            case 404:
            case 406:
            collision_result = 0;
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            velocity_x = static_cast<float>(velocity_x * 0.2f);
            work_short_4 = 0;
            work_flag_0 = 1;
            velocity_y = static_cast<float>(0.2f * velocity_y);
            acceleration_y = 0.6000000238418579f;
            return;

            case 408:
            collision_result = 0;
            landing_slide = 0;
            if (velocity_x < 7.5)
            velocity_x = 7.5f;
            return;

            case 409:
            landing_slide = 0;
            acceleration_y = 0.3499999940395355f;
            work_short_0 = 0;
            collision_result = 0;
            remaining_hits = 1;
            return;

            case 414:
            case 415:
            case 416:
            collision_result = 0;
            velocity_x = static_cast<float>(velocity_x * 0.2f);
            velocity_y = static_cast<float>(0.2f * velocity_y);
            acceleration_y = 0.5f;
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            work_short_4 = 0;
            work_flag_0 = 1;
            return;

            case 418:
            collision_result = 0;
            landing_slide = 0;
            if (velocity_x < 10.0f)
            velocity_x = 10.0f;
            return;


            default:
                break;
            }
        } else {
            collision_result = 1;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            work_short_4 = 0;
            return;
        }
    } else {
        if (action <= 797) {
            switch (current_action) {
                case 501:
                case 505:
                case 506:
                case 540:
                case 541:
                collision_result = 1;
                zero_velocity_acceleration();
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                return;

                case 507:
                case 508:
                acceleration_y = 0.0f;
                collision_result = 1;
                velocity_x = static_cast<float>(velocity_x * 0.25f);
                velocity_y = static_cast<float>(0.25f * velocity_y);
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                return;

                case 520:
                case 521:
                case 522:
                case 523:
                case 525:
                case 526:
                collision_result = 0;
                zero_velocity_acceleration();
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                work_flag_0 = 1;
                return;

                case 530:
                case 531:
                collision_result = 0;
                zero_velocity_acceleration();
                work_flag_0 = 1;
                return;

                case 542:
                case 543:
                acceleration_y = 0.0f;
                collision_result = 1;
                velocity_x = static_cast<float>(velocity_x * 0.2f);
                velocity_y = static_cast<float>(0.2f * velocity_y);
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                return;

                case 545:
                case 546:
                case 568:
                collision_result = 0;
                zero_velocity_acceleration();
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                return;

                case 547:
                case 548:
                collision_result = 0;
                velocity_x = static_cast<float>(velocity_x * 0.25f);
                velocity_y = static_cast<float>(0.25f * velocity_y);
                acceleration_y = 0.5f;
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                return;

                case 560:
                case 570:
                collision_result = 0;
                zero_velocity_acceleration();
                return;

                case 565:
                case 566:
                collision_result = 0;
                zero_velocity_acceleration();
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                state_7d0 = 1;
                return;

                case 600:
                case 601:
                case 603:
                case 604:
                case 607:
                case 608:
                case 609:
                work_short_0 = 0;
                work_short_1 = 0;
                collision_result = 1;
                zero_velocity_acceleration();
                return;

                case 602:
                case 605:
                case 606:
                collision_result = 1;
                zero_velocity_acceleration();
                work_short_0 = 0;
                work_short_1 = 0;
                work_short_3 = 0;
                work_short_4 = 0;
                state_7d0 = 1;
                return;

                case 710:
                zero_velocity_acceleration();
                work_short_0 = 0;
                return;

                case 711:
                zero_velocity_acceleration();
                work_short_0 = 1;
                return;

                case 720:
                case 721:
                case 730:
                zero_velocity_acceleration();
                return;


            case 797:
                zero_velocity_acceleration();
                dispatch_indexed_event_member(31);
                velocity_x = 12.0f;
                work_short_0 = 0;
                velocity_y = 0.0f;
                acceleration_y = 0.5f;
                return;

            default:
                break;
            }
        } else if (action == 798) {
            zero_velocity_acceleration();
            dispatch_indexed_event_member(31);
            velocity_x = 12.0f;
            work_short_0 = 0;
            velocity_y = 0.0f;
            acceleration_y = 0.5f;
            return;
        }

    }

    initialize_common_action_state();
}

} // namespace th105
