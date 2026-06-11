#include "AbvaViewExtension.h"
#include "Test.h"
#include "ScreenPass.h"                              // For FScreenPassTexture and FScreenPassRenderTarget
#include "PixelShaderUtils.h"                        // For FPixelShaderUtils::AddFullscreenPass
#include "PostProcess/PostProcessMaterialInputs.h"   // For FPostProcessMaterialInputs
#include "SceneView.h"

#include "RenderGraphEvent.h"
#include "SceneRenderTargetParameters.h"
#include "SceneTexturesConfig.h"
#include "Runtime/Renderer/Internal/PostProcess/PostProcessInputs.h"

DECLARE_GPU_DRAWCALL_STAT(ColourExtract);

FAbvaViewExtension::FAbvaViewExtension(const FAutoRegister& AutoRegister) : FSceneViewExtensionBase(AutoRegister)
{
    // Tell the engine this extension is active
    /*
    FSceneViewExtensionIsActiveFunctor IsActiveFunctor;
    IsActiveFunctor.IsActiveFunction = [](const ISceneViewExtension* ViewExtension, const FSceneViewExtensionContext& Context) {
        return TOptional<bool>(true);
        };

    IsActiveThisFrameFunctions.Add(IsActiveFunctor);
    */
}

void FAbvaViewExtension::SubscribeToPostProcessingPass(EPostProcessingPass PassId, const FSceneView& View, FAfterPassCallbackDelegateArray& InOutPassCallbacks, bool bIsPassEnabled)
{
    // Inject our pass immediately BEFORE ToneMapping
    if (PassId == EPostProcessingPass::Tonemap)
    {
        InOutPassCallbacks.Add(FAfterPassCallbackDelegate::CreateRaw(this, &FAbvaViewExtension::MyPostProcess_RenderThread));
    }
}

FScreenPassTexture FAbvaViewExtension::MyPostProcess_RenderThread(FRDGBuilder& GraphBuilder, const FSceneView& View, const FPostProcessMaterialInputs& Inputs)
{
    // 1. Get the incoming Scene Color texture
    FScreenPassTexture SceneColor = Inputs.ReturnUntouchedSceneColorForPostProcessing(GraphBuilder);
    
    if (!SceneColor.IsValid())
    {
        return Inputs.ReturnUntouchedSceneColorForPostProcessing(GraphBuilder);
    }
    // 2. Prepare an output target
    FScreenPassRenderTarget Output = Inputs.OverrideOutput;
    if (!Output.IsValid())
    {
        Output = FScreenPassRenderTarget::CreateFromInput(GraphBuilder, SceneColor, View.GetOverwriteLoadAction(), TEXT("MyCustomPostProcess"));
    }
    const FSceneTextureShaderParameters SceneTextures = CreateSceneTextureShaderParameters(GraphBuilder, View, ESceneTextureSetupMode::SceneColor | ESceneTextureSetupMode::GBuffers);

    // 3. Bind shader parameters
    FTestShader::FParameters* PassParameters = GraphBuilder.AllocParameters<FTestShader::FParameters>();
    
    PassParameters->Resolution = View.UnconstrainedViewRect.Size();

    PassParameters->InputSampler = TStaticSamplerState<SF_Bilinear, AM_Clamp, AM_Clamp, AM_Clamp>::GetRHI();

    PassParameters->InputTexture = SceneColor.Texture;
    //PassParameters->SceneTextures = SceneTextures;
    //PassParameters->View = View.ViewUniformBuffer;
    PassParameters->RenderTargets[0] = Output.GetRenderTargetBinding();

    // 4. Fetch the compiled Global Shader
    auto shaderMap = GetGlobalShaderMap(View.GetFeatureLevel());
    TShaderMapRef<FTestShader> PixelShader(shaderMap);
    // 5. Submit the Fullscreen Draw pass to the Render Dependency Graph
    FPixelShaderUtils::AddFullscreenPass(
        GraphBuilder,
        shaderMap,
        FRDGEventName(TEXT("My Custom Global Shader Pass")),
        PixelShader,
        PassParameters,
        Output.ViewRect
    );

    // Pass the modified image down the pipeline
    return MoveTemp(Output);
}