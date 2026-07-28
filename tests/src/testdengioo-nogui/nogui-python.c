#include <dengioo/dengioo.h>
#include <dengioo-script/python/python.h>

int main(int argc, char *argv[])
{
    dengiooutils_filesys_init();
    dengiooscript_init();
    const char* src=
            "import dengioo.common as common\n"
            "import dengioo.scene as scene\n"
            "import dengioo.filesys as filesys\n"
            "import dengioo.logging as logging\n"
            "def start():\n"
            "    print('Hello World')\n"
            "    logging.log('INFO::filesdir: ' + filesys.get_filesdir())\n"
            ;
    Script s;
    if(dengiooscript_python_compile(src, "_dengioo_internal/nogui.py", &s))
    {
        dengiooscript_python_call(&s, DENGIOO_SCRIPT_FUNC_START, NULL);
    }
    dengiooscript_terminate();
    dengiooutils_filesys_terminate();
    return 0;
}
