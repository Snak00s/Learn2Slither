#include"Engine/Text.hpp"

Text::Text(SDL_Renderer *renderer, std::string const button_text, SDL_Color const text_color, TTF_Font *text_font, SDL_Rect const rect, const float scale, TEXT_POS pos_in_rect)
{
	SDL_Surface *surface = TTF_RenderUTF8_Blended(text_font, button_text.c_str(), {255, 255, 255, 0});
	if (!surface)
	{
		std::cerr << "TTF_RenderText_Solid : " << TTF_GetError() << std::endl;
		throw std::runtime_error("");
	}

	this->_text_texture = SDL_CreateTextureFromSurface(renderer, surface);
	if (!this->_text_texture)
	{
		std::cerr << "SDL_CreateTextureFromSurface : " << SDL_GetError() << std::endl;
		throw std::runtime_error("");
	}


	// this->_width = surface->w;
	// this->_height = surface->h;

	// this->_text_rect.w = this->_width * scale;
	// this->_text_rect.h = this->_height * scale;
	// this->_text_rect.x = rect.x + (rect.w - surface->w) / 2;
	// this->_text_rect.y = rect.y + (rect.h - surface->h) / 2;
	this->_width = surface->w * scale;
	this->_height = surface->h * scale;

	switch (pos_in_rect)
	{
	case TEXT_POS::CENTERED:
		this->_text_rect.x = rect.x + (rect.w - this->_width) / 2;
		this->_text_rect.y = rect.y + (rect.h - this->_height) / 2;
		this->_text_rect.w = this->_width;
		this->_text_rect.h = this->_height;
		break;
	
	default:
		break;
	}

	switch (pos_in_rect)
	{
	case TEXT_POS::CENTERED:
		this->_text_rect.x = rect.x + (rect.w - this->_width) / 2;
		this->_text_rect.y = rect.y + (rect.h - this->_height) / 2;
		this->_text_rect.w = this->_width;
		this->_text_rect.h = this->_height;
		break;

	case TEXT_POS::TOP_LEFT:
		this->_text_rect.x = rect.x;
		this->_text_rect.y = rect.y;
		this->_text_rect.w = this->_width;
		this->_text_rect.h = this->_height;
		break;
	
	case TEXT_POS::TOP_MID:
		this->_text_rect.x = rect.x + (rect.w - this->_width) / 2;
		this->_text_rect.y = rect.y;
		this->_text_rect.w = this->_width;
		this->_text_rect.h = this->_height;
		break;

	case TEXT_POS::TOP_RIGHT:
		this->_text_rect.x = rect.x + (rect.w - this->_width);
		this->_text_rect.y = rect.y;
		this->_text_rect.w = this->_width;
		this->_text_rect.h = this->_height;
		break;

	case TEXT_POS::MID_LEFT:
		this->_text_rect.x = rect.x;
		this->_text_rect.y = rect.y + (rect.h - this->_height) / 2;
		this->_text_rect.w = this->_width;
		this->_text_rect.h = this->_height;
		break;

	case TEXT_POS::MID_RIGHT:
		this->_text_rect.x = rect.x + (rect.w - this->_width);
		this->_text_rect.y = rect.y + (rect.h - this->_height) / 2;
		this->_text_rect.w = this->_width;
		this->_text_rect.h = this->_height;
		break;

	case TEXT_POS::BOT_LEFT:
		this->_text_rect.x = rect.x;
		this->_text_rect.y = rect.y + (rect.h - this->_height);
		this->_text_rect.w = this->_width;
		this->_text_rect.h = this->_height;
		break;

	case TEXT_POS::BOT_MID:
		this->_text_rect.x = rect.x + (rect.w - this->_width) / 2;
		this->_text_rect.y = rect.y + (rect.h - this->_height);
		this->_text_rect.w = this->_width;
		this->_text_rect.h = this->_height;
		break;

	case TEXT_POS::BOT_RIGHT:
		this->_text_rect.x = rect.x + (rect.w - this->_width);
		this->_text_rect.y = rect.y + (rect.h - this->_height);
		this->_text_rect.w = this->_width;
		this->_text_rect.h = this->_height;
		break;
	
	default:
		break;
	}

	SDL_SetTextureColorMod(this->_text_texture, text_color.r, text_color.g, text_color.b);

	SDL_FreeSurface(surface);
}

Text::~Text()
{
	SDL_DestroyTexture(this->_text_texture);
	return ;
}

void	Text::render(SDL_Renderer *renderer, SDL_Rect const &base, TEXT_POS pos_in_rect)
{
	SDL_Rect dst;
	switch (pos_in_rect)
	{
	case TEXT_POS::CENTERED:
		dst.x = base.x + (base.w - this->_width) / 2;
		dst.y = base.y + (base.h - this->_height) / 2;
		dst.w = this->_width;
		dst.h = this->_height;
		break;

	case TEXT_POS::TOP_LEFT:
		dst.x = base.x;
		dst.y = base.y;
		dst.w = this->_width;
		dst.h = this->_height;
		break;
	
	case TEXT_POS::TOP_MID:
		dst.x = base.x + (base.w - this->_width) / 2;
		dst.y = base.y;
		dst.w = this->_width;
		dst.h = this->_height;
		break;

	case TEXT_POS::TOP_RIGHT:
		dst.x = base.x + (base.w - this->_width);
		dst.y = base.y;
		dst.w = this->_width;
		dst.h = this->_height;
		break;

	case TEXT_POS::MID_LEFT:
		dst.x = base.x;
		dst.y = base.y + (base.h - this->_height) / 2;
		dst.w = this->_width;
		dst.h = this->_height;
		break;

	case TEXT_POS::MID_RIGHT:
		dst.x = base.x + (base.w - this->_width);
		dst.y = base.y + (base.h - this->_height) / 2;
		dst.w = this->_width;
		dst.h = this->_height;
		break;

	case TEXT_POS::BOT_LEFT:
		dst.x = base.x;
		dst.y = base.y + (base.h - this->_height);
		dst.w = this->_width;
		dst.h = this->_height;
		break;

	case TEXT_POS::BOT_MID:
		dst.x = base.x + (base.w - this->_width) / 2;
		dst.y = base.y + (base.h - this->_height);
		dst.w = this->_width;
		dst.h = this->_height;
		break;

	case TEXT_POS::BOT_RIGHT:
		dst.x = base.x + (base.w - this->_width);
		dst.y = base.y + (base.h - this->_height);
		dst.w = this->_width;
		dst.h = this->_height;
		break;
	
	default:
		break;
	}
	SDL_RenderCopy(renderer, this->_text_texture, NULL, &dst);
	return ;
}

void	Text::render(SDL_Renderer *renderer)
{
	SDL_RenderCopy(renderer, this->_text_texture, NULL, &this->_text_rect);
	return ;
}

SDL_Rect const &Text::getRectC(void) const
{
	return this->_text_rect;
}