set(dengioo-model-src
src/model.c
)

set(dengioo-model-hdr
include/dengioo-model/model.h
)
set(dengioo-model-link
    dengioo-core dengioo-utils)
dengioo_add_lib(dengioo-model "3D Models")
