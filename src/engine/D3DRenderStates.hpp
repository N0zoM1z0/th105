#pragma once

namespace th105 {

// D3D9 state IDs used by the cached render policy (D3DRENDERSTATETYPE).
enum D3DRenderStateId {
    D3DStateDepthEnable = 7,
    D3DStateDepthWriteEnable = 14,
    D3DStateAlphaTestEnable = 15,
    D3DStateSourceBlend = 19,
    D3DStateDestinationBlend = 20,
    D3DStateCullMode = 22,
    D3DStateDepthCompare = 23,
    D3DStateAlphaReference = 24,
    D3DStateAlphaCompare = 25,
    D3DStateAlphaBlendEnable = 27,
    D3DStateStencilEnable = 52,
    D3DStateStencilDepthFail = 54,
    D3DStateStencilCompare = 56,
    D3DStateStencilReference = 57,
    D3DStateStencilMask = 58,
    D3DStateBlendOperation = 171
};

enum D3DCompare {
    D3DCompareNever = 1,
    D3DCompareLessEqual = 4,
    D3DCompareGreater = 5,
    D3DCompareGreaterEqual = 7,
    D3DCompareAlways = 8
};

enum D3DCull {
    D3DCullNone = 1,
    D3DCullClockwise = 2,
    D3DCullCounterclockwise = 3
};

enum D3DBlendFactor {
    D3DBlendZero = 1,
    D3DBlendOne = 2,
    D3DBlendSourceColor = 3,
    D3DBlendSourceAlpha = 5,
    D3DBlendInverseSourceAlpha = 6
};

enum D3DBlendOperation {
    D3DBlendAdd = 1,
    D3DBlendReverseSubtract = 3
};

enum D3DSamplerStateId {
    D3DSamplerAddressU = 1,
    D3DSamplerAddressV = 2,
    D3DSamplerMagFilter = 5,
    D3DSamplerMinFilter = 6,
    D3DSamplerMipFilter = 7
};

enum D3DTextureFilter {
    D3DFilterPoint = 1,
    D3DFilterLinear = 2
};

enum D3DTextureAddress {
    D3DAddressWrap = 1,
    D3DAddressClamp = 3
};

enum D3DClearMask {
    D3DClearTarget = 1,
    D3DClearDepth = 2,
    D3DClearStencil = 4
};

enum D3DPrimitiveType {
    D3DPrimitiveLineList = 2,
    D3DPrimitiveTriangleStrip = 5
};

// Flexible vertex formats: screen-space position and color, then textures.
enum D3DVertexFormat {
    D3DVertexScreenColor = 0x44,
    D3DVertexScreenColorTexture = 0x144
};

enum { D3DStencilReplace = 3, D3DTextureStageAlphaOp = 4, D3DTextureOpModulate = 4 };

} // namespace th105
