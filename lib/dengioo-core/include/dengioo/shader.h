/*! \file shader.h
 *  Execute shader operations
 */


#ifndef SHADER_H
#define SHADER_H

#include <stdint.h> //uint32


/*! \enum
 * Hint the upstream scene queuer which queue
 * to store any mesh that uses this shader. defaults
 * to the opaque queue. see how queues work in dengioo-scene/queue.h
 */
typedef enum
{
    DENGIOO_SHADER_SCENEQUEUER_SHADERHINT_OPAQUE,
    DENGIOO_SHADER_SCENEQUEUER_SHADERHINT_TRANSPARENT,
    DENGIOO_SHADER_SCENEQUEUER_SHADERHINT_UI,
}SceneQueuerShaderHint;
/*! \struct Shader
 *  Code that runs when a Primitive is drawn
 *
 *  A shader is the bread and butter of modern computer graphics. It loads code which will execute
 *  when a fragment is drawn to the screen and how it appears
 *
 */
typedef struct
{
    const char* vertex_code;
    const char* fragment_code;
    const char* geometry_code;
    const char* cached_name;

    uint32_t vertex_id;
    uint32_t fragment_id;
    uint32_t geometry_id;

    uint32_t program_id;

    int linking_succeeded;
    SceneQueuerShaderHint hint; /*!< hint the scene queuer where to place meshes with this shader. by default, all shaders are queued to 
    MESH_OPAQUE. If you want to change it, do so before queuer runs */
} Shader;

/*! \struct StandardShader
 *  Built in standard shaders
 */
typedef enum
{
    DENGIOO_SHADER_STANDARD, /*!< 3D standard lit shader that just works */
    DENGIOO_SHADER_DEFAULT, /*!< 3D basic shader with a single color uniform */
    DENGIOO_SHADER_SHADOW2D, /*!< 3D shader for 2D shadow mapping */
    DENGIOO_SHADER_SHADOW3D, /*!< 3D shader for 3D shadow mapping. GL/ES 3.2+ only */
    DENGIOO_SHADER_GUI_TEXT, /*!< 2D shader for GUI quad, for rendering text */
    DENGIOO_SHADER_GUI_PANEL, /*!< 2D shader for GUI quad, for rendering panel */
    DENGIOO_SHADER_GUI_DISCARD, /*!< 2D shader for GUI quad, that discard fragment by threshold */
    DENGIOO_SHADER_DEBUG_NORMALS, /*!< 3D shader that outputs normals as color */
    DENGIOO_SHADER_SKYBOXCUBE, /*!< 3D shader when using a cubemap skybox */
    DENGIOO_SHADER_SKYBOX2D, /*!< 3D shader when using a 2D skybox (hdri map) */

    DENGIOO_SHADER_COUNT
}StandardShader;

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

void dengioo_shader_create(Shader* shader);

void dengioo_shader_destroy(Shader* shader);

int dengioo_shader_setup(Shader* shader);

void* dengioo_shader_get_binary(Shader* shader, int* length);

int dengioo_shader_set_binary(Shader* shader, void* binary, int length);

int dengioo_shader_link(Shader* shader);

void dengioo_shader_use(const Shader* shader);

void dengioo_shader_set_mat4(const Shader* shader, const char* name, const float* value);

void dengioo_shader_set_vec3(const Shader* shader, const char* name, const float* value);

void dengioo_shader_set_vec4(const Shader* shader, const char* name, const float* value);

void dengioo_shader_set_float(const Shader* shader, const char* name, const float value);

void dengioo_shader_set_int(const Shader* shader, const char* name, const int value);

void dengioo_shader_current_set_mat4(const char* name, const float* value);

void dengioo_shader_current_set_vec3(const char* name, const float* value);

void dengioo_shader_current_set_vec4(const char* name, const float* value);

void dengioo_shader_current_set_float(const char* name, const float value);

void dengioo_shader_current_set_int(const char* name, const int value);

int dengioo_shader_make_standard(StandardShader stdshader, Shader* shader);

void dengioo_shader_set_shadercache(int state);

uint32_t dengioo_shader_sampler2target(const uint32_t sampler);

#ifdef __cplusplus
}
#endif // __cplusplus


#endif // SHADER_H



