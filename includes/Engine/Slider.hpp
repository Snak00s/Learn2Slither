#ifndef SLIDER_HPP
# define SLIDER_HPP

#include"header.hpp"
#include"Button.hpp"

class Slider
{
	private:
		std::string						_name;
		SDL_Rect						_line_rect;
		SDL_Color						_outline_color;
		SDL_Color						_back_color;
		std::function<void(Slider &)>	_action;

		Button		_but;
	public:
		Slider(std::string const name, SDL_Color const outline_color, SDL_Color const back_color, SDL_Rect const line_rect, std::string const but_name,
				int but_width, int but_height, SDL_Color const but_background_color, SDL_Color const but_outline_color,
				std::function<void(Slider &)> slider_action, std::function<void(Button &)> but_action);
		~Slider();

		void	action(void);
		void	button_action(void);
		void	render(SDL_Renderer *renderer);
		float	getValue(void) const;

		SDL_Rect const	&getSliderRect(void);
		Button const	&getButton(void);
};



#endif