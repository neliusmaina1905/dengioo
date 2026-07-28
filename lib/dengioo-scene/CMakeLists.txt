set(dengioo-scene-src
src/ecs.c
src/scene.c
)

set(dengioo-scene-hdr
include/dengioo-scene/ecs.h
include/dengioo-scene/scene.h
include/dengioo-scene/queue.h
)
if(DENGIOO_HAS_PYTHON3)
    list(APPEND dengioo-scene-hdr
        include/dengioo-scene/scriptingsync/python/entity.h
    )
    list(APPEND dengioo-scene-src 
        src/scriptingsync/python/entity.c
    )
endif()

set(dengioo-scene-link dengioo-core dengioo-utils dengioo-script)

dengioo_add_lib(dengioo-scene "ECS, Scene structures and parsing")
