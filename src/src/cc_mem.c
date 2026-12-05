#include "../inc/cc_mem.h"

#if defined(CC_CONFIG_HEADER)
#include CC_CONFIG_HEADER
#elif defined(__has_include)
#if __has_include("cc_conf.h")
#include "cc_conf.h"
#elif __has_include("zst_cc_config.h")
#include "zst_cc_config.h"
#endif
#endif

#ifndef CC_MEM_ALLOC
#include <stdlib.h>
#define CC_MEM_ALLOC(size) malloc(size)
#endif

#ifndef CC_MEM_FREE
#include <stdlib.h>
#define CC_MEM_FREE(ptr) free(ptr)
#endif

void *cc_alloc(size_t size)
{
    return CC_MEM_ALLOC(size);
}

void cc_free(void *ptr)
{
    CC_MEM_FREE(ptr);
}
