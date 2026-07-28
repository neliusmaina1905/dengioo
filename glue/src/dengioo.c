#include "dengioo/dengioo.h"
#include "dengioo-utils/assets.h"
#include "dengioo.ini.h"
#include <string.h> //memset
static DengiooInitOpts DENGIOO_INIT_OPTS;
int DENGIOO_HAS_GOT_INIT_OPTS = 0;
extern unsigned char LICENSE_md[];
extern unsigned char dengioo_ini[];
extern unsigned int dengioo_ini_ln;

typedef struct
{
    const char* key;
    DengiooType type;
    void* address;
}DengiooInitConfKey;

DengiooInitConfKey confkeys[] =
{
    {"window_width", DENGIOOUTILS_TYPE_INT32, &DENGIOO_INIT_OPTS.window_width},
    {"window_height", DENGIOOUTILS_TYPE_INT32, &DENGIOO_INIT_OPTS.window_height},
    {"window_msaa", DENGIOOUTILS_TYPE_INT32, &DENGIOO_INIT_OPTS.window_msaa},
    {"window_swapinterval", DENGIOOUTILS_TYPE_INT32, &DENGIOO_INIT_OPTS.window_swapinterval},
    {"font_size", DENGIOOUTILS_TYPE_FLOAT, &DENGIOO_INIT_OPTS.font_size},
    {"font_bitmapsize", DENGIOOUTILS_TYPE_INT32, &DENGIOO_INIT_OPTS.font_bitmapsize},
    {"cache_shaders", DENGIOOUTILS_TYPE_INT32, &DENGIOO_INIT_OPTS.cache_shaders},
    {"gl_min", DENGIOOUTILS_TYPE_INT32, &DENGIOO_INIT_OPTS.gl_min},
    {"gl_max", DENGIOOUTILS_TYPE_INT32, &DENGIOO_INIT_OPTS.gl_max},
    {"gl_core", DENGIOOUTILS_TYPE_INT32, &DENGIOO_INIT_OPTS.gl_core},
    {"gui_subdata", DENGIOOUTILS_TYPE_INT32, &DENGIOO_INIT_OPTS.gui_subdata},
};

#ifdef DENGIOO_ANDROID
void backbutton_func(struct android_app* app);
#endif


#ifdef DENGIOO_ANDROID
int _dengioo_backbutton_pressed = 0;
#endif

const char* dengioo_get_license()
{
    return (const char*)LICENSE_md;
}

DengiooInitOpts* dengioo_init_get_opts()
{
    if(DENGIOO_HAS_GOT_INIT_OPTS)
        return &DENGIOO_INIT_OPTS;

    memset(&DENGIOO_INIT_OPTS, 0, sizeof(DENGIOO_HAS_GOT_INIT_OPTS));

    //ALLOCATE FILESYS DIRECTORIES
    dengiooutils_filesys_init();

#ifdef DENGIOO_ANDROID
    if(dengiooutils_android_get_app() == NULL)
    {
        dengiooutils_logging_log("ERROR::ENSURE, you have used dengiooutils_android_set_app in your android_main before using using any dengioo_init* function");
        return NULL;
    }
#endif
    DENGIOO_INIT_OPTS.window_createnative = 1;
    DENGIOO_INIT_OPTS.window_title = "Dengioo!";

    DENGIOO_INIT_OPTS.enable_backfaceculling = 1;
    DENGIOO_INIT_OPTS.enable_depth = 1;

#ifdef DENGIOO_ANDROID
    /*
     * in most cases don't need logthr.
     * just android (to redirect stdout to logcat)
     * and dengitor (to redirect stdout to logging widget)
     */
    DENGIOO_INIT_OPTS.enable_logthread = 1;
#ifdef DENGIOO_LIGHTING_SHADOW3D
        dengiooutils_logging_log("WARNING::Shadow3D compiled and enabled on mobile, its highly recommened you recompile and disable to avoid a huge performance penalty");
#endif
    
#endif

    const size_t prtbf_sz = 2048;
    char* prtbf = (char*) malloc(prtbf_sz);

    snprintf(prtbf, prtbf_sz, "%s/dengioo", dengiooutils_filesys_get_filesdir());

    if(!dengiooutils_os_direxist(prtbf))
        dengiooutils_os_mkdir(prtbf);

    snprintf(prtbf, prtbf_sz, "%s/dengioo/dengioo.ini",
             dengiooutils_filesys_get_filesdir());

    Conf* conf = dengiooutils_confserialize_new(prtbf, '=');
    FILE* f_conf = fopen(prtbf, "rb");
    if(f_conf == NULL)
    {
        f_conf = fopen(prtbf, "wb");
        dengiooutils_logging_log("TODO::create new init conf %s", prtbf);
        fwrite(dengioo_ini, 1, dengioo_ini_ln, f_conf);
        fclose(f_conf);
    }
    
    dengiooutils_confserialize_load(conf, 1);
    dengiooutils_logging_log("INFO::loaded init conf %s", prtbf);

    snprintf(prtbf, prtbf_sz, 
            "%s/dengioo/dengioo.%s.ini",
            dengiooutils_filesys_get_filesdir(),
            DENGIOO_INIT_CONF_VERSION);
    f_conf = fopen(prtbf, "rb");
    if(f_conf == NULL)
    {
        f_conf = fopen(prtbf, "wb");
        dengiooutils_logging_log("TODO::create %s init conf %s", DENGIOO_INIT_CONF_VERSION, prtbf);
        fwrite(dengioo_ini, 1, dengioo_ini_ln, f_conf);
        fclose(f_conf);
    }
    
    const char* currentconfver = dengiooutils_confserialize_get_value("version", conf);
    if(currentconfver == NULL ||
            strcmp(currentconfver, DENGIOO_INIT_CONF_VERSION) != 0)
    {
        dengiooutils_logging_log("WARNING::your current version of dengioo.ini may outdated! Consider migrating from %s.\n"
                "you could try running on unix (inside %s)\n\t"
                "diff -Naur dengioo.ini dengioo.%s.ini > dengioo.%s.patch\n\t"
                "patch -p0 < dengioo.%s.patch", 
                prtbf, prtbf,
                DENGIOO_INIT_CONF_VERSION,
                DENGIOO_INIT_CONF_VERSION,
                DENGIOO_INIT_CONF_VERSION);
    }

    /*TODO: conf migration / versioning?? */
    /*else {*/
        /*fseek(f_conf, 0, SEEK_END);*/
        /*if(ftell(f_conf) != dengioo_ini_len)*/
        /*{*/
            /*f_conf = fopen(prtbf, "wb");*/
            /*fwrite(dengioo_ini, 1, dengioo_ini_len, f_conf);*/
            /*fclose(f_conf);*/
        /*}*/
    /*}*/

    for(size_t i = 0; i < DENGIOO_ARY_SZ(confkeys); i++)
    {
        const char* k = dengiooutils_confserialize_get_value(confkeys[i].key, conf);
        if(k == NULL){
            dengiooutils_logging_log("WARNING::conf doesn't have needed key [ %s ], please migrate or delete this invalid config file", confkeys[i].key);
            continue;
        }
        dengiooutils_types_parse(confkeys[i].type, k, confkeys[i].address);
    }

    dengiooutils_confserialize_free(conf);

    free(prtbf);

    DENGIOO_HAS_GOT_INIT_OPTS = 1;

    return &DENGIOO_INIT_OPTS;
}


int dengioo_init()
{
    //DEBUGGING, INCASE OF SIGSEGV OR SIGABRT
    dengiooutils_debug_init();

    DengiooInitOpts* opts = &DENGIOO_INIT_OPTS; 

    if(!DENGIOO_HAS_GOT_INIT_OPTS)
        opts = dengioo_init_get_opts();

    /* this fails if app isn't set on android since it returns NULL */
    if(opts == NULL)
        return 0;

    if(DENGIOO_INIT_OPTS.window_msaa)
        dengioo_window_request_MSAA(DENGIOO_INIT_OPTS.window_msaa);

    if(DENGIOO_INIT_OPTS.gl_max)
        dengioo_window_request_GL(DENGIOO_INIT_OPTS.gl_max,
                                  DENGIOO_INIT_OPTS.gl_min,
                                  DENGIOO_INIT_OPTS.gl_core);

    //All this to GL initialization
    if(DENGIOO_INIT_OPTS.window_createnative)
    {
        if(!dengioo_window_init())
        {
            dengiooutils_logging_log("ERROR::Cannot init window");
            return 0;
        }
#ifdef DENGIOO_ANDROID
        if(DENGIOO_INIT_OPTS.android_handlebackbutton){
            dengiooutils_android_handle_backbutton(1);
            dengiooutils_android_set_backbuttonfunc(backbutton_func);
        }
#endif

        DENGIOO_INIT_OPTS.window = dengioo_window_create(DENGIOO_INIT_OPTS.window_width, DENGIOO_INIT_OPTS.window_height, DENGIOO_INIT_OPTS.window_title, NULL);
        if(!DENGIOO_INIT_OPTS.window)
        {
            dengiooutils_logging_log("ERROR::Cannot create window");
            return 0;
        }

         if(!dengioo_window_makecurrent(DENGIOO_INIT_OPTS.window))
         {
             dengiooutils_logging_log("ERROR::Cannot makecurrent window");
             return 0;
         }
         dengioo_window_set_swapinterval(DENGIOO_INIT_OPTS.window,
                                         DENGIOO_INIT_OPTS.window_swapinterval);
         /*
          * set window to poll for input. not really necessary since
          * make current alreadt does this
          */
         dengioo_input_set_input( dengioo_window_get_input(DENGIOO_INIT_OPTS.window));
    }

    if(DENGIOO_INIT_OPTS.gl_loaddefault)
    {
        //use default glad loader
        if(!gladLoadGL())
        {
            dengiooutils_logging_log("ERROR::Cannot gladLoadGL");
            return 0;
        }

    }else
    {
        //use window loader
        if(!dengioo_window_loadgl(DENGIOO_INIT_OPTS.window))
        {
            dengiooutils_logging_log("ERROR::Cannot dengioo_window_loadgl");
            return 0;
        }
    }

    //caching
    dengioo_texture_set_texturecache(DENGIOO_INIT_OPTS.cache_textures);
    dengioo_shader_set_shadercache(DENGIOO_INIT_OPTS.cache_shaders);
    dengioogui_use_subdata(DENGIOO_INIT_OPTS.gui_subdata);

    int viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);

    int samples;
    glGetIntegerv(GL_SAMPLES, &samples);
    const char* GL = (const char*)glGetString(GL_VERSION);
    const char* GLSL = (const char*)glGetString(GL_SHADING_LANGUAGE_VERSION);
    const char* VENDOR = (const char*)glGetString(GL_VENDOR);
    const char* RENDERDER = (const char*)glGetString(GL_RENDERER);
    char msaastr[9];
    if(samples)
        snprintf(msaastr, 9, "%dx MSAA", samples);
    else
        snprintf(msaastr, 9, "NO MSAA");

    dengiooutils_logging_log("TODO::DENGIOO : %s, BuildType: %s", DENGIOO_VERSION, CMAKE_BUILD_TYPE);
    dengiooutils_logging_log("INFO::GL : %s\nGLSL : %s\nVENDOR : %s\nRENDERDER : %s\n"
                             "VIEWPORT : %dx%d %s swapinterval(requested):%d",
                             GL, GLSL, VENDOR, RENDERDER,
                             viewport[2], viewport[3], msaastr, DENGIOO_INIT_OPTS.window_swapinterval);

    //GUI. SET FONT TOO
    if(!dengioogui_init())
        return 0;

    dengioogui_set_font(NULL, DENGIOO_INIT_OPTS.font_size, DENGIOO_INIT_OPTS.font_bitmapsize);

    //SEED RNG. NOT MT-SAFE!(AFAIK)
    dengiooutils_rng_set_seedwithtime();


    //INIT SCRIPTING
    dengiooscript_init();

    //depth testing ✅
    if(DENGIOO_INIT_OPTS.enable_depth)
        glEnable(GL_DEPTH_TEST);

    //backface culling. save draw calls ✅
    if(DENGIOO_INIT_OPTS.enable_backfaceculling)
        glEnable(GL_CULL_FACE);

    /*
     * should be one of the last thing to init so we get as much 
     * init info into stdout in case of crash
     */
    if(DENGIOO_INIT_OPTS.enable_logthread)
        dengiooutils_logging_init();

    dengiooutils_assets_zip_load(NULL);
    
    return 1;
}

void dengioo_terminate()
{
    dengiooutils_assets_zip_free();
    dengioogui_terminate();
    dengiooutils_filesys_terminate();

    dengiooscript_terminate();
    if(DENGIOO_INIT_OPTS.enable_logthread)
        dengiooutils_logging_terminate();

    if(DENGIOO_INIT_OPTS.window_createnative)
    {
        dengioo_window_destroy(DENGIOO_INIT_OPTS.window);
        dengioo_window_terminate();
    }

    /* last to term to ensure trace dumped */
    dengiooutils_debug_terminate();
}

int dengioo_update()
{
    dengiooutils_timer_update();
    if(DENGIOO_INIT_OPTS.window_createnative){
        dengioo_window_swapbuffers(DENGIOO_INIT_OPTS.window);
        dengioo_window_poll(DENGIOO_INIT_OPTS.window);
    }
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
#ifdef DENGIOO_ANDROID
/* we need to still poll even when not in focus
 * so we can recreate egl context on resume
 */
    while(!dengiooutils_android_get_activityfocused())
    {
        dengiooutils_android_pollevents();
        if(!dengiooutils_android_iswindowrunning())
            break;
    }
    if(_dengioo_backbutton_pressed){
        _dengioo_backbutton_pressed = 0;
        return 0;
    }
#endif
    if(DENGIOO_INIT_OPTS.window_createnative)
        return dengioo_window_isrunning(DENGIOO_INIT_OPTS.window);
    else
        return 1;
}

int dengioo_load_asset(const char* path, void** mem, size_t* length)
{
    return dengiooutils_assets_load(path, mem, length);
}

void dengioo_input_swinput_joystick(
        int x, int y, int dim, 
        int snap_lim,
        Texture* clamp, float* clamp_color_vec4,
        Texture* handle, float* handle_color_vec4, 
        float* outx, float* outy,
        SWInput_Joystick* joystick)
{
    float hwinput_x, hwinput_y;
    vec2 output;

    /* TODO: we use mouse for now. use touches too */
    joystick->isdown = dengioo_input_get_mousebtn(DENGIOO_INPUT_MSEBTN_PRIMARY);
    hwinput_x = dengioo_input_get_mousepos_x();
    hwinput_y = dengioo_input_get_mousepos_y();

    int joyx = x;
    int joyy = y;
    int joyhanddim = dim / 2;
    int joyhandx, joyhandy;

    int sqregionoffset = 
        snap_lim ?
        snap_lim : dim;

    /*TODO: doesn't consider the center of joystick. the user 
     * wont notice anyway (0_-), (-_-), (0_-)
     */
    int inregion = hwinput_x >= x - sqregionoffset && hwinput_x <= x + sqregionoffset &&
        hwinput_y >= y - sqregionoffset && hwinput_y <= y + sqregionoffset;

    if(snap_lim)
    {
        joyx = hwinput_x - (dim / 2.0f);
        joyy = hwinput_y - (dim / 2.0f);
        if(inregion && !joystick->isregion_ondown)
        {
            joystick->snap_x = joyx;;
            joystick->snap_y = joyy;
            joystick->isregion_ondown = 1;
        }

        if(joystick->isdown)
        {
            joyx = joystick->snap_x;
            joyy = joystick->snap_y;
        }
    }else {
        if(joystick->isdown && inregion)
            joystick->isregion_ondown = 1;
    }
    
    if(joystick->isdown && joystick->isregion_ondown){
        joyhandx = hwinput_x - (joyhanddim / 2.0f);
        joyhandy = hwinput_y - (joyhanddim / 2.0f);
        vec2 a = {joyhandx + (joyhanddim / 2.0f), joyhandy + (joyhanddim / 2.0f)}; 
        vec2 b = {joyx + (dim / 2.0f), joyy + (dim / 2.0f)}; 
        vec2 c;
        glm_vec2_sub(a, b, c);
        float mag = glm_vec2_norm(c);
        if(mag > dim / 2.0f)
        {
            glm_vec2_scale_as(c, dim / 2.0f, c);
        }
        joyhandx = joyx + (joyhanddim / 2.0f) + c[0];
        joyhandy = joyy + (joyhanddim / 2.0f) + c[1];
        glm_vec2_divs(c, dim / 2.0f, output);
;
    }else{
        joyx = x;
        joyy = y;
        joystick->isregion_ondown = 0;
        joyhandx = joyx + (dim / 2.0f) - (joyhanddim / 2.0f);
        joyhandy = joyy + (dim / 2.0f) - (joyhanddim / 2.0f);
        glm_vec2_zero(output);
    }

    *outx = output[0];
    *outy = output[1];

    dengioogui_set_panel_discard(1);
    dengioogui_panel(joyx, joyy, dim, dim, clamp, NULL, clamp_color_vec4);
    dengioogui_panel(joyhandx, joyhandy, joyhanddim, joyhanddim, handle, NULL, handle_color_vec4);
    dengioogui_set_panel_discard(0);
}

#ifdef DENGIOO_ANDROID
void backbutton_func(struct android_app* app)
{
    _dengioo_backbutton_pressed = 1;
}
#endif
