#include <dengioo/window.h> //window_init, create
#include <dengioo/loadgl.h> //gl
#include <dengioo/shader.h> //shader
#include <dengioo-utils/logging.h>//log
#include <dengioo/primitive.h> //gen_plane
#include <dengioo/draw.h> //draw_prim
#include <dengioo/camera.h> //camera
#include <dengioo/texture.h>

#include <dengioo/lighting.h>

#include <dengioo-utils/os.h> //filedialogopen
#include <dengioo/input.h>
#include <string.h> //memset, memcpy
#include <cglm/cglm.h>      //mat4

#include <dengioo-utils/filesys.h> //f2m
#include <dengioo-gui/gui.h> //text
#include <dengioo-utils/timer.h> //delta
int main(int argc, char** argv)
{
    DengiooWindow* window;
    dengioo_window_init();
    //we need at least a 3.2 context for glFramebufferTexture (and GLSL 150 for GEOM shader)...
    //for shadow cubemap.
    //a core context is not a must AFAIK, but set to 1 if crash
    dengioo_window_request_GL(3, 2, 0);
    if(!(window=dengioo_window_create(1280, 720, "testdengioo-pointlight", NULL)))
    {
        dengiooutils_logging_log("WARNING::cannot request an OpenGL 3.2 window. Shadows disabled\n");
		
		//Too bad we can't have 3.2
		//Use 3.0 then without shadows
        dengioo_window_request_defaultall();
        if(!(window=dengioo_window_create(1280, 720, "testdengioo-pointlight(noshadow)", NULL)))
		{
			dengiooutils_logging_log("WARNING::cannot request an OpenGL 3.0 window!");
			return 1;
		}
    }

    dengioo_window_makecurrent(window);
    if(!dengioo_window_loadgl(window))
    {
        dengiooutils_logging_log("ERROR::Cannot loadgl");
        return 1;
    }
    dengiooutils_filesys_init();

    int w, h;
    dengioo_window_get_dim(window, &w, &h);
    dengiooutils_logging_log("INFO::init window %dx%d\n", w, h);

    dengiooutils_logging_log("INFO::GL : %s\n", glGetString(GL_VERSION));
    Shader shader;
    shader.vertex_code =
            "#version 100\n"
            "attribute vec3 aPos;"
            "attribute vec2 aTexCoord;"
            "attribute vec3 aNormal;"

            "uniform mat4 projection;"
            "uniform mat4 view;"
            "uniform mat4 model;"
            "uniform mat4 ivTpModel;"

            "varying vec2 TexCoord;"
            "varying vec3 Normal;"
            "varying vec3 FragPos;"

            "void main()"
            "{"
                "gl_Position =  projection * view * model * vec4(aPos, 1.0);"
                "TexCoord = aTexCoord;"
                "Normal = mat3(ivTpModel) * aNormal;"
                "FragPos = vec3(model * vec4(aPos, 1.0));"
            "}";
    shader.fragment_code =
            "#version 100\n"
            "precision mediump float;"
            "varying vec2 TexCoord;"
            "varying vec3 Normal;"
            "varying vec3 FragPos;"

            //Pointlight
            "uniform float constant, linear, quadratic;"
            "uniform vec3 lightPos;"
            "uniform vec3 diffuseCol;"
            "uniform samplerCube shadowmap;"
            "uniform float shadowfar;"

            "uniform vec3 ViewPos;"

            "uniform sampler2D texture;"

            "float shadow_bias = 0.0;"

            "float shadowCalc3D(vec3 pos)"
            "{"
                "float shadow = 0.0;"
                "vec3 distance = vec3(0.0);"
                "distance = FragPos - pos;"

                "if(length(textureCube(shadowmap, distance).rgb) == 0.0)"
                "   return 0.0;"

                "float current = length(distance);"
                "float close = textureCube(shadowmap, distance).r;"
                //return to depth
                "close*=shadowfar;"
                "shadow = current - shadow_bias > close ? 1.0 : 0.0;"
                "return shadow;"
            "}"

            "vec3 pointLight(vec3 pos, vec3 nNormal, vec3 viewDir){"
                "vec3 dir = normalize(pos - FragPos);"
                "float diff = max(dot(nNormal, dir), 0.0);"
                "vec3 diffuse = diffuseCol * diff * vec3( texture2D(texture, TexCoord));"
                "float shadow = 0.0;"
                "shadow_bias = max(0.01 * (1.0 - dot(nNormal, dir)), 0.005);"
                "shadow = shadowCalc3D(pos);"
                "float distance = length(pos - FragPos);"
                "float atten = 1.0 / (constant + linear * distance + quadratic * (distance * distance));"
                "return atten * diffuse * (1.0 - shadow);"
            "}"

            "void main()"
            "{"
                "vec3 nNormal = normalize(Normal);"
                "vec3 viewDir = normalize(ViewPos - FragPos);"

                "vec3 FragColor = vec3(0.0);"
                "FragColor += pointLight(lightPos, nNormal, viewDir);"
                "gl_FragColor = vec4(FragColor, 1.0);"
            "}";

    Shader shadow;
    dengioo_shader_create(&shadow);
    shadow.vertex_code=
            "#version 150\n"
            "attribute vec3 aPos;"

            "uniform mat4 model;"
            "void main()"
            "{"
                "gl_Position = model * vec4(aPos, 1.0);"
            "}";
    shadow.geometry_code=
            "#version 150\n"
            "layout (triangles) in;"
            "layout (triangle_strip, max_vertices = 18) out;"

            "uniform mat4 matrices[6];"

            "out vec4 FragPos;"

            "void main()"
            "{"
                "for(int face = 0; face < 6; face++)"
                "{"
                    "gl_Layer = face;"
                    "for(int i = 0; i < 3; i++)"
                    "{"
                        "FragPos = gl_in[i].gl_Position;"
                        "gl_Position = matrices[face] * FragPos;"
                        "EmitVertex();"
                    "}"
                    "EndPrimitive();"
                "}"
            "}";
    shadow.fragment_code=
            "#version 150\n"
            "in vec4 FragPos;"

            "uniform vec3 pos;"
            "uniform float far;"

            "void main()"
            "{"
                "float distance = length(FragPos.xyz - pos);"
                "distance /= far;"
                "gl_FragDepth = distance;"
            "}";

    dengioo_shader_setup(&shadow);

    dengioo_shader_create(&shader);
    dengioo_shader_setup(&shader);

    dengioo_shader_set_int(&shader, "texture", 0);
	dengioo_shader_set_int(&shader, "shadowmap", 1);

    Shader pLightGizmo;
    pLightGizmo.vertex_code=
            "#version 100\n"
            "attribute vec3 aPos;"
            "uniform mat4 projection;"
            "uniform mat4 view;"
            "uniform mat4 model;"
            "void main()"
            "{"
                "gl_Position = projection * view * model * vec4(aPos, 1.0);"
            "}";
    pLightGizmo.fragment_code =
            "#version 100\n"
            "precision mediump float;"
            "uniform vec3 color;"
            "void main()"
            "{"
                "gl_FragColor = vec4(color, 1.0);"
            "}";

    dengioo_shader_create(&pLightGizmo);
    dengioo_shader_setup(&pLightGizmo);

    PointLight pLight;
    memset(&pLight, 0, sizeof(PointLight));
	pLight.shadow.enable = 1;
    pLight.shadow.shadow_map_size = 512;
    pLight.position[0] = 0.5f;
    pLight.position[1] = 2.5f;
    pLight.position[2] = 1.5f;
    dengioo_lighting_setup_pointlight(&pLight);
    pLight.light.strength = 1.0f;

    Texture texture;
    memset(&texture, 0, sizeof(Texture));
    texture.interface = DENGIOO_TEXTURE_INTERFACE_8_BIT;
    char* texfile = dengiooutils_os_dialog_fileopen("Open a 3/4 channel image(png, jpg)");
    if(!texfile)
    {
        dengiooutils_logging_log("ERROR::no file selected!");
        return 1;
    }
    dengioo_texture_load_file(texfile, 1, &texture);
    free(texfile);
    uint32_t fmt = texture.channels == 3 ? GL_RGB : GL_RGBA;
    texture.internal_format = fmt;
    texture.format = fmt;
    texture.type = GL_UNSIGNED_BYTE;
    texture.filter_min=GL_LINEAR;

    dengioo_texture_gen(1, &texture);
    dengioo_texture_bind(GL_TEXTURE_2D, &texture);
    dengioo_texture_data(GL_TEXTURE_2D, &texture);
    dengioo_texture_set_params(GL_TEXTURE_2D, &texture);
    dengioo_texture_free_data(&texture);
    dengioo_texture_bind(GL_TEXTURE_2D, NULL);

    Primitive cube;
    dengioo_primitive_gen_cube(&cube, &shader);

    Primitive plane;
    dengioo_primitive_gen_plane(&plane, &shader);

    Primitive axis, quad;
    dengioo_primitive_gen_quad(&quad, &pLightGizmo);
    dengioo_primitive_gen_axis(&axis, &pLightGizmo);
    axis.index_count = 2;

    Camera camera;
    camera.near = 0.01f;
    camera.far = 100.0f;
    camera.fov = 60.0f;
    float distance = 7.0f;
    float position[] = {distance, distance, distance};
    float target[] = {0.0f, 0.0f, 0.0f};

    memcpy(camera.position, position, sizeof(position));

    //"wirframe" mode
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    //3d depth
    glEnable(GL_DEPTH_TEST);

    //no face culling for quad
    //glEnable(GL_CULL_FACE);
    //Change line size
    glLineWidth(4.0f);
    float color[3];
    float scale_fac = 0.4f;
    vec3 scale_gizmo = {scale_fac , scale_fac , scale_fac };

    dengioogui_init();
    float fontsz = 32.f;
    dengioogui_set_font(NULL, fontsz, 512);

    char fps[20];
    double elapsed = 0;
    snprintf(fps, sizeof (fps), "FPS : ...");

    while(dengioo_window_isrunning(window))
    {
        dengioo_camera_project_perspective((float)w / (float)h, &camera);
        dengioo_camera_lookat(target, &camera);

        dengioo_camera_apply(&shader, &camera);
        dengioo_camera_apply(&pLightGizmo, &camera);

        double srcl = dengioo_input_get_mousescroll_y();

        if(srcl > 0)
            camera.fov-=1;
        else if (srcl < 0)
            camera.fov+=1;

        //Change position

        if(dengioo_input_get_key('D'))
            pLight.position[0] += 0.1f;

        if(dengioo_input_get_key('A'))
            pLight.position[0] -= 0.1f;

        if(dengioo_input_get_key('W'))
            pLight.position[2] -= 0.1f;

        if(dengioo_input_get_key('S'))
            pLight.position[2] += 0.1f;

        if(dengioo_input_get_key('E'))
            pLight.position[1] += 0.1f;

        if(dengioo_input_get_key('C'))
            pLight.position[1] -= 0.1f;

        //Change diffuse, r, g, b
        if(dengioo_input_get_key('1'))
            pLight.light.diffuse[0] += 0.01f;

        if(dengioo_input_get_key('2'))
            pLight.light.diffuse[0] -= 0.01f;

        if(dengioo_input_get_key('3'))
            pLight.light.diffuse[1] += 0.01f;

        if(dengioo_input_get_key('4'))
            pLight.light.diffuse[1] -= 0.01f;

        if(dengioo_input_get_key('5'))
            pLight.light.diffuse[2] += 0.01f;

        if(dengioo_input_get_key('6'))
            pLight.light.diffuse[2] -= 0.01f;

        glClearColor(0.1, 0.1, 0.1, 0.1);
        //clear depth buffer
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        dengioo_lighting_shadowop_clear(&pLight.shadow);

        glActiveTexture(GL_TEXTURE0);
        dengioo_texture_bind(GL_TEXTURE_2D, &texture);
		
		glActiveTexture(GL_TEXTURE1);
		dengioo_texture_bind(GL_TEXTURE_CUBE_MAP, &pLight.shadow.shadow_map.depth);		

        mat4 model, ivTpModel;

        dengioo_lighting_apply_pointlight(&pLight, &shader);

        glm_mat4_identity(model);
        vec3 pos = {0.0, 1.0, 0.0};
        glm_translate(model, pos);
        glm_mat4_inv(model, ivTpModel);
        glm_mat4_transpose(ivTpModel);
        dengioo_shader_set_mat4(&shader, "model", model[0]);
        dengioo_shader_set_mat4(&shader, "ivTpModel", ivTpModel[0]);
        dengioo_draw_primitive(&cube, &shader);

        dengioo_lighting_shadow_pointlight_draw(&pLight, &shadow, &cube, model[0]);

        vec3 scale = {5.0, 5.0, 5.0};
        glm_mat4_identity(model);
        glm_scale(model, scale);
        glm_mat4_inv(model, ivTpModel);
        glm_mat4_transpose(ivTpModel);
        dengioo_shader_set_mat4(&shader, "model", model[0]);
        dengioo_shader_set_mat4(&shader, "ivTpModel", ivTpModel[0]);
        dengioo_draw_primitive(&plane, &shader);

        dengioo_lighting_shadow_pointlight_draw(&pLight, &shadow, &cube, model[0]);

        glm_mat4_identity(model);
        glm_translate(model, pLight.position);
        glm_scale(model, scale_gizmo);
        dengioo_shader_set_mat4(&pLightGizmo, "model", model[0]);

        //GRID
        for (int i = 0; i < 3; i++) {
            color[0] = i == 0 ? 1.0f : 0.0f, color[1] = i == 1 ? 1.0f : 0.0f, color[2] = i == 2 ? 1.0f : 0.0f;
            axis.offset = (void*)(i*2*sizeof (uint16_t));
            dengioo_shader_set_vec3(&pLightGizmo, "color", color);
            dengioo_draw_primitive(&axis, &pLightGizmo);
        }

        //Quad
        dengioo_shader_set_vec3(&pLightGizmo, "color", pLight.light.diffuse);
        dengioo_draw_primitive(&quad, &pLightGizmo);

        dengioogui_text(10, 10, "Use 1-6 to change RGB, WASD-move, EC - up/down", NULL);


        dengiooutils_timer_update();
        double delta = dengiooutils_timer_get_delta();
        elapsed+=delta;
        if (elapsed > 1000) {
            snprintf(fps, sizeof (fps), "FPS : %.1f", 1 / delta * 1000);
            elapsed = 0;
        }

        dengioogui_text(sizeof (fps), h - fontsz, fps, NULL);

        dengioo_window_swapbuffers(window);
        dengioo_window_poll(window);
    }
    dengiooutils_filesys_terminate();
    dengioogui_terminate();

    dengioo_window_destroy(window);
    dengioo_window_terminate();
    return 0;
}
