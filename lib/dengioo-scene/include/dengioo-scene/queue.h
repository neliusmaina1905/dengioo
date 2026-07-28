#ifndef _DENGIOOSCENE_QUEUE_H
#define _DENGIOOSCENE_QUEUE_H

/*THIS HEADER SHOULD ONLY HAVE DEFINES. IT'S INCLUDED 
 * IN UPSTREAM LIBRARIES
 */

/* the concept of a queue is actually simple
 * each scene has queues which have pointers to 
 * entities. queues are organized in order of execution i.e
 * scripts are executed and if there are any  entities in the camera 
 * queue trigger the rendering process i.e transform lights, render
 * skybox, opaques then transparents, then UI
 *
 * any shadows will be first rendered before the camera queue is executed
 * so shaders can receive up to date shadow maps. this also means shadows 
 * will still be rendered despite there being no active cameras
 * 
 * each queue uses some memory to store entities in a quickly accessible vector
 * so we only recurse to transform entities. accessing entites recursively to render stuff
 * is very expensive and must be avoided at all costs, hence the queues must be
 * a vector of entity pointers
 */
typedef enum
{
    /* phantom queues. used to store 
     * auxilliary queue data*/
    DENGIOOSCENE_QUEUE_SCRIPT,
    DENGIOOSCENE_QUEUE_MESH,

    /* components. execution for each camera starts here*/
    DENGIOOSCENE_QUEUE_CAMERA,
    DENGIOOSCENE_QUEUE_LIGHT_DIR, /* yes i know we only support one dirlight but who knows what the future holds? */
    DENGIOOSCENE_QUEUE_LIGHT_POINT,
    DENGIOOSCENE_QUEUE_LIGHT_SPOT,
    DENGIOOSCENE_QUEUE_MESH_OPAQUE,
    DENGIOOSCENE_QUEUE_MESH_TRANSPARENT,

    /* scene execution order */
    DENGIOOSCENE_QUEUE_UI,

    DENGIOOSCENE_QUEUE_COUNT
}SceneQueueType;

#endif
