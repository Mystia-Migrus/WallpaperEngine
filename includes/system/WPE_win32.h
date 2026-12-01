#pragma once
#ifndef WPE_WIN32_H
#define WPE_WIN32_H
#include <system/WPE_base.h>
#include <system/WPE_app.h>
#include <functional>
#include <type_traits>
#include <typeindex>

#define WPE_WIN32_DEF_WNDCAPTION_SIZE 32
#define WPE_WIN32_DEF_CLIENT_WIDTH 800
#define WPE_WIN32_DEF_CLIENT_HEIGHT 600
#define WPE_WIN32_DEF_WNDCAPTION TEXT("Window")

WPE_NAMESPACE_BEGIN
namespace win32 
{
    using WindowID = UINT;
    constexpr WindowID WindowID_Default = 0;
    constexpr WindowID WindowID_Error = 0xffffffff;

    using WindowHook = std::function<void (WindowID, UINT, WPARAM, LPARAM)>;

    namespace WindowEvents {
        using EventID = std::type_index;

        struct BASE {
            BASE(WindowID id): id(id){}

            WindowID id;
            
            virtual EventID Type() const = 0;
        };

#define WPE_EVENT_TYPE(T) \
    std::type_index Type() const override { return typeid(T); }

        struct Resize: public BASE {
            Resize(WindowID id, unsigned int w, unsigned int h): BASE(id), width(w), height(h){}
            
            unsigned int width;
            unsigned int height;

            WPE_EVENT_TYPE(Resize)
        };

        struct Destroy: public BASE {WPE_EVENT_TYPE(Destroy)};

    };

    using WindowEventListener = std::size_t;

    class WindowEventSlot {
    public:
        WindowEventSlot();
        ~WindowEventSlot();

        WindowEventSlot(const WindowEventSlot&) = delete;
        WindowEventSlot& operator=(const WindowEventSlot&) = delete;

        WindowEventSlot(const WindowEventSlot&&) = delete;
        WindowEventSlot& operator=(const WindowEventSlot&&) = delete;
    
    public:
        template<class Type, class F>
        WindowEventListener Subscribe(F&& fn) {
            static_assert(std::is_base_of_v<WindowEvents::BASE, Type>);
            // std::is_invocable_v: 检查函数(参数一), 是否能以指定类型(后续参数) 进行调用
            static_assert(std::is_invocable_v<std::decay_t<F>&, const Type&>);

            auto erased = [f = std::forward<F>(fn)](const WindowEvents::BASE& e) mutable     {
                // std::invoke: 提供一种统一的语法, 使得各种函数的调用以相同方式进行
                std::invoke(f, static_cast<const Type&>(e));
            };

            return Bind(std::type_index(typeid(Type)), std::move(erased));
        }

        template<class Type>
        void Unsubscribe(WindowEventListener listener) {
            Erase(std::type_index(typeid(Type)), listener);
        }

        void Emit(const WindowEvents::BASE& e) {
            Emit(e.Type(), e);
        }

        template <class Type, std::enable_if_t<std::is_base_of_v<WindowEvents::BASE, Type>, int> = 0>
        void Emit(const Type& e) {
            Emit(static_cast<const WindowEvents::BASE&>(e));
        }

    private:
        WindowEventListener Bind(WindowEvents::EventID, std::function<void (const WindowEvents::BASE& e)>);
        void Erase(WindowEvents::EventID id, WindowEventListener listener);
        void Emit(WindowEvents::EventID id, const WindowEvents::BASE& e);
        
        struct Impl;
        std::unique_ptr<Impl> pImpl;
    };

    enum class MouseType {
        LEFT, RIGHT, MIDDLE, MOVE,
        // 暂不支持
        DLEFT, DRIGHT, DMIDDLE
    };

    /// @brief 一个原生窗口的类
    class Window 
    {
    public:
        Window(WindowID id);

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        ~Window();
    public:
        HWND MainWin() const;
        float AspectRatio() const;
        
        // WndProc 通过该函数转发 Win32 消息. 里面包含默认的窗口行为
        LRESULT MsgProc(HWND, UINT, WPARAM, LPARAM);

        // 提供一个默认的初始化函数, 供 Manager 调用
        bool InitializeWindow();
        
        // 为了匹配静态库的需求, 尽可能不使用泛型技术来拓展功能
        // hook 不会修改默认的处理逻辑
        void BindHook(WindowHook hook);
    
    public: // 以下函数均与消息相关
        void Destroy();
        // 最小化窗口
        void Hide() {}
        // 显示窗口
        void Show() {}
        // 修改窗口尺寸
        void Resize(unsigned int width, unsigned int height) {}
        // 修改窗口标题
        void SetCaption(const std::string& wndCaption){}

        // 窗口缩放
        void EnterSizeMove() {}
        void ExitSizeMove() {}
        // 鼠标事件
        void MouseDown(MouseType, unsigned int x, unsigned int y) {}
        void MouseUp(MouseType, unsigned int, unsigned int) {}
        void MouseMove(unsigned int, unsigned int) {}

        void Active() {}
        void Inactive() {}

    protected:
        HWND hwnd = nullptr;
        bool bAppPaused = 0;        
        bool bMinimized = 0;        
        bool bMaximized = 0;        
        bool bResizing = 0;         
        bool bFullscreenState = 0;

        unsigned int cxClient = WPE_WIN32_DEF_CLIENT_WIDTH;
        unsigned int cyClient = WPE_WIN32_DEF_CLIENT_HEIGHT;

        std::string wndCaption;
    private:
        WindowID id = WindowID_Default;
        WindowHook hook = nullptr;
    };

    class WindowsManager 
    {
    protected:
        WindowsManager();

        WindowsManager(const WindowsManager&) = delete;
        WindowsManager& operator=(const WindowsManager&) = delete;

        ~WindowsManager();
    
    public:
        static WindowsManager& GetInstance() {
            static WindowsManager wndManager;
            return wndManager;
        }

        WindowID AllocateWindow();
        
        // 获取 Window 指针
        Window* GetWindowByID(WindowID id);

        // 销毁并释放窗口, 解除 ID 和 Window 的绑定
        void DestoryWindowByID(WindowID id);

    private:
        struct WindowsManagerImpl;
        std::unique_ptr<WindowsManagerImpl> pImpl;
    };

}
WPE_NAMESPACE_END
#endif
