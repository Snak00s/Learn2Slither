#ifndef ENGINE_HPP
# define ENGINE_HPP

#include"main.hpp"
#include"Display.hpp"
#include"InputsState.hpp"

class Engine
{
	private:
		SDL_Renderer												*_renderer;
		SDL_Window													*_win;
		SDL_Event													_event;
		SDL_DisplayMode												_display_config;
		TTF_Font													*_font;

		SDL_Texture													*_atlas_texture;
		std::unordered_map<uint8_t, Glyph>							_glyph_map;

		bool														_running;

		SDL_Point													_mouse_state;
		InputsState													_inputs_state;

		int															_displayWidth;
		int															_displayHeight;

		std::unordered_map<std::string, std::shared_ptr<Display>>	_display_vec;
		std::shared_ptr<Display>									_current_display;

		std::string													_temp_current_display_name;
		SDL_Texture													*_loadTexture(std::string path, int &imgW, int &imgH);
		void														_createAtlas(void);

	public:
		Engine(void);
		~Engine();

		int							start(void);
		void						quit(void);

		std::shared_ptr<Display>	addDisplay(std::string const display_name, SDL_Color const background_color, std::function<void(Display &)> displayCreationFunction);

		int							event(void);
		int							displayAction(void);
		int							renderClear(void);
		void						render(void);

		SDL_Renderer				*getRenderer(void);
		SDL_Window					*getWindow(void);
		SDL_Event					&getEvent(void);
		std::shared_ptr<Display>	getCurrentDisplay(void);

		int							getDisplayWidth(void);
		int							getDisplayHeight(void);
		TTF_Font					*getFont(void);

		InputsState const			&getInputState(void) const;
		std::unordered_map<uint8_t, Glyph> const	&getGlyphMap(void) const;
		SDL_Texture					*getAtlasText(void);

		void						setCurrentDisplay(std::string const name);
		void						prepareDisplayChange(std::string const name);
};

#endif