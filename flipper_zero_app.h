#pragma once

#include <gui/view_dispatcher.h>
#include <gui/scene_manager.h>
#include <gui/modules/menu.h>
#include <gui/modules/widget.h>

typedef enum {
    FlipperZeroAppSceneMenu,
    FlipperZeroAppSceneHello,
    FlipperZeroAppSceneNum,
} FlipperZeroAppScene;

typedef enum {
    FlipperZeroAppViewMenu,
    FlipperZeroAppViewHello,
} FlipperZeroAppView;

typedef enum {
    FlipperZeroAppCustomEventHelloSelected = 1,
} FlipperZeroAppCustomEvent;

typedef struct {
    SceneManager* scene_manager;
    ViewDispatcher* view_dispatcher;
    Menu* menu;
    Widget* widget;
} FlipperZeroApp;

void flipper_zero_app_scene_menu_on_enter(void* context);
bool flipper_zero_app_scene_menu_on_event(void* context, SceneManagerEvent event);
void flipper_zero_app_scene_menu_on_exit(void* context);

void flipper_zero_app_scene_hello_on_enter(void* context);
bool flipper_zero_app_scene_hello_on_event(void* context, SceneManagerEvent event);
void flipper_zero_app_scene_hello_on_exit(void* context);
