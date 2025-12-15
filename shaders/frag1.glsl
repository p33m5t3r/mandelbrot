#version 410

uniform vec2 resolution;
uniform vec2 origin;
uniform vec2 zoom_xy;
out vec4 frag_color;

void main() {
    // vec2 origin = vec2(-0.10, 0.0);
    float zoom = zoom_xy.x;
    // vec2 origin = vec2(-0.60, 0.0);
    // float zoom = 2.5;

    vec2 ndc = (gl_FragCoord.xy / resolution - 0.5) * 2.0;
    ndc.x *= resolution.x / resolution.y;
    vec2 c = ndc / zoom + origin;    

    vec3 col = vec3(0.0,0.0,0.0);
    float re = 0.0;
    float im = 0.0;
    int max_iter = 1000;
    int iter = 0;
    float avg_delta = 0.0;
    vec2 prev = c;
    while (re * re + im * im <= 4 && iter < max_iter) {
        float re_tmp = pow(re,2.0)-pow(im,2.0) + c.x;
        im = 2.0 * re * im + c.y;
        re = re_tmp;
        iter++;
        avg_delta += length(c - prev);
        prev = vec2(re, im);
    }
    avg_delta = 0.2 / (avg_delta / iter);
    float r = 0.2 * sin(length(vec2(re,im)));
    float g = pow(avg_delta, 2.0);
    float b = pow(avg_delta, 1.0);

    // col = col + vec3(0.0,0.0,sin(length(vec2(re,im))));
    col = col + vec3(r,g,b);
    if(iter == max_iter) {
        col = vec3(0.0,0.0,0.0);
    }
    
    frag_color = vec4(col,1.0);
}

