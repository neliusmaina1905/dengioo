/*! \file draw.h
 *  Execute draw commands
 */

#ifndef DRAW_H
#define DRAW_H

#include "dengioo/primitive.h" //draw primitive
#include "dengioo/shader.h" //use_program
#include <stdint.h> //uint32_t

#ifdef __cplusplus
extern "C" {
#endif

/*!
 * \brief Execute dengioo_draw_sequence_start,draw and end
 * \param primitive Primitive to draw
 * \param shader Shader to use
 */
void dengioo_draw_primitive(const Primitive* primitive, const Shader* shader);

/*!
 * \brief Start sequence
 * \param primitive
 * \param shader
 */
void dengioo_draw_sequence_start(const Primitive* primitive, const Shader* shader);

/*!
 * \brief Draw already started sequence
 */
void dengioo_draw_sequence_draw();

/*!
 * \brief End started sequence
 */
void dengioo_draw_sequence_end();

#ifdef __cplusplus
}
#endif
#endif // DRAW_H
