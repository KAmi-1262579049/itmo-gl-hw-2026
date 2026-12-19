#version 330 core
in vec2 coordinate;
out vec4 out_col;
uniform vec2 center;
uniform float span;
uniform float aspect;
uniform int iterations;
uniform float palette;
void main() {
    vec2 c = center + coordinate * vec2(aspect, 1.0) * span * 0.5;
    vec2 z = vec2(0.0);
    for (int i = 0; i < iterations; ++i) {
        z = vec2(z.x*z.x-z.y*z.y, 2.0*z.x*z.y) + c;
        if (dot(z,z) > 256.0) {
            float n = float(i) + 1.0 - log2(log2(length(z)));
            float t = max(n, 0.0);
            vec3 peach = mix(vec3(1.0,0.65,0.53), vec3(0.35,0.75,1.0), palette);
            vec3 dark = vec3(0.045,0.015,0.12);
            vec3 gold = mix(vec3(1.0,0.58,0.04), vec3(0.3,0.9,1.0), palette);
            vec3 color = mix(peach, dark, 1.0-exp(-t*0.085));
            color = mix(color, gold, pow(0.5+0.5*cos(t*0.27), 9.0)*(1.0-exp(-t*0.04)));
            out_col = vec4(color,1.0);
            return;
        }
    }
    out_col = vec4(0.0,0.0,0.0,1.0);
}
