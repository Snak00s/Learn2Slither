#ifndef DISPLAY_HPP
# define DISPLAY_HPP

#include "Hud.hpp"

class Display
{
	private:
		std::unordered_map<std::string, Button>	_button_vec;
		std::unordered_map<int, Text>			_text_vec;
		std::unordered_map<std::string, Hud>	_hud_vec;

		std::string						_name;

		int								_displayWidth;
		int								_displayHeight;

		int 							_displayCenterX;
		int								_displayCenterY;

		SDL_Color						_background_color;
		std::function<void(Display &)>	_displayCreation;

	public:
		Display(std::string const name, SDL_Color const background_color, std::function<void(Display &)> displayCreationFunction);
		~Display();


		void	render(SDL_Renderer *renderer);
		void	addButton(std::string const name, SDL_Renderer *renderer,
							std::string const button_text, SDL_Color const text_color, TTF_Font *text_font,
							SDL_Rect const button_shape, SDL_Color const background_color,
							std::function<void(Button &)> onclickFunc, std::function<void(Button &)> mouseoverFunc);

		void	addText(const int text_key, SDL_Renderer *renderer, std::string const button_text, SDL_Color const text_color, TTF_Font *text_font, SDL_Rect text_rect, const float scale);
		// void	addHud(std::string const hud_key, SDL_Renderer *renderer, SDL_Rect const hud_rect, SDL_Color const hud_color,
		// 	std::function<void()> clickFunc,std::function<void()> wheelFunc, std::function<void()> mouseoverFunc);

		void	addHud(std::string const hud_key, SDL_Renderer *renderer, SDL_Rect const hud_rect, SDL_Color const hud_color,
			std::function<void(Hud &)> clickFunc,std::function<void(Hud &)> wheelFunc, std::function<void(Hud &)> mouseoverFunc,
			std::function<void(Hud &)> hudCreationFunction);

		void	generalAction(InputsState &inputs_state);
		void	loadDisplay(void);
		void	unloadDisplay(void);

		std::string const getName(void);
};

#endif