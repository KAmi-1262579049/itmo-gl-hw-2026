#version 330 core
in vec2 uv;out float ao;
uniform sampler2D depthTex, normalTex;
uniform mat4 projection, invProjection;
uniform vec3 kernel[64];uniform int samples;uniform float radius,bias;
vec3 reconstruct(vec2 u,float d){vec4 p=invProjection*vec4(u*2-1,d*2-1,1);return p.xyz/p.w;}
void main(){float d=texture(depthTex,uv).r;if(d>=1){ao=1;return;}vec3 p=reconstruct(uv,d),n=normalize(texture(normalTex,uv).xyz);float angle=6.283185*fract(sin(dot(gl_FragCoord.xy,vec2(12.9898,78.233)))*43758.5453);vec3 r=vec3(cos(angle),sin(angle),0);vec3 t=r-n*dot(r,n);if(length(t)<0.001)t=cross(n,vec3(0,0,1));t=normalize(t);mat3 basis=mat3(t,cross(n,t),n);float occ=0;for(int i=0;i<64;i++){if(i>=samples)break;vec3 s=p+basis*kernel[i]*radius;vec4 clip=projection*vec4(s,1);if(clip.w<=0)continue;vec2 u=clip.xy/clip.w*0.5+0.5;if(any(lessThan(u,vec2(0)))||any(greaterThan(u,vec2(1))))continue;float sd=texture(depthTex,u).r;if(sd>=1)continue;float z=reconstruct(u,sd).z;occ+=step(s.z+bias,z)*smoothstep(0,1,radius/max(abs(p.z-z),0.0001));}ao=clamp(1-occ/float(samples),0,1);}
