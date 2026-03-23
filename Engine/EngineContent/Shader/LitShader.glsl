[vertex]

void main_u() {
}

[fragment]

void main_u() {

    //define defualt values 
    gNormal = vec3(0.0,0.0,0.0);
    gEmissive = vec3(0.0,0.0,0.0);
    gAlbedoSpec = vec4(0.0,0.0,0.0,0.0);
    gRoughnessMetallicAo = vec4(0.0,0.0,0.0,0.0);

    //albedo
    #ifdef __ENGINE_ALBEDO_VALUE
    gAlbedoSpec.xyz = __ENGINE_ALBEDO_VALUE;
    #endif

    //normal
    #ifdef __ENGINE_NORMAL_VALUE
    gNormal = __ENGINE_NORMAL_VALUE;
    #endif

    //emissive 
    #ifdef __ENGINE_EMISSIVE_VALUE
    gEmissive = __ENGINE_EMISSIVE_VALUE;
    #endif

    //roughness 
    #ifdef __ENGINE_ROUGHNESS_VALUE
    gRoughnessMetallicAo.x = __ENGINE_ROUGHNESS_VALUE;
    #endif

    //metallic 
    #ifdef __ENGINE_METALLIC_VALUE
    gRoughnessMetallicAo.y = __ENGINE_METALLIC_VALUE;
    #endif

    //ambient occlusion 
    #ifdef __ENGINE_AO_VALUE
    gRoughnessMetallicAo.z = __ENGINE_AO_VALUE;
    #endif

}