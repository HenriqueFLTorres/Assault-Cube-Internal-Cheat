#pragma once

class Overlay;

class Gui {
public:
  bool Init(Overlay &overlay);
  void Shutdown();

  void BeginFrame();
  void EndFrame();
  void Render();
  void Toggle();

private:
  Overlay *overlay = nullptr;
  bool open = false;
};
