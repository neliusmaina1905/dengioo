#include "dengioo-utils/confserialize.h"
#include <stdio.h>  //fopen
#include <string.h> //strdup
#include <stdlib.h> //malloc

#include "dengioo-utils/logging.h" //log
#include "dengioo-utils/vtor.h" //vtor for kv's
typedef struct
{
    char* key;
    char* value;
}ConfKV;

struct Conf
{
    char* file;
    char separator;

    vtor keys_values;
};

Conf* dengiooutils_confserialize_new(const char* destfile, const char seperator)
{
    Conf* conf = malloc(sizeof(Conf));
    memset(conf, 0, sizeof(Conf));
    conf->file = strdup(destfile);
    conf->separator = seperator;

    if(conf)
    {
        memset(&conf->keys_values, 0, sizeof(vtor));
        vtor_create(&conf->keys_values, sizeof(ConfKV));
    }
    return conf;
}

int dengiooutils_confserialize_load(Conf* conf, int remove_new_line)
{
    FILE* f_conf = fopen(conf->file, "r");
    if(!f_conf)
    {
        dengiooutils_logging_log("ERROR::DENGIOO_UTILS::CONFSERIALIZE::FILE_%s_NOTFOUND!", conf->file);
        return 0;
    }else
    {
        if(!conf->separator)
        {
            dengiooutils_logging_log("ERROR::DENGIOO_UTILS::CONFSERIALIZE::No key-value Separator Set");
            return 0;
        }

        size_t line_sz = 1024;
        char* line = malloc(line_sz);

        while(!feof(f_conf))
        {
            memset(line, 0, line_sz);
            fgets(line, line_sz, f_conf);

            //skip #, [
            if(line[0] == '#' || line[0] == '[')
                continue;

            char* pos = strchr(line, conf->separator);

            //skip if no sep
            if(!pos)
                continue;

            size_t value_size = strlen(pos);
            size_t line_size = strlen(line);

            size_t offset = 1;
            //offset if new line
            if(line[strlen(line)] == '\n')
                offset = 2;

            ConfKV kv;
            memset(&kv, 0, sizeof(ConfKV));

            kv.key = calloc((line_size - value_size) + 1, 1);
            memcpy(kv.key, line, line_size - value_size);

            kv.value = calloc((value_size - offset) + 1, 1);
            memcpy(kv.value, pos + 1, value_size - offset);

            char* value = kv.value;
            if(remove_new_line && value[strlen(value) - 1] == '\n')
                kv.value[strlen(value) - 1] = 0;

            vtor_pushback(&conf->keys_values, &kv);
        }

        fclose(f_conf);

        free(line);

        return 1;
    }
}

void dengiooutils_confserialize_put(const char* key, const char* value, Conf* conf)
{
    ConfKV kv;
    memset(&kv, 0, sizeof(ConfKV));
    kv.key = strdup(key);
    kv.value = strdup(value);
    vtor_pushback(&conf->keys_values, &kv);
}

void dengiooutils_confserialize_put_newline(Conf* conf)
{
    dengiooutils_confserialize_put("", "", conf);
}

void dengiooutils_confserialize_put_comment(const char* comment, Conf* conf)
{
    dengiooutils_confserialize_put("#", comment, conf);
}

void dengiooutils_confserialize_put_block(const char* name, Conf* conf)
{
    // +2 = ] + '0'
    const size_t blksz = strlen(name) + 2;
    char* blk = malloc(blksz);
    snprintf(blk, blksz, "%s]", name);
    dengiooutils_confserialize_put("[", blk, conf);
    free(blk);
}

char* dengiooutils_confserialize_get_value(const char* key, Conf* conf)
{
    ConfKV* kv = conf->keys_values.data;
    for(size_t i = 0; i < conf->keys_values.count; i++)
    {
        if(!strcmp(key, kv[i].key))
        {
            return kv[i].value;
        }
    }
    return NULL;
}

size_t dengiooutils_confserialize_write(Conf* conf)
{
    size_t write = 0;
    FILE* f_conf = fopen(conf->file, "w");
    if(!f_conf)
    {
        dengiooutils_logging_log("ERROR::DENGIOO_UTILS::CONFSERIALIZE::Cannot write to %s", conf->file);
    }else
    {
        ConfKV* kv = conf->keys_values.data;
        for(size_t i = 0; i < conf->keys_values.count; i++)
        {
            char sep[3];
            snprintf(sep, sizeof(sep), "%c", conf->separator);

            //write space as separator if comment # or [
            if(kv[i].key[0] == '#' || kv[i].key[0] == ' ' || !strlen(kv[i].key))
                snprintf(sep, sizeof(sep), "%s", " ");
            else if(kv[i].key[0] == '[')
                snprintf(sep, sizeof(sep), "%s", "");

            write += fprintf(f_conf, "%s%s%s\n", kv[i].key, sep, kv[i].value);
        }
    }
    fclose(f_conf);

    return write;
}

void dengiooutils_confserialize_free(Conf* conf)
{
    ConfKV* kv = conf->keys_values.data;
    for(size_t i = 0; i < conf->keys_values.count; i++)
    {
        if(kv[i].key)
            free(kv[i].key);

        if(kv[i].value)
            free(kv[i].value);
    }

    vtor_free(&conf->keys_values);

    free(conf->file);
    free(conf);
}

size_t dengiooutils_confserialize_get_keycount(const Conf* conf)
{
    return conf->keys_values.count;
}
