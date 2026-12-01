#ifndef BUTTON_HPP
# define BUTTON_HPP

#include"main.hpp"
#include"Text.hpp"

class Button
{
	private:
		std::string				_name;

		SDL_Rect				_button_rect;

		SDL_Color				_background_color_base;
		SDL_Color				_background_draw_color;
		bool					_background_color_set;

		Text					_text;

		std::function<void(Button &)>	_clickFunc;
		std::function<void(Button &)>	_mouseOverFunc;

	public:
		Button(std::string const name, SDL_Renderer *renderer,
			std::string const button_text, SDL_Color const text_color, TTF_Font *text_font,
			SDL_Rect const button_shape, SDL_Color const background_color, std::function<void(Button &)> onclickFunc, std::function<void(Button &)> mouseoverFunc);
		~Button();

		Button(Button const &but) = delete;
		Button	&operator=(Button const &but) = delete;
		void	render(SDL_Renderer *renderer);
		void	click(void);
		void	mouseOver(void);

		void	moveToPos(const int x, const int y);
		void	moveBut(const int move_x, const int move_y);
		void	setActionDrawColor(SDL_Color const &color);


		SDL_Rect const *getRect(void) const;
};

#endif