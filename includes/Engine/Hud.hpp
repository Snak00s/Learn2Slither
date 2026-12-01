#ifndef HUD_HPP
# define HUD_HPP

#include "main.hpp"
#include "Button.hpp"
#include "InputsState.hpp"

class Hud
{
	private:
		SDL_Rect	_rect;
		SDL_Color	_color;

		std::unordered_map<std::string, Button>	_button_vec;
		std::unordered_map<int, Text>			_text_vec;
		
		std::function<void(Hud &)>	_hudCreation;

		std::function<void(Hud &)>	_onClick;
		std::function<void(Hud &)>	_onWheel;
		std::function<void(Hud &)>	_onMouseOver;


	public:
		Hud(SDL_Rect const rect, SDL_Color const color, std::function<void(Hud &)> clickFunc, std::function<void(Hud &)> wheelFunc, std::function<void(Hud &)> mouseover_func, std::function<void(Hud &)> hudCreationFunction);
		~Hud();

		void	loadHud(void);
		void	unloadHud(void);

		void	addButton(std::string const name, SDL_Renderer *renderer,
							std::string const button_text, SDL_Color const text_color, TTF_Font *text_font,
							SDL_Rect const button_shape, SDL_Color const background_color,
							std::function<void(Button &)> onclickFunc, std::function<void(Button &)> mouseoverFunc);

		void	addText(const int text_key, SDL_Renderer *renderer, std::string const button_text, SDL_Color const text_color, TTF_Font *text_font, SDL_Rect text_rect, const float scale);

		void	render(SDL_Renderer *renderer);
		void	generalAction(InputsState &input_state);

		void	moveButtons(const int move_x, const int move_y);

		void	click(void);
		void	wheel(void);
		void	mouseOver(void);

		SDL_Rect const *getRect(void) const;
};

#endif