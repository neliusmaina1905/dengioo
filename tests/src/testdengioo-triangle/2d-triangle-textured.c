#include <dengioo/window.h> //window_init, create
#include <dengioo/loadgl.h> //gl
#include <dengioo/shader.h> //shader
#include <dengioo-utils/logging.h>//log
#include <dengioo/buffer.h> //buffer
#include <dengioo/vertex.h> //vertex
#include <dengioo/texture.h>//texture

#include <string.h> //memset
#include <dengioo-utils/os.h> //dialogopen
#include <stdlib.h> //free
int main(int argc, char** argv)
{
    DengiooWindow* window;
    if(!dengioo_window_init() || !(window=dengioo_window_create(1280, 720, "testdengioo-triangle-texture",NULL)))
    {
        dengiooutils_logging_log("ERROR::cannot create window\n");
        return 1;
    }
    dengioo_window_makecurrent(window);
    if(!dengioo_window_loadgl(window))
    {
        dengiooutils_logging_log("ERROR::cannot load gl!\n");
        return 1;
    }

    int w, h;
    dengioo_window_get_dim(window, &w, &h);
    dengiooutils_logging_log("INFO::init window %dx%d\n", w, h);

    dengiooutils_logging_log("INFO::GL : %s\n", glGetString(GL_VERSION));

    Shader shader;
    shader.vertex_code =
            "attribute vec3 aPos;"
            "attribute vec2 aTexCoord;"
            "varying vec2 TexCoord;"
            "void main()"
            "{"
                "gl_Position = vec4(aPos, 1.0);"
                "TexCoord = aTexCoord;"
            "}";
    shader.fragment_code =
            "uniform sampler2D texture;"
            "varying vec2 TexCoord;"
            "void main()"
            "{"
                "gl_FragColor = texture2D(texture, TexCoord);"
            "}";
    dengioo_shader_create(&shader);
    dengioo_shader_setup(&shader);


    float vertices[] =
    {-1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
      0.0f,  1.0f, 0.0f, 0.5f, 1.0f,
      1.0f, -1.0f, 0.0f, 1.0f, 0.0f
     //aPos             //aTexCoord
    };

    Buffer buffer;
    buffer.data = vertices;
    buffer.size = sizeof(vertices);
    buffer.usage = GL_STATIC_DRAW;

    dengioo_buffer_gen(1, &buffer);
    dengioo_buffer_bind(GL_ARRAY_BUFFER, &buffer);
    dengioo_buffer_data(GL_ARRAY_BUFFER, &buffer);

    VertexAttribute aPos;
    aPos.size = 3;
    aPos.stride = sizeof(float) * 5;
    aPos.type = GL_FLOAT;
    aPos.ptr = NULL;
    dengioo_vertex_attribute_indexfromshader(&shader, &aPos, "aPos");
    dengioo_vertex_attribute_setup(&aPos);
    dengioo_vertex_attribute_enable(&aPos);

    VertexAttribute aTexCoord;
    aTexCoord.size = 2;
    aTexCoord.stride = sizeof(float) * 5;
    aTexCoord.type = GL_FLOAT;
    aTexCoord.ptr = (void*)(3 * sizeof(float));
    dengioo_vertex_attribute_indexfromshader(&shader, &aTexCoord, "aTexCoord");
    dengioo_vertex_attribute_setup(&aTexCoord);
    dengioo_vertex_attribute_enable(&aTexCoord);

    Texture brickwall;
    memset(&brickwall, 0, sizeof(Texture));
    brickwall.interface = DENGIOO_TEXTURE_INTERFACE_8_BIT;
    brickwall.internal_format = GL_RGB;
    brickwall.format = GL_RGB;
    brickwall.type = GL_UNSIGNED_BYTE;
    brickwall.filter_min=GL_LINEAR;

    dengioo_texture_gen(1, &brickwall);
    dengioo_texture_bind(GL_TEXTURE_2D, &brickwall);
    char* tex_file = dengiooutils_os_dialog_fileopen("Select a 3 or 4 channel png or jpg");
    dengioo_texture_load_file(tex_file, 1, &brickwall);
    free(tex_file);
    dengioo_texture_data(GL_TEXTURE_2D, &brickwall);
    dengioo_texture_set_params(GL_TEXTURE_2D, &brickwall);
    dengioo_texture_free_data(&brickwall);

    while(dengioo_window_isrunning(window))
    {
        glClearColor(1.0, 0.5, 0.3, 1.0);
        glClear(GL_COLOR_BUFFER_BIT);

        dengioo_shader_use(&shader);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        dengioo_window_swapbuffers(window);
        dengioo_window_poll(window);
    }

    dengioo_window_destroy(window);
    dengioo_window_terminate();
    return 0;
}
