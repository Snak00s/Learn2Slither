#include"Engine/Button.hpp"

Button::Button(std::string const name, SDL_Renderer *renderer,
			std::string const button_text, SDL_Color const text_color, TTF_Font *text_font,
			SDL_Rect const button_shape, SDL_Color const background_color, SDL_Color const outline_color)
	: _name(name), _background_color_set(false), _text(std::make_shared<Text>(renderer, button_text, text_color, text_font, button_shape, 0.75, TEXT_POS::CENTERED))
{
	this->_button_rect = { button_shape.x, button_shape.y, button_shape.w, button_shape.h };

	this->_background_color_base.a = background_color.a;
	this->_background_color_base.r = background_color.r;
	this->_background_color_base.g = background_color.g;
	this->_background_color_base.b = background_color.b;

	this->_outline_color.a = outline_color.a;
	this->_outline_color.r = outline_color.r;
	this->_outline_color.g = outline_color.g;
	this->_outline_color.b = outline_color.b;

	return ;
}

Button::Button(std::string const name, SDL_Rect const button_shape, SDL_Color const background_color, SDL_Color const outline_color)
	: _name(name), _background_color_set(false)
{
	this->_button_rect = { button_shape.x, button_shape.y, button_shape.w, button_shape.h };

	this->_background_color_base.a = background_color.a;
	this->_background_color_base.r = background_color.r;
	this->_background_color_base.g = background_color.g;
	this->_background_color_base.b = background_color.b;

	this->_outline_color.a = outline_color.a;
	this->_outline_color.r = outline_color.r;
	this->_outline_color.g = outline_color.g;
	this->_outline_color.b = outline_color.b;
}

Button::~Button()
{
	return ;
}

void	Button::render(SDL_Renderer *renderer)
{
	if (this->_background_color_set)
	{
		SDL_SetRenderDrawColor(renderer, SDL_Color_to_RGBA(this->_background_color_temp));
		this->_background_color_set = false;
	}
	else
		SDL_SetRenderDrawColor(renderer, SDL_Color_to_RGBA(this->_background_color_base));

	SDL_RenderFillRect(renderer, &this->_button_rect);
	SDL_SetRenderDrawColor(renderer, SDL_Color_to_RGBA(this->_outline_color));
	SDL_RenderDrawRect(renderer, &this->_button_rect);
		
	// SDL_RenderSetClipRect(renderer, &this->_button_rect);
	if (this->_text.get())
		this->_text->render(renderer, this->_button_rect, TEXT_POS::CENTERED);
	// SDL_RenderSetClipRect(renderer, NULL);

	return ;
}

void	Button::action(void)
{
	if (this->_action)
		this->_action(*this);
}

void	Button::moveToPos(const int x, const int y)
{
	this->_button_rect.x = x;
	this->_button_rect.y = y;
}

void	Button::moveBut(const int move_x, const int move_y)
{
	this->_button_rect.x += move_x;
	this->_button_rect.y += move_y;
}

int		Button::pointInButton(SDL_Point const &point)
{
	return SDL_PointInRect(&point, &this->_button_rect);
}

void	Button::setActionDrawColor(SDL_Color const &color)
{
	this->_background_color_temp.r = color.r;
	this->_background_color_temp.g = color.g;
	this->_background_color_temp.b = color.b;
	this->_background_color_temp.a = color.a;

	this->_background_color_set = true;
}

void	Button::setAction(std::function<void(Button &)> action)
{
	this->_action = action;
}

SDL_Rect const	&Button::getRectC(void) const
{
	return this->_button_rect;
}

std::string const	&Button::getName(void) const
{
	return this->_name;
}