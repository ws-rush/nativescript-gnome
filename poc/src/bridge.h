#pragma once

#include <js_native_api.h>

napi_status ns_gnome_install(napi_env env);
void ns_gnome_run(napi_env env);
bool ns_gnome_failed(napi_env env);
void ns_gnome_shutdown(napi_env env);
