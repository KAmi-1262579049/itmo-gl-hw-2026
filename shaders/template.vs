#version 330 core
layout(location=0) in vec3 norm;
layout(location=1) in vec3 pos;
layout(location=2) in vec3 vertexColor;
out vec3 colorV;
uniform mat4 model, view, projection, trs;
uniform float morph;
out vec3 normalV;
out vec3 positionV;
out vec3 worldV;
vec3 sphere(vec3 p){vec3 q=p*p;return p*sqrt(max(vec3(0),vec3(1)-0.5*(q.yzx+q.zxy)+q.yzx*q.zxy/3.0));}
void main(){
 colorV=vertexColor; vec3 p=pos; vec3 n=norm;
 if(morph>0.0){
 p=mix(pos,sphere(pos),morph);
 vec3 a=normalize(cross(norm,abs(norm.y)>0.9?vec3(1,0,0):vec3(0,1,0))); vec3 b=cross(norm,a);
 vec3 da=mix(a,(sphere(pos+a*0.001)-sphere(pos-a*0.001))/0.002,morph);
 vec3 db=mix(b,(sphere(pos+b*0.001)-sphere(pos-b*0.001))/0.002,morph);
 n=normalize(cross(da,db));}
 worldV=(model*trs*vec4(p,1)).xyz; mat4 mv=view*model*trs; positionV=(mv*vec4(p,1)).xyz;normalV=mat3(transpose(inverse(mv)))*n;gl_Position=projection*vec4(positionV,1);
}
