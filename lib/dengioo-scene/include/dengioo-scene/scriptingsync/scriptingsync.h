#ifndef DENGIOOSCENE_SCRIPTINGSYNC_ENTITY_H
#define DENGIOOSCENE_SCRIPTINGSYNC_ENTITY_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "dengioo-script/script.h"
typedef enum
{
    DENGIOOSCENE_SCRIPTSYNC_TRANSFORM = 1,
    DENGIOOSCENE_SCRIPTSYNC_CAMERA = 1 << 1,
    DENGIOOSCENE_SCRIPTSYNC_MESH = 1 << 2,
    DENGIOOSCENE_SCRIPTSYNC_LIGHT = 1 << 3,

    DENGIOOSCENE_SCRIPTSYNC_ALL = UINTMAX_MAX
}ScriptingSyncFlags;

#ifdef __cplusplus
}
#endif

#endif


