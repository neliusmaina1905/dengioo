#include <dengioo/dengioo.h>
int main(int argc, char *argv[])
{
    dengioo_init();
    while(dengioo_update()){
        dengioogui_text(50, 50, "Hello There! This is a very basic window...", NULL);
    }
    dengioo_terminate();
}
