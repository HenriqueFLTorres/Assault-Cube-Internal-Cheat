#include "overlay.h"

#include <dwmapi.h>
#include <imgui.h>
#include <imgui_impl_dx9.h>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd,
                                                             UINT msg,
                                                             WPARAM wParam,
                                                             LPARAM lParam);

static constexpr wchar_t kClassName[] = L"ac_internal_overlay";

template <typename T> static void SafeRelease(T *&ptr) {
  if (ptr) {
    ptr->Release();
    ptr = nullptr;
  }
}

bool Overlay::Create(HWND targetWindow) {
  target = targetWindow;
  instance = GetModuleHandleW(nullptr);

  WNDCLASSEXW wc = {sizeof(wc)};
  wc.lpfnWndProc = WndProc;
  wc.hInstance = instance;
  wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
  wc.lpszClassName = kClassName;
  RegisterClassExW(&wc);

  hwnd = CreateWindowExW(WS_EX_LAYERED, kClassName, L"", WS_POPUP, 0, 0, 1, 1,
                         nullptr, nullptr, instance, nullptr);
  if (!hwnd)
    return false;

  SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
  MARGINS margins = {-1};
  DwmExtendFrameIntoClientArea(hwnd, &margins);

  if (!CreateDevice()) {
    Destroy();
    return false;
  }

  FollowTarget();
  return true;
}

void Overlay::Destroy() {
  SafeRelease(device);
  SafeRelease(d3d);

  if (hwnd) {
    DestroyWindow(hwnd);
    hwnd = nullptr;
  }
  UnregisterClassW(kClassName, instance);
}

bool Overlay::CreateDevice() {
  d3d = Direct3DCreate9(D3D_SDK_VERSION);
  if (!d3d)
    return false;

  params.Windowed = TRUE;
  params.SwapEffect = D3DSWAPEFFECT_DISCARD;
  params.BackBufferFormat = D3DFMT_A8R8G8B8;
  params.PresentationInterval = D3DPRESENT_INTERVAL_ONE;
  params.hDeviceWindow = hwnd;

  return SUCCEEDED(d3d->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, hwnd,
                                     D3DCREATE_HARDWARE_VERTEXPROCESSING,
                                     &params, &device));
}

void Overlay::ResetDevice() {
  ImGui_ImplDX9_InvalidateDeviceObjects();
  if (SUCCEEDED(device->Reset(&params)))
    ImGui_ImplDX9_CreateDeviceObjects();
}

bool Overlay::PumpMessages() {
  MSG msg;
  while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }
  return IsWindow(target) != FALSE;
}

void Overlay::FollowTarget() {
  HWND foreground = GetForegroundWindow();
  bool shouldShow = !IsIconic(target) &&
                    (foreground == target || foreground == hwnd);

  if (shouldShow != visible) {
    visible = shouldShow;
    ShowWindow(hwnd, visible ? SW_SHOWNOACTIVATE : SW_HIDE);
  }
  if (!visible)
    return;

  RECT client;
  GetClientRect(target, &client);
  POINT origin = {0, 0};
  ClientToScreen(target, &origin);
  RECT next = {origin.x, origin.y, origin.x + client.right,
               origin.y + client.bottom};

  if (EqualRect(&next, &bounds))
    return;

  bool resized = (next.right - next.left) != (bounds.right - bounds.left) ||
                 (next.bottom - next.top) != (bounds.bottom - bounds.top);
  bounds = next;
  SetWindowPos(hwnd, HWND_TOPMOST, next.left, next.top, next.right - next.left,
               next.bottom - next.top, SWP_NOACTIVATE);
  if (resized) {
    params.BackBufferWidth = next.right - next.left;
    params.BackBufferHeight = next.bottom - next.top;
    ResetDevice();
  }
}

bool Overlay::BeginScene() {
  HRESULT state = device->TestCooperativeLevel();
  if (state == D3DERR_DEVICENOTRESET)
    ResetDevice();
  else if (state != D3D_OK)
    return false;

  device->Clear(0, nullptr, D3DCLEAR_TARGET, D3DCOLOR_ARGB(0, 0, 0, 0), 1.0f,
                0);
  return SUCCEEDED(device->BeginScene());
}

void Overlay::EndScene() {
  device->EndScene();
  device->Present(nullptr, nullptr, nullptr, nullptr);
}

void Overlay::SetInteractive(bool interactive) {
  LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
  style = interactive ? (style & ~WS_EX_TRANSPARENT)
                      : (style | WS_EX_TRANSPARENT);
  SetWindowLongPtrW(hwnd, GWL_EXSTYLE, style);
  SetForegroundWindow(interactive ? hwnd : target);
}

LRESULT CALLBACK Overlay::WndProc(HWND hWnd, UINT msg, WPARAM wParam,
                                  LPARAM lParam) {
  if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
    return 1;
  return DefWindowProcW(hWnd, msg, wParam, lParam);
}
