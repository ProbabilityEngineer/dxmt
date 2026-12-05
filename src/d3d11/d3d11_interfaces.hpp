#pragma once
#include "com/com_guid.hpp"
#include "d3d11.h"

struct MTL_TEMPORAL_UPSCALE_D3D11_DESC {
  UINT InputContentWidth; // can be 0, which means full width
  UINT InputContentHeight; // can be 0, which means full height
  BOOL AutoExposure;
  BOOL InReset;
  BOOL DepthReversed;
  BOOL MotionVectorInDisplayRes;
  ID3D11Resource *Color;
  ID3D11Resource *Depth;
  ID3D11Resource *MotionVector;
  ID3D11Resource *Output;
  FLOAT MotionVectorScaleX;
  FLOAT MotionVectorScaleY;
  FLOAT PreExposure;
  ID3D11Resource *ExposureTexture;
  FLOAT JitterOffsetX;
  FLOAT JitterOffsetY;
};

DEFINE_COM_INTERFACE("43ace3ce-1956-448b-a4eb-aee68bdeb283",
                     IMTLD3D11ContextExt)
    : public IUnknown{
   virtual void STDMETHODCALLTYPE TemporalUpscale(const MTL_TEMPORAL_UPSCALE_D3D11_DESC *pDesc) = 0;
   virtual void STDMETHODCALLTYPE BeginUAVOverlap() = 0;
   virtual void STDMETHODCALLTYPE EndUAVOverlap() = 0;
};

typedef enum MTL_FEATURE {
  MTL_FEATURE_METALFX_TEMPORAL_SCALER = 0,
  // Private (ProbabilityEngineer fork, not upstream): this build emulates partial colour write masks in pixel shaders that
  // discard (1cdd135f), so a client may drop its own workaround for the Apple fault. A high value, clear of upstream's.
  MTL_FEATURE_PRIVATE_PARTIAL_WRITEMASK_DISCARD_FIXED = 0x45440001,
  // Private: the HDR10 metadata reaches the present shader's EETF, black maps to black there, and the swapchain reads a
  // reference white (DXMT_PRIVATE_DATA_HDR_REFERENCE_WHITE, a float in nits, set with IDXGIObject::SetPrivateData) that the
  // EETF's knee is never below.
  MTL_FEATURE_PRIVATE_HDR_REFERENCE_WHITE = 0x45440002,
  // Private: emulated stream output of an indexed draw writes one entry per index, in order, as D3D11 does (it wrote at
  // each vertex's index value: entries in vertex order, short of the index count, and able to run past the target).
  MTL_FEATURE_PRIVATE_INDEXED_STREAM_OUTPUT_FIXED = 0x45440003,
} MTL_FEATURE;

// {464f2dfc-e6b1-4e9d-b853-6d67d84dcef0}: the swapchain's private data holding the content's reference white (float, nits).
static const GUID DXMT_PRIVATE_DATA_HDR_REFERENCE_WHITE = {
    0x464f2dfc, 0xe6b1, 0x4e9d, {0xb8, 0x53, 0x6d, 0x67, 0xd8, 0x4d, 0xce, 0xf0}};

DEFINE_COM_INTERFACE("19a8e35a-38be-418f-94e3-9f7323936870", IMTLD3D11ContextExt1) : public IMTLD3D11ContextExt {
  virtual HRESULT STDMETHODCALLTYPE CheckFeatureSupport(
      MTL_FEATURE Feature, void *pFeatureSupportData, UINT FeatureSupportDataSize
  ) = 0;
};

DEFINE_COM_INTERFACE("efc77ae6-2179-4c0a-b844-7661ca0dcde7", IMTLD3D11DeviceExt)
    : public IUnknown {
  virtual void STDMETHODCALLTYPE SetShaderExtensionSlot(UINT Slot) = 0;
};
