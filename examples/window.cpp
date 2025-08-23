#include <sdl/sdl_cpp.h>

class MyDrawable : public sdl::IDrawable
{
public:
  MyDrawable(const std::string &image, const sdl::Renderer& renderer)
    : texture_{SDL_CreateTextureFromSurface(renderer,sdl::load_bmp(image))} {
  }
  void on_window(sdl::Window& window, sdl::Point const& coords, NullableRect const& src_rect) const override
  {
    window.blit(texture_, coords, src_rect);
  }
private:
  sdl::Texture texture_;
};

int main(int, char **) {
  // Window
  sdl::Window window{"My Window", sdl::Size{500, 500}};
  sdl::Surface surface = sdl::load_bmp("assets/green.bmp");
  sdl::Texture texture{SDL_CreateTextureFromSurface(window.renderer(), surface)};
  MyDrawable drawable{"assets/green.bmp", window.renderer()};
  std::vector<sdl::Point> points={{300, 150}, {300, 155}, {300, 160}};
  sdl::EventHandler handler;
  bool loop = true;
  handler.on_quit([&loop](){ loop = false; });
  while (loop) {
    window.blit(surface,   sdl::Point{10,10});
    window.blit(texture,   sdl::Point{50,50});
    window.blit(drawable, sdl::Point{100,100});
    window.draw_point(sdl::Point{200, 10}, sdl::Color{255, 255, 255, 255});
    window.draw_points(points, sdl::Color{255, 0, 0});
    window.draw_line({10, 400}, {400, 10}, sdl::Color{255, 255, 0}); // (x1, y1), (x2, y2)
    // Update
    handler.update(); // Will also update mouse_handler
    window.update();
  }
}
