#version 330 core
in vec3 normalV;in vec3 positionV;in vec3 worldV;
layout(location=0) out vec4 directColor;
layout(location=1) out vec4 ambientColor;
layout(location=2) out vec4 normalOut;
in vec3 colorV;
uniform bool useVertexColor;
uniform vec3 color, lightDir, spotPos, spotDir;
uniform float directional, spot, shininess, cone, morph;
vec3 phong(vec3 base,vec3 N,vec3 L,vec3 V){float d=max(dot(N,L),0);float s=d>0?pow(max(dot(reflect(-L,N),V),0),shininess):0;return base*d+vec3(0.55)*s;}
void main(){
 vec3 N=normalize(normalV),V=normalize(-positionV),base=color;
 if(useVertexColor) base=colorV;
 vec3 delta=spotPos-positionV;float dist=length(delta);vec3 L=normalize(delta);
 float c=smoothstep(cos(radians(cone)),cos(radians(cone*.75)),dot(-L,normalize(spotDir)));
 directColor=vec4(phong(base,N,normalize(-lightDir),V)*directional*vec3(.78,.88,1.0)+phong(base,N,L,V)*spot*c/(1+.07*dist*dist)*vec3(1.0,.76,.48),1);
 ambientColor=vec4(base*.30,1);normalOut=vec4(N,1);
}
