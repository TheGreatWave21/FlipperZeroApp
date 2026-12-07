#include "flipper_zero_app.h"

#include <furi.h>

static void flipper_zero_app_menu_item_callback(void* context, uint32_t index) {
    FlipperZeroApp* app = context;
    view_dispatcher_send_custom_event(app->view_dispatcher, index);
}

void flipper_zero_app_scene_menu_on_enter(void* context) {
    FlipperZeroApp* app = context;

    menu_reset(app->menu);
    menu_add_item(
        app->menu,
        "Say hello",
        NULL,
        FlipperZeroAppCustomEventHelloSelected,
        flipper_zero_app_menu_item_callback,
        app);

    view_dispatcher_switch_to_view(app->view_dispatcher, FlipperZeroAppViewMenu);
}

bool flipper_zero_app_scene_menu_on_event(void* context, SceneManagerEvent event) {
    FlipperZeroApp* app = context;

    if(event.type == SceneManagerEventTypeCustom &&
       event.event == FlipperZeroAppCustomEventHelloSelected) {
        scene_manager_next_scene(app->scene_manager, FlipperZeroAppSceneHello);
        return true;
    }

    return false;
}

void flipper_zero_app_scene_menu_on_exit(void* context) {
    FlipperZeroApp* app = context;
    menu_reset(app->menu);
}

void flipper_zero_app_scene_hello_on_enter(void* context) {
    FlipperZeroApp* app = context;

    widget_reset(app->widget);
    widget_add_string_element(
        app->widget, 64, 20, AlignCenter, AlignCenter, FontPrimary, "Hello, Flipper!");
    widget_add_string_element(
        app->widget, 64, 38, AlignCenter, AlignCenter, FontSecondary, "Press back to return");

    view_dispatcher_switch_to_view(app->view_dispatcher, FlipperZeroAppViewHello);
}

bool flipper_zero_app_scene_hello_on_event(void* context, SceneManagerEvent event) {
    UNUSED(context);
    UNUSED(event);
    return false;
}

void flipper_zero_app_scene_hello_on_exit(void* context) {
    FlipperZeroApp* app = context;
    widget_reset(app->widget);
}
