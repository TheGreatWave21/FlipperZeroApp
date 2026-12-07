#include "flipper_zero_app.h"

#include <furi.h>
#include <gui/gui.h>

static bool flipper_zero_app_custom_event_callback(void* context, uint32_t event) {
    furi_assert(context);
    FlipperZeroApp* app = context;
    return scene_manager_handle_custom_event(app->scene_manager, event);
}

static bool flipper_zero_app_back_event_callback(void* context) {
    furi_assert(context);
    FlipperZeroApp* app = context;
    return scene_manager_handle_back_event(app->scene_manager);
}

static const AppSceneOnEnterCallback flipper_zero_app_scene_on_enter_handlers[] = {
    flipper_zero_app_scene_menu_on_enter,
    flipper_zero_app_scene_hello_on_enter,
};

static const AppSceneOnEventCallback flipper_zero_app_scene_on_event_handlers[] = {
    flipper_zero_app_scene_menu_on_event,
    flipper_zero_app_scene_hello_on_event,
};

static const AppSceneOnExitCallback flipper_zero_app_scene_on_exit_handlers[] = {
    flipper_zero_app_scene_menu_on_exit,
    flipper_zero_app_scene_hello_on_exit,
};

static const SceneManagerHandlers flipper_zero_app_scene_handlers = {
    .on_enter_handlers = flipper_zero_app_scene_on_enter_handlers,
    .on_event_handlers = flipper_zero_app_scene_on_event_handlers,
    .on_exit_handlers = flipper_zero_app_scene_on_exit_handlers,
    .scene_num = FlipperZeroAppSceneNum,
};

static FlipperZeroApp* flipper_zero_app_alloc(void) {
    FlipperZeroApp* app = malloc(sizeof(FlipperZeroApp));

    app->scene_manager = scene_manager_alloc(&flipper_zero_app_scene_handlers, app);

    app->view_dispatcher = view_dispatcher_alloc();
    view_dispatcher_set_event_callback_context(app->view_dispatcher, app);
    view_dispatcher_set_custom_event_callback(
        app->view_dispatcher, flipper_zero_app_custom_event_callback);
    view_dispatcher_set_navigation_event_callback(
        app->view_dispatcher, flipper_zero_app_back_event_callback);
    view_dispatcher_attach_to_gui(
        app->view_dispatcher, furi_record_open(RECORD_GUI), ViewDispatcherTypeFullscreen);

    app->menu = menu_alloc();
    view_dispatcher_add_view(
        app->view_dispatcher, FlipperZeroAppViewMenu, menu_get_view(app->menu));

    app->widget = widget_alloc();
    view_dispatcher_add_view(
        app->view_dispatcher, FlipperZeroAppViewHello, widget_get_view(app->widget));

    return app;
}

static void flipper_zero_app_free(FlipperZeroApp* app) {
    furi_assert(app);

    view_dispatcher_remove_view(app->view_dispatcher, FlipperZeroAppViewHello);
    view_dispatcher_remove_view(app->view_dispatcher, FlipperZeroAppViewMenu);

    widget_free(app->widget);
    menu_free(app->menu);
    view_dispatcher_free(app->view_dispatcher);
    scene_manager_free(app->scene_manager);

    furi_record_close(RECORD_GUI);
    free(app);
}

int32_t flipper_zero_app_app(void* p) {
    UNUSED(p);

    FlipperZeroApp* app = flipper_zero_app_alloc();

    scene_manager_next_scene(app->scene_manager, FlipperZeroAppSceneMenu);

    view_dispatcher_run(app->view_dispatcher);

    flipper_zero_app_free(app);
    return 0;
}
