#pragma once
#include "GlobalShader.h"

// #include "DataDrivenShaderPlatformInfo.h"
#include "SceneTexturesConfig.h"
#include "ShaderParameterStruct.h"
// #include "PostProcess/PostProcessInputs.h"


BEGIN_SHADER_PARAMETER_STRUCT(FColourExtractParams, )

    SHADER_PARAMETER(float, Time)
    SHADER_PARAMETER(FVector2f, Resolution)

    SHADER_PARAMETER_RDG_TEXTURE(Texture2D, InputTexture)
    SHADER_PARAMETER_SAMPLER(SamplerState, InputSampler)

    //SHADER_PARAMETER_STRUCT_REF(FViewUniformShaderParameters, View)
    //SHADER_PARAMETER_STRUCT_INCLUDE(FSceneTextureShaderParameters, SceneTextures)

    RENDER_TARGET_BINDING_SLOTS()
END_SHADER_PARAMETER_STRUCT()


class FTestShader : public FGlobalShader
{
    DECLARE_EXPORTED_SHADER_TYPE(FTestShader, Global, );
    using FParameters = FColourExtractParams;
    SHADER_USE_PARAMETER_STRUCT(FTestShader, FGlobalShader);

    
public:
    // Ties this class to the Unreal shader system
    

    static bool ShouldCompilePermutation(const FGlobalShaderPermutationParameters& Parameters)
    {
        // Only compile this for PC / Console (Skip mobile if you want)
        return IsFeatureLevelSupported(Parameters.Platform, ERHIFeatureLevel::SM5);
    }

    static void ModifyCompilationEnvironment(const FGlobalShaderPermutationParameters& Parameters, FShaderCompilerEnvironment& OutEnvironment)
    {
        FGlobalShader::ModifyCompilationEnvironment(Parameters, OutEnvironment);

        // When changing this, you may need to change something in the shader for it to take effect
        // A simple comment with a bit of gibberish seems to be enough
        SET_SHADER_DEFINE(OutEnvironment, USE_UNLIT_SCENE_COLOUR, 0);
        // Can also be done this way
        //OutEnvironment.SetDefine(TEXT("USE_UNLIT_SCENE_COLOUR"), 0);
    }
};