
#include <stdio.h>
#include <stdlib.h>

#define SOKOL_GLCORE
#include "sokol_gfx.h"
#include "sokol_app.h"
#include "sokol_glue.h"
#include "sokol_time.h"

const char* VERT_SHD = "shaders/vert.glsl";
const char* FRAG_SHD = "shaders/frag.glsl";

const float vertices[] = {
        // positions 
        -1.0f,  1.0f, // top left
         1.0f,  1.0f, // top right
         1.0f, -1.0f, // bottom right
        -1.0f, -1.0f, // bottom left
};
const uint16_t quad_indices[] = {
    0, 2, 3, // left bottom triangle
    0, 1, 2, // right top triangle
};

// required: sizeof(render_params_t) % 16 == 0
typedef struct {
    float resolution[2];
    float origin[2];
    float zoom_xy[2];
    float pad[2];
} render_params_t;

// things we care to track for debugging but dont want to bother padding
typedef struct {
    double frame_time_ms;
    int shader_status; // was last loaded shader ok?
} render_stats_t;

render_stats_t render_stats = {
    .frame_time_ms = 0.0,
    .shader_status = 0,
};

render_params_t render_params = {
    .resolution = {0.0,0.0},
    .origin = {0.0,0.0},
    .zoom_xy = {1.0,1.0},
};

typedef struct {
    int reload_flag;
    sg_shader shd;
    sg_pipeline pip;
    sg_bindings bind;
} State;

State state = {
    .reload_flag = true,
};

char* read_file(const char* fp) {
    FILE* f = fopen(fp, "r");
    fseek(f, 0L, SEEK_END);
    int file_len = ftell(f);
    fseek(f, 0L, 0);
    
    char* buf = malloc(file_len + 1);
    (void)fread(buf, 1, file_len, f);
    fclose(f);

    buf[file_len] = '\0';
    return buf;
}

// builds shader into global pipeline; returns 0 on success
int build_pipeline(const char* vert_fp, const char* frag_fp) {
    char* vert_src = read_file(vert_fp);
    char* frag_src = read_file(frag_fp);
    sg_shader shd = sg_make_shader(&(sg_shader_desc){
        .uniform_blocks[0] = {
            .stage = SG_SHADERSTAGE_FRAGMENT,
            .size = sizeof(render_params_t),
            .layout = SG_UNIFORMLAYOUT_STD140,
            .glsl_uniforms[0] = {
                .type = SG_UNIFORMTYPE_FLOAT2,
                .glsl_name = "resolution",
                .array_count = 1
            },
            .glsl_uniforms[1] = {
                .type = SG_UNIFORMTYPE_FLOAT2,
                .glsl_name = "origin",
                .array_count = 1
            },
            .glsl_uniforms[2] = {
                .type = SG_UNIFORMTYPE_FLOAT2,
                .glsl_name = "zoom_xy",
                .array_count = 1
            }
        },
        .vertex_func.source = vert_src,
        .fragment_func.source = frag_src,
    });
    free(vert_src);
    free(frag_src);

    // if shader fails to compile, return early
    if (sg_query_shader_state(shd) != SG_RESOURCESTATE_VALID) {
        sg_destroy_shader(shd);
        return -1;
    }

    // free old shaders, set globally
    if (state.shd.id) {
        sg_destroy_shader(state.shd);
    }
    state.shd = shd;

    // free old pipeline, set globally
    if (state.pip.id) {
        sg_destroy_pipeline(state.pip);
    }
    state.pip = sg_make_pipeline(&(sg_pipeline_desc){
        .shader = shd,
        .index_type = SG_INDEXTYPE_UINT16,
        .layout = {
            .attrs = {
                [0].format=SG_VERTEXFORMAT_FLOAT2,
            }
        }
    });

    return 0;
}

void init_cb(void){
    stm_setup(); // set up time
    sg_setup(&(sg_desc){
        .environment = sglue_environment(),
    });

    // put vertices into resource buffer
    sg_buffer vbuf = sg_make_buffer(&(sg_buffer_desc){
        .data = SG_RANGE(vertices)
    });
    sg_buffer ibuf = sg_make_buffer(&(sg_buffer_desc){
        .usage = {
            .index_buffer = true,
        },
        .data = SG_RANGE(quad_indices),
    });
    state.bind = (sg_bindings){
        .vertex_buffers[0] = vbuf,
        .index_buffer = ibuf,
    };

    build_pipeline(VERT_SHD, FRAG_SHD);

    render_params.resolution[0] = sapp_widthf();
    render_params.resolution[1] = sapp_heightf();
}

void print_stats() {
    float origin_x = render_params.origin[0];
    float origin_y = render_params.origin[1];
    float view_w = 2.0f / render_params.zoom_xy[0];
    float aspect = render_params.resolution[0] / render_params.resolution[1];
    float view_h = view_w / aspect;
    printf("\033[2J\033[H");
    printf("frame count: %ld\n", sapp_frame_count());
    printf("frame time: %.4fms\n", render_stats.frame_time_ms);
    printf("shader status: %d\n", render_stats.shader_status);
    printf("frame dimensions: %.0fx%0.f\n", 
           render_params.resolution[0],
           render_params.resolution[1]);
    printf("zoom level: %.2e\n", render_params.zoom_xy[0]);
    printf("origin: (%.15f, %.15f)\n", origin_x, origin_y);
printf("Complex Plane Viewport:\n");
       printf("  Left:   %.15f\n", origin_x - view_w/2.0f);
       printf("  Right:  %.15f\n", origin_x + view_w/2.0f);
       printf("  Bottom: %.15f\n", origin_y - view_h/2.0f);
       printf("  Top:    %.15f\n", origin_y + view_h/2.0f);
       printf("  Width:  %.2e\n", view_w);
       printf("\n");
}

void frame_cb(void){
    uint64_t start_tick = stm_now();
    render_params.resolution[0] = sapp_widthf();
    render_params.resolution[1] = sapp_heightf();

    if(sapp_frame_count() % 10 == 0)
        print_stats();

    sg_begin_pass(&(sg_pass){
        .swapchain = sglue_swapchain(),
    });

    if(state.reload_flag) {
        render_stats.shader_status = build_pipeline(VERT_SHD, FRAG_SHD);
        state.reload_flag = 0;
    }

    sg_apply_pipeline(state.pip);
    sg_apply_bindings(&state.bind);
    sg_apply_uniforms(0, &SG_RANGE(render_params));
    sg_draw(0,6,1);
    sg_end_pass();
    sg_commit();
    render_stats.frame_time_ms = stm_ms(stm_since(start_tick));
}


void zoom_at_point(float mouse_x, float mouse_y, float zoom_factor) {
      // Convert mouse to NDC
      float ndc_x = (mouse_x / sapp_widthf() - 0.5f) * 2.0f;
      float ndc_y = (1.0f - mouse_y / sapp_heightf() - 0.5f) * 2.0f; // flip Y
      ndc_x *= sapp_widthf() / sapp_heightf(); // aspect

      // Convert to complex plane coords at current zoom
      float complex_x = ndc_x / render_params.zoom_xy[0] + render_params.origin[0];
      float complex_y = ndc_y / render_params.zoom_xy[0] + render_params.origin[1];

      // Apply zoom
      float old_zoom = render_params.zoom_xy[0];
      float new_zoom = old_zoom * zoom_factor;

      // Adjust origin so the point stays fixed
      render_params.origin[0] = complex_x - ndc_x / new_zoom;
      render_params.origin[1] = complex_y - ndc_y / new_zoom;
      render_params.zoom_xy[0] = new_zoom;
}

void event_cb(const sapp_event* ev){
    if (ev->type == SAPP_EVENTTYPE_KEY_DOWN) {
        switch (ev->key_code) {
            case SAPP_KEYCODE_ESCAPE:
                sapp_quit();
            case SAPP_KEYCODE_Q:
                sapp_quit();
            case SAPP_KEYCODE_R:
                state.reload_flag = 1;
            case SAPP_KEYCODE_S:
                zoom_at_point(ev->mouse_x, ev->mouse_y, 0.8f);
            case SAPP_KEYCODE_W:
                zoom_at_point(ev->mouse_x, ev->mouse_y, 1.1f);
            default:
                break;
        };
    } else if (ev->type == SAPP_EVENTTYPE_MOUSE_SCROLL) {
        zoom_at_point(ev->mouse_x, ev->mouse_y,
                      ev->scroll_y > 0 ? 1.1f : 0.9f);
    }
}

void cleanup_cb(void){
}

sapp_desc sokol_main(int argc, char* argv[]) {
    return (sapp_desc) {
        .width = 1200,
        .height = 800,
        .init_cb = init_cb,
        .frame_cb = frame_cb,
        .cleanup_cb = cleanup_cb,
        .event_cb = event_cb,
        .high_dpi = true,
    };
}

