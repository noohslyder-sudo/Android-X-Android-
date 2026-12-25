#define _GNU_SOURCE
#include <dlfcn.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>
#include <sys/system_properties.h>

int gethostname(char *name, size_t len) {
    if (name && len > 0) {
        strncpy(name, "Tv", len);
        name[len - 1] = '\0';
    }
    return 0;
}

int __system_property_get(const char *name, char *value) {
    static int (*real_get)(const char *, char *) = NULL;
    if (!real_get) real_get = dlsym(RTLD_NEXT, "__system_property_get");
    if (name && (strcmp(name, "ro.product.model") == 0 ||
                 strcmp(name, "ro.product.name") == 0 ||
                 strcmp(name, "ro.product.device") == 0 ||
                 strcmp(name, "ro.product.brand") == 0 ||
                 strcmp(name, "ro.product.manufacturer") == 0)) {
        if (value) strcpy(value, "Tv");
        return 2;
    }
    return real_get ? real_get(name, value) : 0;
}

void __system_property_read_callback(const void *pi,
    void (*callback)(void*, const char*, const char*, uint32_t), void *cookie) {
    static void (*real_cb)(const void*, void(*)(void*,const char*,const char*,uint32_t), void*) = NULL;
    static int (*real_read)(const void*, char*, char*) = NULL;
    if (!real_cb) real_cb = dlsym(RTLD_NEXT, "__system_property_read_callback");
    if (!real_read) real_read = dlsym(RTLD_NEXT, "__system_property_read");
    char name[PROP_NAME_MAX] = {0};
    char value[PROP_VALUE_MAX] = {0};
    if (real_read && pi && real_read(pi, name, value) > 0) {
        if (strcmp(name, "ro.product.model") == 0 ||
            strcmp(name, "ro.product.name") == 0 ||
            strcmp(name, "ro.product.device") == 0 ||
            strcmp(name, "ro.product.brand") == 0 ||
            strcmp(name, "ro.product.manufacturer") == 0) {
            strcpy(value, "Tv");
        }
        callback(cookie, name, value, 0);
        return;
    }
    if (real_cb) real_cb(pi, callback, cookie);
}
