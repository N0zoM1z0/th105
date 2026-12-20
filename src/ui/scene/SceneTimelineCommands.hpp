#pragma once

namespace th105 {

// IDs registered by SceneRenderCluster for Opening and Ending scripts.
enum SceneTimelineCommand {
    TimelineTempo = 0,
    TimelinePicture = 1,
    TimelineMusic = 2,
    TimelineTranslateX = 3,
    TimelineTranslateY = 4,
    TimelineUvWidth = 5,
    TimelineUvHeight = 6,
    TimelineRed = 7,
    TimelineGreen = 8,
    TimelineBlue = 9,
    TimelineAlpha = 10,
    TimelineScaleX = 11,
    TimelineScaleY = 12,
    TimelineRotate = 13,
    TimelineFrameInterval = 14,
    TimelinePlay = 15,
    TimelineNotify = 16,
    TimelineEnd = 17
};

} // namespace th105
