#ifndef DENGIOOSCENE_SCRIPTINGSYNC_PYTHON_ENTITY_H
#define DENGIOOSCENE_SCRIPTINGSYNC_PYTHON_ENTITY_H

#include "dengioo-scene/ecs.h"
#include "dengioo-scene/scriptingsync/scriptingsync.h"
#include "dengioo-script/python/modules/scenemodule.h"
#include "dengioo-script/script.h"

#ifdef __cplusplus
extern "C" {
#endif

/* push data from Entity* into EntityObject. scenemodule can create EntityObject for you, free of charge*/
void dengiooscene_scriptingsync_python_push(ScriptingSyncFlags flags, const Entity* entity, EntityObject* pyobject);

/* pull data from EntityObject into Entity* */
void dengiooscene_scriptingsync_python_pull(ScriptingSyncFlags flags, Entity* entity, const EntityObject* pyobject);

#ifdef __cplusplus
}
#endif
#endif
