// JP1.06a 0x004540F0. Complete timeline command loader; full code and switch payload replay.
#include "ui/scene/SceneRenderClusterRuntime.hpp"
#include "ui/scene/SceneTimelineCommands.hpp"
#include "engine/D3DRenderStates.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {
bool SceneRenderCluster::load_script(const char *path)
{
    CScript *script = &timeline_script;
    if(!script->load(path,0)) return false;
    bpm=120;
    tempo_anchor_beat=0;
    tempo_anchor_ms=0;
    // A notify event initializes only time/type. Native ignores its other
    // fields, so do not invent zero initialization for the reusable record.
    SceneInterpolationEntry event;
    CCommandBase *command=script->next_command();
    while(command!=0) {
        switch(command->command_id) {
        // arg0 beat, arg1 beats per minute
        case TimelineTempo: {
            TCommand2<int,int> *args=static_cast<TCommand2<int,int> *>(command);
            tempo_anchor_ms+=(static_cast<unsigned>(args->arg0)-tempo_anchor_beat)*60000u/static_cast<unsigned>(bpm);
            tempo_anchor_beat=args->arg0;
            bpm=args->arg1;
            break;
        }
        // arg0 BGM path
        case TimelineMusic:
            bgm_path=static_cast<TCommand1<std::string> *>(command)->arg0;
            break;
        // arg0 picture id, arg1 texture path, arg2 sampling, arg3 origin,
        // arg4 blend mode
        case TimelinePicture: {
            typedef TCommand5<int,std::string,int,int,int> Picture;
            Picture *args=static_cast<Picture *>(command);
            if(args->arg1.empty()) break;
            std::map<int,RenderTimelineEntry *>::iterator found=pictures_by_id.find(args->arg0);
            RenderTimelineEntry *record;
            if(found==pictures_by_id.end()) {
                pictures_in_draw_order.push_back(RenderTimelineEntry());
                record=&pictures_in_draw_order.back();
                pictures_by_id.insert(std::pair<int,RenderTimelineEntry *>(args->arg0,record));
            } else record=found->second;
            switch (args->arg2) {
            case TimelinePictureWrapUV:
                record->address_u = D3DAddressWrap;
                record->address_v = D3DAddressWrap;
                break;
            case TimelinePictureClampU:
                record->address_v = D3DAddressWrap;
                record->address_u = D3DAddressClamp;
                break;
            case TimelinePictureClampV:
                record->address_u = D3DAddressWrap;
                record->address_v = D3DAddressClamp;
                break;
            case TimelinePictureClampUV:
                record->address_v = D3DAddressClamp;
                record->address_u = D3DAddressClamp;
                break;
            }
            unsigned width,height,handle;
            record->texture_handles.push_back(*g_title_resource_manager.load_texture(&handle,args->arg1.c_str(),&width,&height));
            record->sprites.push_back(CSpriteEx());
            switch (args->arg3) {
            case TimelinePictureTopLeft:
                record->sprites.back().set_texture(record->texture_handles.back(), 0, 0, width, height);
                break;
            case TimelinePictureCenter:
                record->sprites.back().set_texture_options(
                    record->texture_handles.back(), 0, 0, width, height, width / 2, height / 2);
                break;
            case TimelinePictureBottomLeft:
                record->sprites.back().set_texture_options(
                    record->texture_handles.back(), 0, 0, width, height, 0, height);
                break;
            case TimelinePictureTopRight:
                record->sprites.back().set_texture_options(
                    record->texture_handles.back(), 0, 0, width, height, width, 0);
                break;
            case TimelinePictureBottomRight:
                record->sprites.back().set_texture_options(
                    record->texture_handles.back(), 0, 0, width, height, width, height);
                break;
            }
            record->blend_mode=args->arg4;
            break;
        }
        // arg0 picture id, arg1 start beat, arg2 length in beats,
        // arg3 target value, arg4 easing
        case TimelineTranslateX: case TimelineTranslateY:
        case TimelineUvWidth: case TimelineUvHeight:
        case TimelineScaleX: case TimelineScaleY: case TimelineRotate: {
            typedef TCommand5<int,float,float,float,int> Float;
            Float *args=static_cast<Float *>(command);
            if(pictures_by_id.find(args->arg0)==pictures_by_id.end()) break;
            event.command_id=command->command_id;
            event.object_id=args->arg0;
            event.start_ms=static_cast<unsigned>(
                (args->arg1-static_cast<float>(tempo_anchor_beat))*60000.0/
                static_cast<float>(bpm)+static_cast<float>(tempo_anchor_ms));
            event.end_ms=static_cast<unsigned>(
                (args->arg1+args->arg2-static_cast<float>(tempo_anchor_beat))*60000.0/
                static_cast<float>(bpm)+static_cast<float>(tempo_anchor_ms));
            event.target.scalar=args->arg3;
            event.easing=args->arg4;
            pending_timeline_events.insert(event);
            break;
        }
        // arg0 picture id, arg1 start beat, arg2 length in beats,
        // arg3 target channel value, arg4 easing
        case TimelineRed: case TimelineGreen: case TimelineBlue: case TimelineAlpha: {
            typedef TCommand5<int,float,float,int,int> Color;
            Color *args=static_cast<Color *>(command);
            if(pictures_by_id.find(args->arg0)==pictures_by_id.end()) break;
            event.command_id=command->command_id;
            event.object_id=args->arg0;
            event.start_ms=static_cast<unsigned>(
                (args->arg1-static_cast<float>(tempo_anchor_beat))*60000.0/
                static_cast<float>(bpm)+static_cast<float>(tempo_anchor_ms));
            event.end_ms=static_cast<unsigned>(
                (args->arg1+args->arg2-static_cast<float>(tempo_anchor_beat))*60000.0/
                static_cast<float>(bpm)+static_cast<float>(tempo_anchor_ms));
            event.target.channel_word=args->arg3;
            event.easing=args->arg4;
            pending_timeline_events.insert(event);
            break;
        }
        // arg0 picture id, arg1 milliseconds per frame
        case TimelineFrameInterval: {
            TCommand2<int,int> *args=static_cast<TCommand2<int,int> *>(command);
            std::map<int,RenderTimelineEntry *>::iterator found=pictures_by_id.find(args->arg0);
            if(found!=pictures_by_id.end()) found->second->frame_interval_ms=args->arg1;
            break;
        }
        // arg0 beat
        case TimelineNotify: {
            unsigned time = (static_cast<unsigned>(static_cast<TCommand1<int> *>(command)->arg0) -
                             tempo_anchor_beat) *
                                60000u / static_cast<unsigned>(bpm) +
                            tempo_anchor_ms;
            event.command_id=TimelineNotify;
            event.start_ms=time;
            event.end_ms=time;
            pending_timeline_events.insert(event);
            break;
        }
        // arg0 beat
        case TimelineEnd:
            timeline_end_ms = (static_cast<unsigned>(static_cast<TCommand1<int> *>(command)->arg0) -
                               tempo_anchor_beat) *
                                  60000u / static_cast<unsigned>(bpm) +
                              tempo_anchor_ms;
            break;
        }
        command=script->next_command();
    }
    playback_start_ms=0;
    notify_fired=0;
    return true;
}
}
