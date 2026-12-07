//[vertex]
layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aUv;

out vec2 TexCoords;

void main()
{
    gl_Position = vec4(aPos.x, aPos.y, 0.0, 1.0);
    TexCoords = aUv;
}

//[fragment]
layout (location = 0) out vec3 final_color;

in vec2 TexCoords;

uniform sampler2D gPos;
uniform sampler2D gNormal;
uniform sampler2D gSurfaceNormal;
uniform sampler2D gAlbedo;
uniform sampler2D gEmissive;
uniform sampler2D dpeth_framebuffer;
uniform sampler2D gRoughnessMetallicAo;
uniform sampler2D light_pass_result;
uniform usampler2D gRenderFlags;


uniform sampler2D direct_light_map_texture;
layout (std140, binding = 1) uniform DIRECT_LIGHT_UNIFORMS
{
    vec3 direct_light_direction;
    float direct_light_intensity;
    vec3 direct_light_color;
    float direct_light_light_angle;
    mat4 direct_light_light_space_matrix;
};

uniform vec3 cameraPosWs;


#define PI 3.14159265359

#define AO_METHOD_SKYBOX

float bias = 0.001;

float random(vec2 st, float seed) {
    return clamp(fract(sin(dot(st.xy,
                               vec2(12.9898, 78.233))) *
                       seed), 0.0, 1.0);
}


vec2 random_vector(vec2 st) {
    return normalize(vec2(
                     random(st * 3, 438.5453123f), random(st, 13.53f)
                     ));
}


//post processing

float kernel[9] = float[](
1.0 / 16, 2.0 / 16, 1.0 / 16,
2.0 / 16, 4.0 / 16, 2.0 / 16,
1.0 / 16, 2.0 / 16, 1.0 / 16
);

#ifdef AO_METHOD_SKYBOX

vec3 get_ao_color(vec3 world_pos, vec3 world_normal) {
    return vec3(50.0 / 255.0, 156.0 / 255.0, 250.0 / 255.0) * 0.2f;
}
#else
//default AO color
vec3 get_ao_color(vec3 world_pos, vec3 world_normal) {
    return vec3(80.0 / 255.0, 156.0 / 255.0, 250.0 / 255.0) * 0.3f;
}
#endif


//lightmapping



bool is_inside_shadow_map_frustum(vec3 vertexPosWs) {
    vec4 frag_in_light_space = direct_light_light_space_matrix * vec4(vertexPosWs, 1.0);
    vec3 projCoords = frag_in_light_space.xyz / frag_in_light_space.w;
    projCoords = projCoords * 0.5 + 0.5;
    return (projCoords.x > 0 && projCoords.y > 0 && projCoords.x < 1 && projCoords.y < 1);
}


vec3 get_random_tangent(vec3 normal) {
    vec3 helper = abs(normal.x) > 0.9 ? vec3(0, 1, 0) : vec3(1, 0, 0);
    return normalize(cross(normal, helper));
}

float hash31(vec3 p) {
    // change constants to taste
    const vec3 k = vec3(0.3183099, 0.3678794, 0.1428571);
    p = fract(p * k);
    p += dot(p, p.yzx + 19.19);
    return fract(p.x * p.y * p.z);
}

vec2 hash32(vec3 p) {
    const vec3 k = vec3(0.5183099, 0.3678794, 0.1428571);
    p = fract(p * k);
    p += dot(p, p.yzx + 19.19);
    return fract(vec2(
                 p.x * p.z,
                 p.y * p.z
                 ));
}
vec3 hash33(vec3 p) {
    const vec3 k = vec3(0.9183099, 0.3678794, 0.1428571);
    p = fract(p * k);
    p += dot(p, p.yzx + 19.19);
    return fract(vec3(
                 p.x * p.y,
                 p.y * p.z,
                 p.z * p.x
                 ));
}

float shadow_map_lookup(float pixel_depth, vec2 uv, vec2 offset, float lod) {
    float shadow_depth = textureLod(direct_light_map_texture, uv + offset, lod).r;
    return (pixel_depth - shadow_depth - bias <= 0) ? 0.0 : 1.0;
}

float shadow_map_lookup_pcf(vec3 vertexPosWs) {
    vec4 frag_in_light_space = direct_light_light_space_matrix * vec4(vertexPosWs, 1.0);
    vec3 projCoords = frag_in_light_space.xyz / frag_in_light_space.w;
    projCoords = projCoords * 0.5 + 0.5;
    
    ivec2 size_shadow_map  = textureSize(direct_light_map_texture,0);
    vec2 shadow_map_uv_scale = vec2(1.0)/vec2(size_shadow_map) * 0.4;
    
    float sum = 0.0;
    float x, y;
    const int amount = 16;

    for (y = -1.5; y <= 1.5; y += 1.0)
    {
        for (x = -1.5; x <= 1.5; x += 1.0) {
            sum += shadow_map_lookup(projCoords.z, projCoords.xy, vec2(x,y) * shadow_map_uv_scale, 0.0);
        }
    }

    return sum / float(amount);
}


float in_light_map_shadow(vec3 vertexPosWs) {
    vec4 frag_in_light_space = direct_light_light_space_matrix * vec4(vertexPosWs, 1.0);
    vec3 projCoords = frag_in_light_space.xyz / frag_in_light_space.w;
    projCoords = projCoords * 0.5 + 0.5;

    //sample light map

    float pcfDepth = texture(direct_light_map_texture, projCoords.xy,0.0).r;
    if (pcfDepth == 1) return 0;
    float currentDepth = projCoords.z;

    if (currentDepth - pcfDepth - bias <= 0) return 0;
    return 1.0;
}


float random_shadow_samples(vec3 vertexPosWs, vec3 normalWs, float radius) {
    const int amount = 16;

    vec3 tangent = get_random_tangent(normalWs);
    vec3 bitangent = cross(normalWs, tangent);
    float sum = 0.0;

    #pragma unroll
    for (int i = 0; i <= amount; i++) {
        //generate random samples in ws 
        vec2 random_vec = normalize(hash32(vertexPosWs * float(i)));
        random_vec *= hash31(vertexPosWs * float(i) * amount) * radius;
        vec3 sampling_pos = vertexPosWs + tangent * random_vec.x + bitangent * random_vec.y;
        
        sum+=in_light_map_shadow(sampling_pos);
    }

    return sum/float(amount);
}

float get_shadow(vec3 vertexPosWs, vec3 normalWs) {
    //return in_light_map_shadow(vertexPosWs);
    return random_shadow_samples(vertexPosWs,normalWs, 0.4);
}



/////////////////
//from https://learnopengl.com/PBR/Theory
float DistributionGGX(vec3 N, vec3 H, float a)
{
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0);
    float NdotH2 = NdotH * NdotH;

    float nom = a2;
    float denom = (NdotH2 * (a2 - 1.0) + 1.0);
    denom = PI * denom * denom;

    return nom / denom;
}

float GeometrySchlickGGX(float NdotV, float k)
{
    float nom = NdotV;
    float denom = NdotV * (1.0 - k) + k;

    return nom / denom;
}

float GeometrySmith(vec3 N, vec3 V, vec3 L, float k)
{
    float NdotV = max(dot(N, V), 0.0);
    float NdotL = max(dot(N, L), 0.0);
    float ggx1 = GeometrySchlickGGX(NdotV, k);
    float ggx2 = GeometrySchlickGGX(NdotL, k);

    return ggx1 * ggx2;
}

vec3 fresnelSchlick(float cosTheta, vec3 F0)
{
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

vec3 calculate_pbr_lighting(vec3 WorldPos, vec3 Normal, vec3 albedo, float roughness, float metallic, float ao, vec3 emissive, vec3 SurfaceNormal) {
    vec3 N = normalize(Normal);
    vec3 V = normalize(cameraPosWs - WorldPos);

    vec3 F0 = vec3(0.04);
    F0 = mix(F0, albedo, metallic);

    // reflectance equation
    vec3 Lo = vec3(0.0);

    // calculate per-light radiance
    vec3 L = normalize(direct_light_direction);
    vec3 H = normalize(V + L);
    vec3 radiance = direct_light_color * direct_light_intensity;

    //calcualte shadows
    float in_light = float(dot(Normal, L) > 0)
    * 1.0 - get_shadow(WorldPos,SurfaceNormal);

    radiance *= in_light;

    // cook-torrance brdf
    float NDF = DistributionGGX(N, H, roughness);
    float G = GeometrySmith(N, V, L, roughness);
    vec3 F = fresnelSchlick(max(dot(H, V), 0.0), F0);

    vec3 kS = F;
    vec3 kD = vec3(1.0) - kS;
    kD *= 1.0 - metallic;

    vec3 numerator = F * NDF * G;
    float denominator = max(dot(N, V), 0.0) * max(dot(N, L), 0.0) + 0.0001;
    vec3 specular = numerator / denominator;

    // add to outgoing radiance Lo
    float NdotL = max(dot(N, L), 0.0);
    Lo += max(kD * albedo / PI + specular, 0.0) * radiance * NdotL;


    vec3 ambient = get_ao_color(WorldPos, Normal) * ao * albedo;
    vec3 color = ambient + Lo + emissive;
    return vec3(color);
}

void main()
{

    //vec2 TexCoords_scaled = TexCoords * vec2(2.0f); 
    vec2 TexCoords_scaled = TexCoords;

    vec3 albedo = texture(gAlbedo, TexCoords_scaled).rgb;
    vec3 normal_ws = vec3(texture(gNormal, TexCoords_scaled));
    vec3 surface_normal_ws = vec3(texture(gSurfaceNormal, TexCoords_scaled));
    vec3 pos_ws = vec3(texture(gPos, TexCoords_scaled));
    vec3 emissive = vec3(texture(gEmissive, TexCoords_scaled));
    vec3 RoughnessMetallicAo = vec3(texture(gRoughnessMetallicAo, TexCoords_scaled));
    float depth = texture(dpeth_framebuffer, TexCoords_scaled).x;
    uint flags = texture(gRenderFlags, TexCoords_scaled).r;
    final_color = calculate_pbr_lighting(pos_ws, normal_ws, albedo, RoughnessMetallicAo.x, RoughnessMetallicAo.y, RoughnessMetallicAo.z, emissive, surface_normal_ws);

}