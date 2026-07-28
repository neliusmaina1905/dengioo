#include <dengioo/window.h> //window_init, create
#include <dengioo/loadgl.h> //gl
#include <dengioo/shader.h> //shader
#include <dengioo-utils/logging.h>//log
#include <dengioo/buffer.h> //buffer
#include <dengioo/vertex.h> //vertex
int main()
{
    DengiooWindow* window;
    if(!dengioo_window_init() || !(window=dengioo_window_create(1280, 720, "testdengioo-2d-triangle",NULL)))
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
            "void main()"
            "{"
                "gl_Position = vec4(aPos, 1.0);"
            "}";
    shader.fragment_code =
            "void main()"
            "{"
                "gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0);"
            "}";
    dengioo_shader_create(&shader);
    dengioo_shader_setup(&shader);


    float vertices[] =
    {-1.0f, -1.0f, 0.0f,
      0.0f,  1.0f, 0.0f,
      1.0f, -1.0f, 0.0f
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
    aPos.stride = sizeof(float) * 3;
    aPos.type = GL_FLOAT;
    aPos.ptr = NULL;
    dengioo_vertex_attribute_indexfromshader(&shader, &aPos, "aPos");
    dengioo_vertex_attribute_setup(&aPos);
    dengioo_vertex_attribute_enable(&aPos);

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
