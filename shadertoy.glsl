void mainImage( out vec4 fragColor, in vec2 fragCoord )
{
    vec2 uv = (fragCoord/iResolution.xy)*2.0 - 1.0;
    
    float c_r = uv.x;
    float c_i = uv.y;
    float re = 0.0;
    float im = 0.0;
    
    for(int n=0; n<100; n++) {
        float re_tmp = pow(re,2.0)-pow(im,2.0) + c_r;
        im = 2.0 * re * im + c_i;
        re = re_tmp;
    }
    float m = sqrt(pow(re,2.0) + pow(im,2.0));
    m = min(m, 2.0) * 0.5;
    vec3 col = vec3(m,m,m);

    fragColor = vec4(col,1.0);
}
