#include "dengitor/dengitor.h"

DENGIOO_EXPORT void dengitor_inspector_component_light_type_onmap(GtkComboBox* cbx)
{
    Entity* current = dengitor_get()->inspector.currententity;
    if(!current)
        return;

    gtk_combo_box_set_active(cbx, current->light_component->type);
        
}
DENGIOO_EXPORT void dengitor_inspector_component_light_type_onchange(GtkComboBox* cbx)
{
}

DENGIOO_EXPORT void dengitor_inspector_component_light_ambient_onmap(GtkColorButton* btn)
{
    Entity* current = dengitor_get()->inspector.currententity;
    if(!current)
        return;

    LightOp* lightop = dengioo_lighting_light_get_lightop(current->light_component->type, current->light_component->light);
    dengitor_inspector_vecn_get(GTK_WIDGET(btn), GTK_TYPE_COLOR_BUTTON, lightop->ambient, DENGIOOUTILS_TYPE_FLOAT, 4);
}
DENGIOO_EXPORT void dengitor_inspector_component_light_ambient_onchange(GtkColorButton* btn)
{
    Entity* current = dengitor_get()->inspector.currententity;
    LightOp* lightop = dengioo_lighting_light_get_lightop(current->light_component->type, current->light_component->light);
    dengitor_inspector_vecn_set(GTK_WIDGET(btn), GTK_TYPE_COLOR_BUTTON, lightop->ambient, DENGIOOUTILS_TYPE_FLOAT, 4);
}


DENGIOO_EXPORT void dengitor_inspector_component_light_diffuse_onmap(GtkColorButton* btn)
{
    Entity* current = dengitor_get()->inspector.currententity;
    if(!current)
        return;

    LightOp* lightop = dengioo_lighting_light_get_lightop(current->light_component->type, current->light_component->light);
    dengitor_inspector_vecn_get(GTK_WIDGET(btn), GTK_TYPE_COLOR_BUTTON, lightop->diffuse, DENGIOOUTILS_TYPE_FLOAT, 4);
}

DENGIOO_EXPORT void dengitor_inspector_component_light_diffuse_onchange(GtkColorButton* btn)
{
    Entity* current = dengitor_get()->inspector.currententity;
    if(!current)
        return;

    LightOp* lightop = dengioo_lighting_light_get_lightop(current->light_component->type, current->light_component->light);
    dengitor_inspector_vecn_set(GTK_WIDGET(btn), GTK_TYPE_COLOR_BUTTON, lightop->diffuse, DENGIOOUTILS_TYPE_FLOAT, 4);
}

DENGIOO_EXPORT void dengitor_inspector_component_light_strength_onmap(GtkScale* scl)
{
    Entity* current = dengitor_get()->inspector.currententity;
    if(!current)
        return;

    LightOp* lightop = dengioo_lighting_light_get_lightop(current->light_component->type, current->light_component->light);
    dengitor_inspector_vecn_get(GTK_WIDGET(scl), GTK_TYPE_SCALE, &lightop->strength, DENGIOOUTILS_TYPE_FLOAT, 1);
}

DENGIOO_EXPORT void dengitor_inspector_component_light_strength_onchange(GtkScale* scl)
{
    Entity* current = dengitor_get()->inspector.currententity;
    LightOp* lightop = dengioo_lighting_light_get_lightop(current->light_component->type, current->light_component->light);
    dengitor_inspector_vecn_set(GTK_WIDGET(scl), GTK_TYPE_SCALE, &lightop->strength, DENGIOOUTILS_TYPE_FLOAT, 1);
}

DENGIOO_EXPORT void dengitor_inspector_component_light_shadow_toggle_ontoggle(GtkCheckButton* btn)
{
    Entity* current = dengitor_get()->inspector.currententity;
    ShadowOp* shadowop = dengioo_lighting_light_get_shadowop(current->light_component->type, current->light_component->light);
    dengitor_inspector_vecn_set(GTK_WIDGET(btn), GTK_TYPE_CHECK_BUTTON, 
            &shadowop->enable, DENGIOOUTILS_TYPE_INT32, 1);
}
DENGIOO_EXPORT void dengitor_inspector_component_light_shadow_toggle_onmap(GtkCheckButton* btn)
{
    Entity* current = dengitor_get()->inspector.currententity;
    if(!current)
        return;
    ShadowOp* shadowop = dengioo_lighting_light_get_shadowop(current->light_component->type, current->light_component->light);
    dengitor_inspector_vecn_get(GTK_WIDGET(btn), GTK_TYPE_CHECK_BUTTON, 
            &shadowop->enable, DENGIOOUTILS_TYPE_INT32, 1);
}
