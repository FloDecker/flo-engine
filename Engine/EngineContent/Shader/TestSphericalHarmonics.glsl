//[vertex]
out vec3 local_pos;
void main_u() {
    local_pos = aPos;
}

//[fragment]
in vec3 local_pos;
#define PI 3.14159265359
#define RECIP_PI 0.3183098861837697


#define SH_BASE_3


#ifdef SH_BASE_3 
#define SH_BASE 3
#define NR_BASIS_FUNCTIONS 16
#endif

#ifdef SH_BASE_2 
#define SH_BASE 2
#define NR_BASIS_FUNCTIONS 9
#endif

#ifdef SH_BASE_1 
#define SH_BASE 1
#define NR_BASIS_FUNCTIONS 4
#endif



//Constants for basis functions 
//Adapted from https://gpfault.net/posts/sph.html

const float[10] C = float[10](
    sqrt(RECIP_PI) * 0.5,
    sqrt(3 * RECIP_PI) * 0.5,
    sqrt(15 * RECIP_PI) * 0.5,
    sqrt(5 * RECIP_PI) * 0.25,
    sqrt(15 * RECIP_PI) * 0.25,
    sqrt(70 * RECIP_PI) * 0.125,
    sqrt(105 * RECIP_PI) * 0.5,
    sqrt(42 * RECIP_PI) * 0.125,
    sqrt(7 * RECIP_PI) * 0.25,
    sqrt(105 * RECIP_PI) * 0.25
);

// SH basis functions up to degree l=3. 
// Source for SH basis function definitions:

float y00(vec3 coord) { return C[0]; }
float y_11(vec3 coord) { return C[1] * coord.y; }
float y01(vec3 coord) { return C[1] * coord.z; }
float y11(vec3 coord) { return C[1] * coord.x; }
float y_22(vec3 coord) { return C[2] * coord.y * coord.x; }
float y_12(vec3 coord) { return C[2] * coord.y * coord.z; }
float y02(vec3 coord) { return C[3] * (3 * coord.z * coord.z - 1.0); }
float y12(vec3 coord) { return C[2] * coord.x * coord.z; }
float y22(vec3 coord) { return C[4] * (coord.x*coord.x - coord.y*coord.y); }
float y_33(vec3 coord) { return C[5] * coord.y * (3*coord.x*coord.x - coord.y*coord.y); }
float y_23(vec3 coord) { return C[6] * coord.z * (coord.y*coord.x); }
float y_13(vec3 coord) { return C[7] * coord.y * (5*coord.z*coord.z -1); }
float y03(vec3 coord) { return C[8] * coord.z * (5*coord.z*coord.z - 3); }
float y13(vec3 coord) { return C[7] * coord.x * (5 * coord.z * coord.z - 1); }
float y23(vec3 coord) { return C[9] * coord.z * (coord.x*coord.x - coord.y*coord.y); }
float y33(vec3 coord) { return C[5] * coord.x * (coord.x*coord.x - 3*coord.y*coord.y); }


float[NR_BASIS_FUNCTIONS] eval_sh_basis(vec3 direction) {
    return float[NR_BASIS_FUNCTIONS] (
    y00(direction),
    y_11(direction),
    y01(direction),
    y11(direction)
    #if SH_BASE == 2 || SH_BASE == 3
    ,y_22(direction), // l = 2
    y_12(direction),
    y02(direction),
    y12(direction),
    y22(direction)
    #endif
    #if SH_BASE == 3
    ,y_33(direction), // l = 3
    y_23(direction),
    y_13(direction),
    y03(direction),
    y13(direction),
    y23(direction),
    y33(direction)
    #endif
);
}

void scale_sh_basis(float scale, inout float[NR_BASIS_FUNCTIONS] basis) {
    basis[0]*=scale;
    basis[1]*=scale;
    basis[2]*=scale;
    basis[3]*=scale;
#if SH_BASE == 2 || SH_BASE == 3
    basis[4]*=scale;
    basis[5]*=scale;
    basis[6]*=scale;
    basis[7]*=scale;
    basis[8]*=scale;
#endif
#if SH_BASE == 3
    basis[9]*=scale;
    basis[10]*=scale;
    basis[11]*=scale;
    basis[12]*=scale;
    basis[13]*=scale;
    basis[14]*=scale;
    basis[15]*=scale;
#endif
}

void add_sh_basis(float[NR_BASIS_FUNCTIONS] basis_a,float[NR_BASIS_FUNCTIONS] basis_b) {
    float [NR_BASIS_FUNCTIONS] result;
    result[0]=basis_a[0]+basis_b[0];
    result[1]=basis_a[1]+basis_b[1];
    result[2]=basis_a[2]+basis_b[2];
    result[3]=basis_a[3]+basis_b[3];
#if SH_BASE == 2 || SH_BASE == 3
    result[4]=basis_a[4]+basis_b[4];
    result[5]=basis_a[5]+basis_b[5];
    result[6]=basis_a[6]+basis_b[6];
    result[7]=basis_a[7]+basis_b[7];
    result[8]=basis_a[8]+basis_b[8];
#endif
#if SH_BASE == 3
    result[9]=basis_a[9]+basis_b[9];
    result[10]=basis_a[10]+basis_b[10];
    result[11]=basis_a[11]+basis_b[11];
    result[12]=basis_a[12]+basis_b[12];
    result[13]=basis_a[13]+basis_b[13];
    result[14]=basis_a[14]+basis_b[14];
    result[15]=basis_a[15]+basis_b[15];
#endif
}

vec2 cartesian_to_spherical_uniform(vec3 pos_on_unit_sphere) {
    pos_on_unit_sphere = normalize(pos_on_unit_sphere);
    
    float horizontal;
    float vertical;
    
    horizontal = acos(pos_on_unit_sphere.z);
    //no division needed since pos is length(pos_on_unit_sphere) = 1

    vertical = sign(pos_on_unit_sphere.y) * 
        acos(pos_on_unit_sphere.x/
             sqrt(
                 pos_on_unit_sphere.x * pos_on_unit_sphere.x+
                 pos_on_unit_sphere.y * pos_on_unit_sphere.y
             )
        );
    
    return vec2(horizontal,vertical);
}

void main_u() {
    vec2 cart = cartesian_to_spherical_uniform(local_pos);
    gAlbedoSpec = vec4(1.0,1,1.0,1);
    vec3 local_normalized = normalize(local_pos);
    float[NR_BASIS_FUNCTIONS] sh_basis = eval_sh_basis(local_normalized);
    scale_sh_basis(10.0f,sh_basis);
    gEmissive = vec3(sh_basis[1])*2.0;
} 