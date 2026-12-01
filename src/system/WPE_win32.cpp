#include <system/WPE_win32.h>
#include <random>

using namespace WPE_NAMESPACE::win32;

LRESULT WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParma) {
    Window* wnd = reinterpret_cast<Window*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));

    switch (msg)
    {
    case WM_CREATE:
        SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(reinterpret_cast<LPCREATESTRUCT>(lParma)->lpCreateParams));
        return 0;
    default:
        if(wnd) return wnd->MsgProc(hwnd, msg, wParam, lParma);
    }

    return DefWindowProc(hwnd, msg, wParam, lParma);
}

struct WindowsManager::WindowsManagerImpl {
    void Initialize() {
        WNDCLASSEXA wc;

        wc.cbSize = sizeof(wc);
        wc.style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
        wc.cbClsExtra = 0;
        wc.cbWndExtra = 0;
        wc.hInstance = Application::GetAppInstance();
        wc.lpfnWndProc = WndProc;
        wc.hbrBackground = reinterpret_cast<HBRUSH>(GetStockObject(COLOR_WINDOW));
        wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
        wc.hIconSm = nullptr;
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.lpszClassName = "WPE_APP";
        wc.lpszMenuName = nullptr;

        if(!RegisterClassExA(&wc))
            throw std::runtime_error(Base::format("Failed to register class. \nErrorCode: %ld", GetLastError()));

    }

    WindowID AllocateWindow() {
        WindowID id = GenerateWindowID();
        std::unique_ptr<Window> wnd = std::make_unique<Window>(id);

        if(!wnd->InitializeWindow())
            return WindowID_Error;

        windows.emplace(id, std::move(wnd));

        return id;
    }
        
    // 获取 Window 指针
    Window* GetWindowByID(WindowID id) {
        auto& itor = windows.find(id);
        return itor == windows.end()? nullptr: itor->second.get();
    }

    // 销毁并释放窗口, 解除 ID 和 Window 的绑定
    void DestoryWindowByID(WindowID id) {
        auto& itor = windows.find(id);
        if(itor != windows.end())
            windows.erase(itor);
    }
    
    void Release() {
        for(auto& item: windows)
            item.second.reset();
    }

private:
    WindowID GenerateWindowID() {
        std::default_random_engine e;
        std::uniform_int_distribution<unsigned int> u(1, 0xffffffff - 1);
        e.seed(time(0));

        WindowID id = u(e);

        while(windows.find(id) != windows.end()) id = u(e);

        return id;
    }

    std::unordered_map<WindowID, std::unique_ptr<Window>> windows;

};

WindowsManager::WindowsManager(): pImpl(std::make_unique<WindowsManagerImpl>()) {
    
}

WindowsManager::~WindowsManager() {
    pImpl->Release();
}

WindowID WindowsManager::AllocateWindow() {
    return pImpl->AllocateWindow();
}

Window* WindowsManager::GetWindowByID(WindowID id) {
    return pImpl->GetWindowByID(id);
}

void WindowsManager::DestoryWindowByID(WindowID id) {
    pImpl->DestoryWindowByID(id);
}


// -----------------------------------------
// Window


Window::Window(WindowID id): id(id), wndCaption("WndApp") {

}

Window::~Window() {
    Destroy();
}

HWND Window::MainWin() const {
    return this->hwnd;
}

float Window::AspectRatio() const {
    return static_cast<float>(this->cxClient) / static_cast<float>(this->cyClient);
}

bool Window::InitializeWindow() {
    RECT rect = {0, 0, cxClient, cyClient};
    
    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, 0);
    this->hwnd = CreateWindowExA(0, "WPE_APP",
        wndCaption.c_str(), WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        rect.right - rect.left, rect.bottom - rect.top,
        nullptr, nullptr, Application::GetAppInstance(), this
    );

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);
    return true;
}

void Window::Destroy() 
{
    this->hook = nullptr;
    SetWindowLongPtrA(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(nullptr));
    DestroyWindow(hwnd);

    // TODO: 
}   

void Window::BindHook(WindowHook hook) {
    this->hook = std::move(hook);
}

LRESULT Window::MsgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if(hook) hook(id, msg, wParam, lParam);

    switch(msg) {
    case WM_CLOSE:
        Hide();
        return 0;
    case WM_SIZE:
        
        return 0;
    case WM_ENTERSIZEMOVE:
        EnterSizeMove();
        return 0;
    case WM_EXITSIZEMOVE:
        ExitSizeMove();
        return 0;
    case WM_ACTIVATE:
        if(LOWORD(wParam) == WA_INACTIVE)
            Inactive();
        else
            Active();
        return 0;
    case WM_LBUTTONDOWN:
        MouseDown(MouseType::LEFT, LOWORD(lParam), HIWORD(lParam));
        return 0;
    case WM_RBUTTONDOWN:
        MouseDown(MouseType::RIGHT, LOWORD(lParam), HIWORD(lParam));
        return 0;
    case WM_MBUTTONDOWN:
        MouseDown(MouseType::MIDDLE, LOWORD(lParam), HIWORD(lParam));
        return 0;
    case WM_LBUTTONUP:
        MouseUp(MouseType::LEFT, LOWORD(lParam), HIWORD(lParam));
        return 0;
    case WM_RBUTTONUP:
        MouseUp(MouseType::RIGHT, LOWORD(lParam), HIWORD(lParam));
        return 0;
    case WM_MBUTTONUP:
        MouseUp(MouseType::MIDDLE, LOWORD(lParam), HIWORD(lParam));
        return 0;
    case WM_MOUSEMOVE:
        MouseMove(LOWORD(lParam), HIWORD(lParam));
        return 0;
    case WM_MENUCHAR:
        return MAKELRESULT(0, MNC_CLOSE);
    case WM_GETMINMAXINFO:
        ((MINMAXINFO*)lParam)->ptMinTrackSize.x = 200;
        ((MINMAXINFO*)lParam)->ptMinTrackSize.y = 200;
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

// ----------------------------
struct WindowEventSlot::Impl{
    std::unordered_map<WindowEvents::EventID, std::unordered_map<WindowEventListener, std::function<void (const WindowEvents::BASE& e)>>> slots;

    WindowEventListener Bind(WindowEvents::EventID id, std::function<void (const WindowEvents::BASE& e)> fn) {
        auto& v = slots[id];
        WindowEventListener listener = Generate(id);
        v.emplace(listener, fn);
        return listener;
    };

    void Erase(WindowEvents::EventID id, WindowEventListener listener) {
        auto& r = slots.find(id);
        if(r != slots.end())
            r->second.erase(listener);
    }

    void Emit(WindowEvents::EventID id, const WindowEvents::BASE& e) {
        auto& r = slots.find(id);
        if(r != slots.end())
            for(auto& f: r->second)
                f.second(e);
    }

    WindowEventListener Generate(WindowEvents::EventID t_id) {
        std::default_random_engine e;
        std::uniform_int_distribution<unsigned int> u(1, 0xffffffff - 1);
        e.seed(time(0));

        WindowEventListener id = u(e);

        auto& v = slots[t_id];
        while(v.find(id) != v.end()) id = u(e);

        return id;
    }
};


WindowEventSlot::WindowEventSlot(): pImpl(new WindowEventSlot::Impl)
{}

WindowEventSlot::~WindowEventSlot() {
    pImpl.reset();
}

WindowEventListener WindowEventSlot::Bind(WindowEvents::EventID id, std::function<void (const WindowEvents::BASE& e)> fn) {
    return pImpl->Bind(id, fn);
}

void WindowEventSlot::Erase(WindowEvents::EventID id, WindowEventListener listener) {
    return pImpl->Erase(id, listener);
}

void WindowEventSlot::Emit(WindowEvents::EventID id, const WindowEvents::BASE& e) {
    return pImpl->Emit(id, e);
}