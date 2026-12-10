#include"Engine/Slider.hpp"

Slider::Slider(std::string const name, SDL_Color const outline_color, SDL_Color const back_color, SDL_Rect const line_rect, std::string const but_name,
				int but_width, int but_height, SDL_Color const but_background_color, SDL_Color const but_outline_color)
		: _name(name), _but(but_name, {line_rect.x - (but_width / 2), line_rect.y - (but_height / 2), but_width, but_height}, but_background_color, but_outline_color)
{
	this->_line_rect = { line_rect.x, line_rect.y, line_rect.w, line_rect.h };

	this->_action_rect = {line_rect.x, line_rect.y - (but_height / 2), line_rect.w + 1, but_height};

	this->_back_color.a = back_color.a;
	this->_back_color.r = back_color.r;
	this->_back_color.g = back_color.g;
	this->_back_color.b = back_color.b;

	this->_outline_color.a = outline_color.a;
	this->_outline_color.r = outline_color.r;
	this->_outline_color.g = outline_color.g;
	this->_outline_color.b = outline_color.b;

	return ;
}

Slider::~Slider()
{
	return ;
}

void	Slider::action(InputsState const &input_state)
{
	if (input_state.left_click(true))
	{
		SDL_Point const	mouse_pos = input_state.mouse_pos();
		SDL_Rect const	but_rect = this->_but.getRectC();
		this->_but.moveToPos(mouse_pos.x - but_rect.w / 2, but_rect.y);
		if (this->_effect)
			this->_effect(*this, this->_but);
	}
}

void	Slider::render(SDL_Renderer *renderer)
{
	SDL_SetRenderDrawColor(renderer, SDL_Color_to_RGBA(this->_back_color));
	SDL_RenderFillRect(renderer, &this->_line_rect);
	SDL_SetRenderDrawColor(renderer, SDL_Color_to_RGBA(this->_outline_color));
	SDL_RenderDrawRect(renderer, &this->_line_rect);

	this->_but.render(renderer);
	return ;
}

int		Slider::pointInSlider(SDL_Point const &point) const
{
	return (SDL_PointInRect(&point, &this->_action_rect));
}

void	Slider::setEffect(std::function<void(Slider &, Button &)> effect)
{
	this->_effect = effect;
}

float	Slider::getValue(void) const
{
	SDL_Rect const &rect = this->_but.getRectC();
	return (static_cast<double>((rect.x + rect.w / 2 - this->_line_rect.x) * 100) / this->_line_rect.w);
}

SDL_Rect const	&Slider::getSliderRect(void)
{
	return this->_line_rect;
}

Button const	&Slider::getButton(void)
{
	return this->_but;
}