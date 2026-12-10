#ifndef SLIDER_HPP
# define SLIDER_HPP

#include"header.hpp"
#include"Button.hpp"
#include"InputsState.hpp"

class Slider
{
	private:
		std::string						_name;
		SDL_Rect						_line_rect;

		SDL_Rect						_action_rect;

		SDL_Color						_outline_color;
		SDL_Color						_back_color;
		std::function<void(Slider &, Button &)>	_effect;

		Button		_but;
	public:
		Slider(std::string const name, SDL_Color const outline_color, SDL_Color const back_color, SDL_Rect const line_rect, std::string const but_name,
				int but_width, int but_height, SDL_Color const but_background_color, SDL_Color const but_outline_color);
		~Slider();

		void	action(InputsState const &input_state);
		void	render(SDL_Renderer *renderer);
		float	getValue(void) const;

		int		pointInSlider(SDL_Point const &point) const;

		void	setEffect(std::function<void(Slider &, Button &)> effect);

		SDL_Rect const	&getSliderRect(void);
		Button const	&getButton(void);
};



#endif