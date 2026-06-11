#pragma once
#include "SceneViewExtension.h"

class FAbvaViewExtension : public FSceneViewExtensionBase
{
public:
    FAbvaViewExtension(const FAutoRegister& AutoRegister);

    // Boilerplate pure virtuals required by the interface
    virtual void SetupViewFamily(FSceneViewFamily& InViewFamily) override {}
    virtual void SetupView(FSceneViewFamily& InViewFamily, FSceneView& InView) override {}
    virtual void BeginRenderViewFamily(FSceneViewFamily& InViewFamily) override {}

    // The actual UE5 Post-Process hook
    virtual void SubscribeToPostProcessingPass(EPostProcessingPass Pass, const FSceneView& View, FAfterPassCallbackDelegateArray& InOutPassCallbacks, bool bIsPassEnabled) override;

private:
    // Our custom render thread callback
    FScreenPassTexture MyPostProcess_RenderThread(FRDGBuilder& GraphBuilder, const FSceneView& View, const FPostProcessMaterialInputs& Inputs);
};