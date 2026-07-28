#include "dengioo-gui/gui.h"
#include "dengioo-gui/embfonts.h"

#include "dengioo/buffer.h"
#include "dengioo/texture.h"
#include "dengioo/loadgl.h"
#include "dengioo/primitive.h"
#include "dengioo/shader.h"
#include "dengioo/draw.h"
#include "dengioo/input.h"
#include "dengioo/entrygl.h"
#include "dengioo/viewport.h"

#include "dengioo-utils/logging.h"
#include "dengioo-utils/debug.h"

#define STB_TRUETYPE_IMPLEMENTATION
#include <stb_truetype.h> //stbtt

#ifdef DENGIOO_ANDROID
#include "dengioo-utils/platform/android.h"
#endif
#ifdef DENGIOO_HAS_FONTCONFIG
#include <fontconfig/fontconfig.h>
char* fcfilestrbuf = NULL;
const int fcfilestrbufsz = 2048;
#endif


#include <cglm/cam.h> //ortho

#include <stdlib.h> //malloc
#include <string.h> //memset
#include <stdio.h>  //printf
                    //

void notreallysubdata(GLenum e, GLintptr off, GLsizeiptr s, const void* data);

stbtt_packedchar packedchar_data[96];
stbtt_fontinfo info;
//baked fontmap
Texture fontmap;
unsigned int _bmp_sz = 0;
int initfont = 0;
float _fontsz = 0.0f;
int btnrepeatable = 0;
int paneldiscard = 0;
float discardthreshold = 0.1f;
void (*dengioo_subdata)(GLenum, GLintptr, GLsizeiptr, const void*) = notreallysubdata;

//the standard gui quad
Primitive quad;

Shader gui_text;
Shader gui_panel;
Shader gui_discard;

int initgui = 0;
#define PANEL_ALPHA 0.4f
Texture dftpaneltex;

void notreallysubdata(GLenum e, GLintptr off, GLsizeiptr s, const void* data)
{
    glBufferData(e, s, data, GL_DYNAMIC_DRAW);
}

const char* _dengioogui_get_defaultfont()
{
    #if defined (DENGIOO_FONT_DEFAULT)
    return DENGIOO_FONT_DEFAULT;
    #elif defined (DENGIOO_HAS_FONTCONFIG)
    FcPattern* pat, *match;
    FcResult result;
    FcChar8* file = NULL;

    pat = FcNameParse((FcChar8*) DENGIOO_FONTCONFIG_MATCHPATTERN);
    FcConfigSubstitute (0, pat, FcMatchPattern);
    FcDefaultSubstitute (pat);
    match = FcFontMatch (0, pat, &result);
    if (match)
    {
        if(FcPatternGetString(match, FC_FILE, 0, &file) == FcResultMatch)
        {
            snprintf(fcfilestrbuf, fcfilestrbufsz, "%s", file);
        }
    }
    FcPatternDestroy (pat);
    FcPatternDestroy (match);
    return fcfilestrbuf;
    #else
    return NULL;
    #endif
}

int dengioogui_init()
{
    DENGIOO_DEBUG_ENTER;

    static float vertices[16];

    static uint16_t indices[]=
    {
        0, 3, 2, 2, 1, 0
    };

    quad.draw_mode = GL_TRIANGLES;
    quad.draw_type = GL_UNSIGNED_SHORT;

    quad.array.data = vertices;
    quad.array.size = sizeof(vertices);
    quad.array.usage = GL_DYNAMIC_DRAW;

    quad.index.data = indices;
    quad.index.size = sizeof(indices);
    quad.index.usage = GL_STATIC_DRAW;
    quad.index_count = sizeof(indices) / sizeof(indices[0]);

    quad.aPos.size = 2;
    quad.aPos.stride = 4 * sizeof(float);
    quad.aPos.type = GL_FLOAT;
    quad.aPos.ptr = NULL;

    quad.aTexCoord.size = 2;
    quad.aTexCoord.stride = 4 * sizeof(float);
    quad.aTexCoord.type = GL_FLOAT;
    quad.aTexCoord.ptr = (void*)(2 * sizeof(float));

    int setup = 
        dengioo_shader_make_standard(DENGIOO_SHADER_GUI_TEXT, &gui_text) &&
        dengioo_shader_make_standard(DENGIOO_SHADER_GUI_PANEL, &gui_panel) &&
        dengioo_shader_make_standard(DENGIOO_SHADER_GUI_DISCARD, &gui_discard);
        
    #ifdef DENGIOO_HAS_FONTCONFIG
    fcfilestrbuf = calloc(fcfilestrbufsz, sizeof(char));
    #endif

    if(setup)
    {
        dengioo_shader_set_int(&gui_text, "tex", 0);
        dengioo_shader_set_int(&gui_discard, "tex", 0);
        dengioo_shader_set_int(&gui_panel, "tex", 0);

        /* all use the same vertex shader, so vertex
         * attribs should be the same
         */
        dengioo_primitive_setup(&quad, &gui_text);
        static const float dftpaneltex_col[3] = {0.1, 0.2, 0.3};
        dengioo_texture_make_color(8, 8, dftpaneltex_col, 3, &dftpaneltex);
        initgui = 1;
        return 1;
    }else
    {
        printf("cannot init quad shader\n");
        return 0;
    }
}

void dengioogui_terminate()
{
    DENGIOO_DEBUG_ENTER;

    dengioo_texture_destroy(1, &fontmap);
    dengioo_shader_destroy(&gui_text);
    dengioo_shader_destroy(&gui_panel);
    dengioo_shader_destroy(&gui_discard);
    dengioo_primitive_destroy(&quad);

#ifdef DENGIOO_HAS_FONTCONFIG
    free(fcfilestrbuf);
#endif
}

int dengioogui_set_font(const void* ttf, const float fontsize, const uint32_t bitmap_size)
{
    DENGIOO_DEBUG_ENTER;

    const void* mem = ttf;
    void* sysfontmem = NULL;
    if (!ttf) {
        const char* file = _dengioogui_get_defaultfont();
        FILE* file_stdio = NULL;

        if(file)
            file_stdio = fopen(file, "rb");

        if(file_stdio){
            fseek(file_stdio, 0, SEEK_END);
            size_t sz = ftell(file_stdio);
            rewind(file_stdio);
            sysfontmem = malloc(sz);
            fread(sysfontmem, sz, 1, file_stdio);
            mem = sysfontmem;
            fclose(file_stdio);
        }

        if (file_stdio == NULL) {
            dengiooutils_logging_log("WARNING::Cannot read default font. Load embfont OpenSans_Light");
            mem = OpenSans_Light_ttf;
        }
    }

    if(!stbtt_InitFont(&info, mem, 0))
    {
        dengiooutils_logging_log("ERROR::failed to init font\n");
        return 0;
    }

    const size_t sz_bmp = bitmap_size * bitmap_size;
    unsigned char* baked_bmp = malloc(sizeof(unsigned char) * sz_bmp);
    memset(baked_bmp, 0, sizeof(unsigned char) * sz_bmp);

    stbtt_pack_context ctx;
    if(!stbtt_PackBegin(&ctx, baked_bmp, bitmap_size, bitmap_size, 0, 1, NULL))
    {
        dengiooutils_logging_log("ERROR::failed to pack chars\n");
        //return 0;
    }

    if(!stbtt_PackFontRange(&ctx, mem, 0, fontsize, 32, 96, packedchar_data))
    {
        dengiooutils_logging_log("ERROR::failed to pack chars range\n");
        //return 0;
    }
    stbtt_PackEnd(&ctx);

    if(!initfont)
        memset(&fontmap, 0, sizeof(Texture));

    //Nasty hack to use rgb to dodge various GL/ES quirks
    unsigned char* baked_bmp_rgb = malloc(sizeof (unsigned char) * sz_bmp * 3);
    memset(baked_bmp_rgb, 0, sizeof(unsigned char) * sz_bmp * 3);
    for (size_t i = 0; i < sz_bmp; i++) {
        baked_bmp_rgb[i * 3] = baked_bmp[i];
    }

    fontmap.format = GL_RGB;
    fontmap.internal_format = GL_RGB;
    fontmap.type = GL_UNSIGNED_BYTE;

    fontmap.data = baked_bmp_rgb;
    fontmap.filter_min = GL_LINEAR;

    fontmap.width = bitmap_size;
    fontmap.height = bitmap_size;

    if(!initfont)
    {
        dengioo_texture_gen(1, &fontmap);
        initfont = 1;
    }

    _bmp_sz = bitmap_size;

    Texture entry_tex;
    dengioo_entrygl_texture(GL_TEXTURE_2D, &entry_tex);

    dengioo_texture_bind(GL_TEXTURE_2D, &fontmap);
    dengioo_texture_data(GL_TEXTURE_2D, &fontmap);
    dengioo_texture_set_params(GL_TEXTURE_2D, &fontmap);
    dengioo_texture_bind(GL_TEXTURE_2D, &entry_tex);

    _fontsz = fontsize;

    if(sysfontmem)
        free(sysfontmem);

    free(baked_bmp);
    free(baked_bmp_rgb);

    return 1;
}

void dengioogui_set_button_repeatable(int state)
{
    btnrepeatable = state;
}

void _dengioogui_projectquad()
{
    mat4 projection;
    int w, h;
    dengioo_viewport_get(NULL, NULL, &w, &h);
    glm_ortho(0.0, w, 0.0, h, -1.0f, 1.0f, projection);
    dengioo_shader_current_set_mat4("projection", projection[0]);
}

int srcalpha, dstalpha, blnd, depthmask;
/* setup up blending */
void _dengioogui_beginquad()
{
    //return previous src, dst alpha and blend

    glGetIntegerv(GL_BLEND_SRC_ALPHA, &srcalpha); DENGIOO_CHECKGL;
    glGetIntegerv(GL_BLEND_DST_ALPHA, &dstalpha); DENGIOO_CHECKGL;

    glGetIntegerv(GL_BLEND, &blnd); DENGIOO_CHECKGL;

    if(!blnd)
    {glEnable(GL_BLEND); DENGIOO_CHECKGL;}

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); DENGIOO_CHECKGL;

    glGetIntegerv(GL_DEPTH_WRITEMASK, &depthmask); DENGIOO_CHECKGL;
    if (depthmask)
        glDepthMask(GL_FALSE);
}

void _dengioogui_endquad()
{
    glBlendFunc(srcalpha, dstalpha); DENGIOO_CHECKGL;

    if(!blnd)
    {glDisable(GL_BLEND); DENGIOO_CHECKGL;}

    if (depthmask)
    {glDepthMask(GL_TRUE); DENGIOO_CHECKGL;}
}

void dengioogui_text(float x, float y, const char* text, float* rgba)
{
    DENGIOO_DEBUG_ENTER;

    if(!initgui || !initfont)
        return;

    // get entry stuff
    Texture entry_tex;
    int entry_activetex = 0;
    if(dengioo_entrygl_get_enabled())
    {
        dengioo_entrygl_texture(GL_TEXTURE_2D, &entry_tex);
        dengioo_entrygl_texture_active(&entry_activetex);
    }

    // set texture
    glActiveTexture(GL_TEXTURE0);
    dengioo_texture_bind(GL_TEXTURE_2D, &fontmap);
    DENGIOO_CHECKGL;

    // set color
    float white[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    dengioo_shader_use(&gui_text);
    if(!rgba)
        dengioo_shader_current_set_vec4("col", white);
    else
        dengioo_shader_current_set_vec4("col", rgba);

    _dengioogui_projectquad();
    _dengioogui_beginquad();
    dengioo_draw_sequence_start(&quad, &gui_text);
    //bind array buffer since we'll be changing it after getting packed quad
    dengioo_buffer_bind(GL_ARRAY_BUFFER, &quad.array);

    for(size_t i = 0; i < strlen(text); i++)
    {
        if(text[i] >= 32 && text[i] < 127)
        {
            stbtt_aligned_quad q;
            char char_idx = text[i] - 32;
            stbtt_GetPackedQuad(packedchar_data, _bmp_sz, _bmp_sz, char_idx, &x, &y, &q, 1);

            float w = (q.x1 - q.x0);
            float h = (q.y1 - q.y0);

            float ds = q.s1 - q.s0;
            float dt = q.t1 - q.t0;

            float y_off = 2 * (q.y1 - y);
            float vertices[]=
            {
              //normal x, y
        //        q.x0, q.y1, q.s0, q.t0,
        //        q.x0, q.y1 + h, q.s0, q.t0 + dt,
        //        q.x0 + w, q.y1 + h, q.s0 + ds, q.t0 + dt,
        //        q.x0 + w, q.y1, q.s0 + ds, q.t0,

                //invert y??
                q.x0, q.y1 - y_off, q.s0, q.t0 + dt,
                q.x0, q.y1 + h - y_off, q.s0, q.t0,
                q.x0 + w, q.y1 + h - y_off, q.s0 + ds, q.t0,
                q.x0 + w, q.y1 - y_off, q.s0 + ds, q.t0 + dt
            };

            // draw our stuff, update buffer
            dengioo_subdata(GL_ARRAY_BUFFER, 0, quad.array.size, vertices);
            DENGIOO_CHECKGL;

            /* for text, we need to sequence draw since
             * everything is same quad, different data
             */
            dengioo_draw_sequence_draw();
        }
    }
    dengioo_draw_sequence_end();
    _dengioogui_endquad();

    if(dengioo_entrygl_get_enabled())
    {
        // return entry stuff
        dengioo_texture_bind(GL_TEXTURE_2D, &entry_tex);
        glActiveTexture(entry_activetex);
        DENGIOO_CHECKGL;
    }
}

void dengioogui_panel(float x, float y, float width, float height, Texture* texture, float* uv, float* rgba)
{
    DENGIOO_DEBUG_ENTER;

    if(!initgui)
        return;

    // get entry stuff
    Texture entry_tex;
    int entry_activetex = 0;
    if(dengioo_entrygl_get_enabled())
    {
        dengioo_entrygl_texture(GL_TEXTURE_2D, &entry_tex);
        dengioo_entrygl_texture_active(&entry_activetex);
    }

    //set texture
    glActiveTexture(GL_TEXTURE0);
    DENGIOO_CHECKGL;
    if(texture)
        dengioo_texture_bind(GL_TEXTURE_2D, texture);
    else
        dengioo_texture_bind(GL_TEXTURE_2D, &dftpaneltex);

    //set col
    float white[4] = {0.0f, 0.0f, 0.0f, PANEL_ALPHA};
    Shader* shader = &gui_panel;
    if(paneldiscard)
        shader = &gui_discard;

    dengioo_shader_use(shader);
    if(!rgba)
        dengioo_shader_current_set_vec4("col", white);
    else
        dengioo_shader_current_set_vec4("col", rgba);

    if(paneldiscard)
        dengioo_shader_set_float(shader, "threshold", discardthreshold);

    _dengioogui_projectquad();
    //start seq
    _dengioogui_beginquad();
    dengioo_draw_sequence_start(&quad, shader);
    //bind abuf since will change it below
    dengioo_buffer_bind(GL_ARRAY_BUFFER, &quad.array);

    float vertices[]=
    {
                      // Vert,   TexCoord
                x,          y, 0.0f, 0.0f,
                x, y + height, 0.0f, 1.0f,
        x + width, y + height, 1.0f, 1.0f,
        x + width,          y, 1.0f, 0.0f,
    };
    dengioo_subdata(GL_ARRAY_BUFFER, 0, quad.array.size, vertices);
    DENGIOO_CHECKGL;
    dengioo_draw_sequence_draw();
    dengioo_draw_sequence_end();
    _dengioogui_endquad();

    // return entry stuff
    if(dengioo_entrygl_get_enabled())
    {
        glActiveTexture(entry_activetex);
        dengioo_texture_bind(GL_TEXTURE_2D, &entry_tex);
        DENGIOO_CHECKGL;
    }
}


int dengioogui_button(float x,float y, float width, float height, const char* text, float* rgba)
{
    DENGIOO_DEBUG_ENTER;

    int down = 0;
    int inregion = 0;
#ifdef DENGIOO_ANDROID
    inregion = dengioo_input_get_touch(x, y, width, height);
#else
    double mx = dengioo_input_get_mousepos_x();
    double my = dengioo_input_get_mousepos_y();
    inregion = mx >= x && mx <= (x + width) &&
            my >= y && my <= (y + height);
#endif

    float hover[4] = {0.2f, 0.2f, 0.2f, PANEL_ALPHA};
    float press[4] = {0.02f, 0.02f, 0.02f, PANEL_ALPHA};
    if(rgba)
    {
        for(int i = 0; i < 3; i++)
            hover[i] += rgba[i];
        hover[3] = rgba[3];
    }else
    {
        for(int i = 0; i < 3; i++)
            hover[i] += 0.01f;
    }

    if(inregion){

        /* TODO: check if its possible to connect a mouse and have hover on android
         * also define can be misleading since its just onscreen input,
         * which can be any device. even ios, (NOT THAT I'LL EVEN WRITE IOS CODE LOL)*/
#ifndef DENGIOO_ANDROID
        if(!dengioo_input_get_mousebtn(0))
        {
            dengioogui_panel(x, y, width, height, NULL, NULL, hover);
        }else{
#endif
            if(rgba)
            {
                for(int i = 0; i < 3; i++)
                    press[i] += rgba[i];
                press[3] = rgba[3];
            }else
            {
                for(int i = 0; i < 3; i++)
                    press[i] += 0.005f;
            }
            dengioogui_panel(x, y, width, height, NULL, NULL, press);
#ifdef DENGIOO_ANDROID
            down = btnrepeatable ?
                dengioo_input_get_touch(x, y, width, height) :
                dengioo_input_get_touch_once(x, y, width, height);


#else
            down = btnrepeatable ? 
                dengioo_input_get_mousebtn(DENGIOO_INPUT_MSEBTN_PRIMARY) :
                dengioo_input_get_mousebtn_once(DENGIOO_INPUT_MSEBTN_PRIMARY);
#endif
#ifndef DENGIOO_ANDROID
        }
#endif
    } else {
        dengioogui_panel(x, y, width, height, NULL, NULL, rgba);
    }

    int scissor = glIsEnabled(GL_SCISSOR_TEST);
    DENGIOO_CHECKGL;
    if(!scissor)
    {
        glEnable(GL_SCISSOR_TEST);
        DENGIOO_CHECKGL;
    }
    glScissor(x, y, width, height);
    DENGIOO_CHECKGL;

    float txtoffst = (height / 2) - (_fontsz / 4);
    dengioogui_text(x + (txtoffst / 2), y + txtoffst, text, NULL);

    if(!scissor)
    {
        glDisable(GL_SCISSOR_TEST);
        DENGIOO_CHECKGL;
    }

    return down;
}

float dengioogui_get_fontsz()
{
    return _fontsz;
}

void dengioogui_set_panel_discard(int state)
{
    paneldiscard = state;
}

void dengioogui_set_panel_discard_threshold(float threshold)
{
    discardthreshold = threshold;
}

void dengioogui_use_subdata(int state)
{
    if(state){
        dengioo_subdata = glBufferSubData;
    }
    else{
        dengiooutils_logging_log("WARNING::Using glBufferData for GUI instead");
        dengioo_subdata = notreallysubdata;
    }
}

