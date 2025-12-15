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
    // ndc.x *= resolution.x / resolution.y;
    vec2 c = ndc / zoom + origin;    

    vec3 col = vec3(0.0,0.0,0.0);
    float re = 0.0;
    float im = 0.0;
    for(int i = 1; i <= 5000; i *= 2){
        re = 0.0; im = 0.0;
        for(int n=0; n<i; n++) {
            float re_tmp = pow(re,2.0)-pow(im,2.0) + c.x;
            im = 2.0 * re * im + c.y;
            re = re_tmp;
        }
        float m = sqrt(pow(re,2.0) + pow(im,2.0));
        m = min(1000, m);
        float v = log(log(m)) / 7.0;
        float v2 = exp(-1*sqrt(m/100.0));
        col = col + vec3(v2,v,v);

        if(m <= 2.0) { 
            col = vec3(0.0,0.0,0.0);
        }
    }

    frag_color = vec4(col,1.0);
}

