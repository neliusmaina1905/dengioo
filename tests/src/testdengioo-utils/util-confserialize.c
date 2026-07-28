#include <dengioo-utils/confserialize.h>
#include <dengioo-utils/logging.h>
int main(int argc, char** argv)
{
    if(argc < 3)
    {
        dengiooutils_logging_log("ERROR::argv[1] = *.conf file, argv[2] = value to find");
    }
    Conf* conf = NULL;

    if(argv[1])
    {
       conf = dengiooutils_confserialize_new(argv[1], '=');

       if(dengiooutils_confserialize_load(conf, 1))
       {
           unsigned int kc = dengiooutils_confserialize_get_keycount(conf);
           dengiooutils_logging_log("INFO::keys : %u", kc);
           char* asset = NULL;

           if(argv[2])
               asset = dengiooutils_confserialize_get_value(argv[2], conf);

           if(asset)
               dengiooutils_logging_log("INFO::%s -> %s", argv[2], asset);
           else
               dengiooutils_logging_log("ERROR::%s key not found!", argv[2]);

           dengiooutils_confserialize_free(conf);
       }
    }

    //Create a conf
    conf = dengiooutils_confserialize_new("test.ini", '=');

    if(conf)
    {
        //put a block
        dengiooutils_confserialize_put_block("this is a block", conf);
        //put some strings
        dengiooutils_confserialize_put("hello", "world", conf);
        dengiooutils_confserialize_put("lorem", "ipsum", conf);
        //put newline
        dengiooutils_confserialize_put_newline(conf);
        dengiooutils_confserialize_put("some_int", "2", conf);
        dengiooutils_confserialize_put("some_float", "2.3", conf);

        dengiooutils_confserialize_put_comment("this comment wont load", conf);
        //mess with utf-8 a lil
        dengiooutils_confserialize_put("ТУРБО", "ПУШКА", conf);

        //write
        size_t write = dengiooutils_confserialize_write(conf);
        dengiooutils_logging_log("INFO::write %zu bytes to test.ini", write);

        dengiooutils_confserialize_free(conf);
    }
}
