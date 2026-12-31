#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl/lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Screens

enum ScreensEnum {
    _SCREEN_ID_FIRST = 1,
    SCREEN_ID_START = 1,
    SCREEN_ID_PONG = 2,
    SCREEN_ID_TEST = 3,
    _SCREEN_ID_LAST = 3
};

typedef struct _objects_t {
    lv_obj_t *start;
    lv_obj_t *pong;
    lv_obj_t *test;
    lv_obj_t *obj0;
    lv_obj_t *btn_start;
    lv_obj_t *obj1;
    lv_obj_t *btn_test;
    lv_obj_t *obj2;
    lv_obj_t *btn_back_pong;
    lv_obj_t *left_paddle;
    lv_obj_t *right_paddle;
    lv_obj_t *ball;
    lv_obj_t *right_score;
    lv_obj_t *left_score;
    lv_obj_t *btn_back_test;
    lv_obj_t *obj3;
    lv_obj_t *left_up;
    lv_obj_t *left_down;
    lv_obj_t *left_right;
    lv_obj_t *left_left;
    lv_obj_t *right_a;
    lv_obj_t *right_c;
    lv_obj_t *right_b;
    lv_obj_t *right_d;
    lv_obj_t *player_label;
} objects_t;

extern objects_t objects;

void create_screen_start();
void tick_screen_start();

void create_screen_pong();
void tick_screen_pong();

void create_screen_test();
void tick_screen_test();

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/