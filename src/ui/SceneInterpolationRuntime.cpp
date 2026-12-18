// JP1.06a scene interpolation. Easing is a real member call preserving ECX.
#include "SceneInterpolationRuntime.hpp"
namespace th105 {

void SceneRenderCluster::interpolate_scene_byte_4501b0(
    unsigned char *output,unsigned char *current,const SceneInterpolationEntry24 *entry,unsigned elapsed)
{
    if(elapsed>=entry->end || entry->start_04==entry->end) {
        unsigned char value=entry->target.byte_0c;
        *output=value;
        *current=value;
    } else if(elapsed<=entry->start_04) {
        *output=*current;
    } else {
        // One expression, current value first: VC8 then keeps the start in
        // EDI and loads the current pointer straight into EBX.
        *output=static_cast<unsigned char>(*current+(static_cast<int>(entry->target.uint_0c)-*current)*apply_easing(entry->easing,static_cast<float>(elapsed-entry->start_04)/static_cast<float>(entry->end-entry->start_04)));
    }
}
void SceneRenderCluster::interpolate_scene_float_450290(
    float *output,float *current,const SceneInterpolationEntry24 *entry,unsigned elapsed)
{
    if(elapsed>=entry->end || entry->start_04==entry->end) {
        float value=entry->target.float_0c;
        *output=value;
        *current=value;
    } else if(elapsed<=entry->start_04) {
        *output=*current;
    } else {
        float progress=static_cast<float>(elapsed-entry->start_04)/static_cast<float>(entry->end-entry->start_04);
        *output=(entry->target.float_0c-*current)*apply_easing(entry->easing,progress)+*current;
    }
}
}
