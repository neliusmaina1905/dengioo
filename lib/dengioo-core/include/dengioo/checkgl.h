/*! \file checkgl.h
 *  Checking for GL errors
 */

#ifndef CHECKGL_H
#define CHECKGL_H

#ifdef __cplusplus
extern "C" {
#endif

/*!
 * \brief Check for GL error function. Use DENGIOO_CHECKGL define instead
 * \param file Filename (will only show its relative directory)
 * \param line Line
 * \return An integer with what violation occured
 */
int dengioo_checkgl(const char* file, const int line);
/*!
 * \brief Exit and dump trace if a OpenGL error occurs
 * \param value 0 = No, else Yes
 */
void dengioo_checkgl_set_exitonglerror(int value);

#ifdef __cplusplus
}
#endif

/*! \def DENGIOO_CHECKGL
 *  \brief Check for GL errors. If returns non-zero, write to stderr, stdout and print os messagebox
 */
#define DENGIOO_CHECKGL dengioo_checkgl(__FILE__, __LINE__)

#endif // CHECKGL_H
