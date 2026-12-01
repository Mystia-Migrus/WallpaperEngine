#pragma once
#ifndef WPE_APP_H
#define WPE_APP_H
#include <system/WPE_base.h>
#include <windows.h>

WPE_NAMESPACE_BEGIN
class Application {
public:
    static void SetAppInstance(HINSTANCE hInstance) noexcept {
        appInstance = hInstance;
    }

    static HINSTANCE GetAppInstance() noexcept {
        return appInstance;
    }
private:
    static inline HINSTANCE appInstance = nullptr;
};

WPE_NAMESPACE_END
#endif