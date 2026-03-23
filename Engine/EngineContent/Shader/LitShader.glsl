[vertex]

void main_u() {
}

[fragment]

#ifdef __ENGINE_ALBEDO_TEXTURE
uniform sampler2D _ENGINE_ALBEDO_TEXTURE_SAMPLER;
#endif

#ifdef __ENGINE_NORMAL_TEXTURE
uniform sampler2D _ENGINE_NORMAL_TEXTURE_SAMPLER;
#endif

#ifdef __ENGINE_EMISSIVE_TEXTURE
uniform sampler2D _ENGINE_EMISSIVE_TEXTURE_SAMPLER;
#endif

#ifdef __ENGINE_ROUGHNESS_TEXTURE
uniform sampler2D _ENGINE_ROUGHNESS_TEXTURE_SAMPLER;
#endif

#ifdef __ENGINE_METALLIC_TEXTURE
uniform sampler2D _ENGINE_METALLIC_TEXTURE_SAMPLER;
#endif

#ifdef __ENGINE_AO_TEXTURE
uniform sampler2D _ENGINE_AO_TEXTURE_SAMPLER;
#endif

void main_u() {

    //define defualt values 
    gNormal = vec3(0.0,0.0,0.0);
    gEmissive = vec3(0.0,0.0,0.0);
    gAlbedoSpec = vec4(0.0,0.0,0.0,0.0);
    gRoughnessMetallicAo = vec4(0.0,0.0,0.0,0.0);

    vec2 uv_scaled = uv;
    #ifdef __ENGINE_UV_SCALE_VALUE
    uv_scaled = uv*__ENGINE_UV_SCALE_VALUE;
    #endif

    //albedo
    #ifdef __ENGINE_ALBEDO_VALUE
    gAlbedoSpec.xyz = __ENGINE_ALBEDO_VALUE;
    #endif

    #ifdef __ENGINE_ALBEDO_TEXTURE
    gAlbedoSpec.xyz = vec3(texture(_ENGINE_ALBEDO_TEXTURE_SAMPLER, uv_scaled));
    #endif

    //normal
    #ifdef __ENGINE_NORMAL_VALUE
    gNormal = __ENGINE_NORMAL_VALUE;
    #endif

    #ifdef __ENGINE_NORMAL_TEXTURE
    gNormal.xyz = vec3(texture(_ENGINE_NORMAL_TEXTURE_SAMPLER, uv_scaled));
    #endif

    //emissive 
    #ifdef __ENGINE_EMISSIVE_VALUE
    gEmissive = __ENGINE_EMISSIVE_VALUE;
    #endif

    #ifdef __ENGINE_EMISSIVE_TEXTURE
    gEmissive.xyz = vec3(texture(_ENGINE_EMISSIVE_TEXTURE_SAMPLER, uv_scaled));
    #endif

    //roughness 
    #ifdef __ENGINE_ROUGHNESS_VALUE
    gRoughnessMetallicAo.x = __ENGINE_ROUGHNESS_VALUE;
    #endif

    #ifdef __ENGINE_ROUGHNESS_TEXTURE
    gRoughnessMetallicAo.x = texture(_ENGINE_ROUGHNESS_TEXTURE_SAMPLER, uv_scaled).x;
    #endif

    //metallic 
    #ifdef __ENGINE_METALLIC_VALUE
    gRoughnessMetallicAo.y = __ENGINE_METALLIC_VALUE;
    #endif

    #ifdef __ENGINE_METALLIC_TEXTURE
    gRoughnessMetallicAo.y = texture(_ENGINE_METALLIC_TEXTURE_SAMPLER, uv_scaled).y;
    #endif

    //ambient occlusion 
    #ifdef __ENGINE_AO_VALUE
    gRoughnessMetallicAo.z = __ENGINE_AO_VALUE;
    #endif

    #ifdef __ENGINE_AO_TEXTURE
    gRoughnessMetallicAo.z = texture(_ENGINE_AO_TEXTURE_SAMPLER, uv_scaled).z;
    #endif
}