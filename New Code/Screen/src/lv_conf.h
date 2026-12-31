#ifndef __ASSEMBLY__

#ifndef LV_CONF_H
#define LV_CONF_H

#include <stdint.h>

#define LV_COLOR_FORMAT_DEFAULT LV_COLOR_FORMAT_RGB565

#define LV_USE_STDLIB_MALLOC    LV_STDLIB_CUSTOM
#define LV_USE_STDLIB_STRING    LV_STDLIB_BUILTIN
#define LV_USE_STDLIB_SPRINTF   LV_STDLIB_BUILTIN

#ifdef __cplusplus
extern "C" {
#endif
void *ps_malloc(size_t size);
void *ps_realloc(void *ptr, size_t size);
void free(void *ptr);
#ifdef __cplusplus
}
#endif

#define LV_MALLOC_CUSTOM_INCLUDE <stdlib.h>
#define lv_malloc_core(size)         ps_malloc(size)
#define lv_realloc_core(ptr, size)   ps_realloc(ptr, size)
#define lv_free_core(ptr)            free(ptr)

#define LV_DEF_REFR_PERIOD 16

#define LV_FONT_MONTSERRAT_8  1
#define LV_FONT_MONTSERRAT_10 1
#define LV_FONT_MONTSERRAT_12 1
#define LV_FONT_MONTSERRAT_14 1
#define LV_FONT_MONTSERRAT_16 1
#define LV_FONT_MONTSERRAT_18 1
#define LV_FONT_MONTSERRAT_20 1
#define LV_FONT_MONTSERRAT_22 1
#define LV_FONT_MONTSERRAT_24 1
#define LV_FONT_MONTSERRAT_26 1
#define LV_FONT_MONTSERRAT_28 1
#define LV_FONT_MONTSERRAT_30 1
#define LV_FONT_MONTSERRAT_32 1
#define LV_FONT_MONTSERRAT_34 1
#define LV_FONT_MONTSERRAT_36 1
#define LV_FONT_MONTSERRAT_38 1
#define LV_FONT_MONTSERRAT_40 1
#define LV_FONT_MONTSERRAT_42 1
#define LV_FONT_MONTSERRAT_44 1
#define LV_FONT_MONTSERRAT_46 1
#define LV_FONT_MONTSERRAT_48 1

#define LV_FONT_DEFAULT &lv_font_montserrat_14

#define LV_USE_LABEL     1
#define LV_USE_BUTTON    1
#define LV_USE_BAR       1
#define LV_USE_SLIDER    1
#define LV_USE_IMAGE     1

#define LV_USE_VECTOR_GRAPHIC 0
#define LV_USE_THORVG_INTERNAL 0

#endif /* LV_CONF_H */

#endif /* __ASSEMBLY__ */
