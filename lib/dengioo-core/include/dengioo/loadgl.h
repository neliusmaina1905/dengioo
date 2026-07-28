/*! \file loadgl.h
 *  Loads GL functions and check errors
 *
 *  Simply include this file to access GL functions. It includes the defined function loader in
 *  dengioo_config.h
 */

#ifndef LOADGL_H
#define LOADGL_H

#include "dengioo_config.h" //GL, WIN
#include "dengioo/checkgl.h"        //DENGIOO_CHECKGL;

#if defined (DENGIOO_GL_GLAD)
    //USE GLAD
    #include <glad/glad.h>
#elif defined(DENGIOO_GL_DGL)
    #include "dengioo/dgl.h"
#else
    #warning "Not using OpenGL. Define at least one OpenGL function loader to use OpenGL"
    #define DENGIOO_GL_NONE
#endif

#endif // LOADGL_H
