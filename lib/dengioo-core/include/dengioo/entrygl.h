#ifndef ENTRYGL_H
#define ENTRYGL_H

#include "dengioo/texture.h"
#include "dengioo/framebuffer.h"
#include "dengioo/buffer.h"
#include "dengioo/vao.h"
#include "dengioo/shader.h"

#ifdef __cplusplus
extern "C" {
#endif

/*!
 * \brief Restore previous objects(shader, buffers, etc.) used before the draw call
 *
 * Useful for embedding (into GTKGLArea or something else) to avoid losing previous objects.
 * Has a slight overhead so disable if not embedding (disabled by default)
 * \param state
 */
void dengioo_entrygl_set_enabled(int state);

int dengioo_entrygl_get_enabled();

void dengioo_entrygl_texture(const uint32_t target, Texture* texture);

void dengioo_entrygl_texture_active(int* active);

void dengioo_entrygl_framebuffer(const uint32_t target, Framebuffer* framebuffer);

void dengioo_entrygl_buffer(const uint32_t target, Buffer* buffer);

void dengioo_entrygl_vao(VAO* vao);

void dengioo_entrygl_shader(Shader* shader);

#ifdef __cplusplus
}
#endif

#endif // ENTRYGL_H
