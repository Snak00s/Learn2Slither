#include"Engine/Hud.hpp"

Hud::Hud(SDL_Rect const rect, SDL_Color const outline_color, SDL_Color const back_color,
	std::function<void(Hud &)> clickFunc, std::function<void(Hud &)> wheelFunc, std::function<void(Hud &)> mouseover_func,
	std::function<void(Hud &)> hudCreationFunction) : _hudCreation(hudCreationFunction), _onClick(clickFunc), _onWheel(wheelFunc), _onMouseOver(mouseover_func),
	_moveXDelta(0), _moveYDelta(0), _moveXCount(0), _moveYCount(0)
{
	this->_rect.x = rect.x;
	this->_rect.y = rect.y;
	this->_rect.w = rect.w;
	this->_rect.h = rect.h;

	this->_outline_hud_color.r = outline_color.r;
	this->_outline_hud_color.g = outline_color.g;
	this->_outline_hud_color.b = outline_color.b;
	this->_outline_hud_color.a = outline_color.a;

	this->_back_hud_color.r = back_color.r;
	this->_back_hud_color.g = back_color.g;
	this->_back_hud_color.b = back_color.b;
	this->_back_hud_color.a = back_color.a;

	return ;
}

Hud::~Hud()
{
	return ;
}

void	Hud::loadHud(void)
{
	this->_hudCreation(*this);
}

void	Hud::unloadHud(void)
{
	this->_button_vec.clear();
	this->_text_vec.clear();
}

// void	Hud::addButton(std::string const name, SDL_Renderer *renderer,
// 					std::string const button_text, SDL_Color const text_color, TTF_Font *text_font,
// 					SDL_Rect const button_shape, SDL_Color const background_color,
// 					std::function<void(Button &)> onclickFunc, std::function<void(Button &)> mouseoverFunc)
// {
// 	this->_button_vec.try_emplace(name, name, renderer, button_text, text_color, text_font, button_shape, background_color, onclickFunc, mouseoverFunc);
// 	return ;
// }

void	Hud::addButton(std::string const name, SDL_Renderer *renderer,
					std::string const button_text, SDL_Color const text_color, TTF_Font *text_font,
					SDL_Rect const button_shape, SDL_Color const background_color,
					std::function<void(Button &)> onclickFunc, std::function<void(Button &)> mouseoverFunc)
{
	this->_button_vec.emplace_back(name, renderer, button_text, text_color, text_font, button_shape, background_color, onclickFunc, mouseoverFunc);
	return ;
}

void	Hud::addText(const int text_key, SDL_Renderer *renderer, std::string const button_text, SDL_Color const text_color, TTF_Font *text_font, SDL_Rect text_rect, const float scale, TEXT_POS pos_in_rect)
{
	this->_text_vec.try_emplace(text_key, renderer, button_text, text_color, text_font, text_rect, scale, pos_in_rect);
	return ;
}

void	Hud::delText(const int text_key)
{
	this->_text_vec.erase(text_key);
}
Text const	&Hud::getTextByKey(const int text_key)
{
	auto text = this->_text_vec.find(text_key);
	if (text == this->_text_vec.end())
		throw HudAccessorError("Not founded : " + std::to_string(text_key));
	return text->second;
}

void	Hud::render(SDL_Renderer *renderer)
{
	SDL_SetRenderDrawColor(renderer, this->_back_hud_color.r,
									this->_back_hud_color.g,
									this->_back_hud_color.b,
									this->_back_hud_color.a);
	SDL_RenderFillRect(renderer, &this->_rect);
	SDL_RenderSetClipRect(renderer, &this->_rect);
	for (auto &button : this->_button_vec)
		button.render(renderer);
	SDL_RenderSetClipRect(renderer, NULL);
	for (auto &text : this->_text_vec)
		text.second.render(renderer);

	SDL_SetRenderDrawColor(renderer, this->_outline_hud_color.r,
									this->_outline_hud_color.g,
									this->_outline_hud_color.b,
									this->_outline_hud_color.a);
	SDL_RenderDrawRect(renderer, &this->_rect);
	return ;
}

void	Hud::generalAction(InputsState &inputs_state)
{
	SDL_Point const &mouse_pos = inputs_state.mouse_pos();
	auto but = std::find_if(this->_button_vec.begin(), this->_button_vec.end(),
		[mouse_pos](auto &b){ return SDL_PointInRect(&mouse_pos, b.getRectP()) == SDL_TRUE; });
	if (but != this->_button_vec.end())
	{
		but->mouseOver();
		if (inputs_state.left_click(false))
			but->click();
	}
	else
	{
		if (inputs_state.left_click(false))
		{
			this->click();
		}
	}
	this->wheel();
	this->mouseOver();
}

void	Hud::moveButtonsX(bool dir)
{
	if (!dir)
	{
		for (auto &but : this->_button_vec)
		{
			but.moveBut(this->_moveXDelta, 0);
		}

	}
	else
	{
		for (auto &but : this->_button_vec)
		{
			but.moveBut(-this->_moveXDelta, 0);
		}
	}
	return ;
}

void	Hud::moveButtonsY(bool dir)
{
	if (!dir)
	{
		for (auto &but : this->_button_vec)
		{
			but.moveBut(0, -this->_moveYDelta);
		}
		this->_moveYCount--;
	}
	else
	{
		for (auto &but : this->_button_vec)
		{
			but.moveBut(0, this->_moveYDelta);
		}
		this->_moveYCount++;
	}
	std::cout << this->_moveYCount << std::endl;
	return ;
}

void	Hud::click(void)
{
	this->_onClick(*this);
}

void	Hud::wheel(void)
{
	this->_onWheel(*this);
}

void	Hud::mouseOver(void)
{
	this->_onMouseOver(*this);
}

SDL_Rect const	*Hud::getRectP(void) const
{
	return &this->_rect;
}

SDL_Rect const	&Hud::getRectC(void) const
{
	return this->_rect;
}

void	Hud::setScrollDeltaY(uint32_t deltaY)
{
	this->_moveYDelta = deltaY;
}
void	Hud::setScrollDeltaX(uint32_t deltaX)
{
	this->_moveXDelta = deltaX;
}