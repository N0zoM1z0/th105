namespace th105 {

// This is intentionally a prefix view rather than a second Fighter layout.
// The four fields and their offsets are independently observed in the shared
// position integrator and in the target helper at 0x00459970.
struct FighterMotionResetView {
    unsigned char unknown_000[0xf4];
    float velocity_x;
    float velocity_y;
    float acceleration_x;
    float acceleration_y;

    void Fighter_zero_velocity_acceleration();
};

typedef char FighterMotionResetView_size_must_be_0x104[
    sizeof(FighterMotionResetView) == 0x104 ? 1 : -1];

void FighterMotionResetView::Fighter_zero_velocity_acceleration()
{
    velocity_x = 0.0f;
    velocity_y = 0.0f;
    acceleration_x = 0.0f;
    acceleration_y = 0.0f;
}

} // namespace th105
