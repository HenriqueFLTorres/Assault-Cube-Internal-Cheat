#pragma once
#include <Windows.h>
#include <d3d9.h>

class Overlay {
public:
  bool Create(HWND target);
  void Destroy();

  bool PumpMessages();
  void FollowTarget();
  bool BeginScene();
  void EndScene();
  void SetInteractive(bool interactive);

  bool IsVisible() const { return visible; }
  HWND Handle() const { return hwnd; }
  IDirect3DDevice9 *Device() const { return device; }

private:
  bool CreateDevice();
  void ResetDevice();
  static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam,
                                  LPARAM lParam);

  HWND hwnd = nullptr;
  HWND target = nullptr;
  HINSTANCE instance = nullptr;
  RECT bounds = {};
  bool visible = false;

  IDirect3D9 *d3d = nullptr;
  IDirect3DDevice9 *device = nullptr;
  D3DPRESENT_PARAMETERS params = {};
};
