#version 410

uniform vec2 resolution;
uniform vec2 origin;
uniform vec2 zoom_xy;
out vec4 frag_color;

void main() {
  vec2 ndc = (gl_FragCoord.xy / resolution - 0.5) * 2.0;
  ndc.x *= resolution.x / resolution.y;
  vec2 c = ndc / zoom_xy.x + origin;  // Fixed: zoom_xy.x not zoom

  vec2 z = vec2(0.0, 0.0);
  int iter = 0;
  int max_iter = 1024;

  for(iter = 0; iter < max_iter; iter++) {
      // Complex square manually: (a+bi)^2 = (a²-b²) + 2abi
      float real = z.x * z.x - z.y * z.y + c.x;
      float imag = 2.0 * z.x * z.y + c.y;
      z = vec2(real, imag);

      if(dot(z, z) > 4.0) break;
  }

  // Simple banded coloring
  if(iter == max_iter) {
      frag_color = vec4(0.0, 0.0, 0.0, 1.0);  // Black for set interior
  } else {
      // Bands every 16 iterations
      float bands = mod(float(iter), 16.0) / 16.0;
      frag_color = vec4(bands, bands * 0.7, bands * 0.4, 1.0);
  }
}
