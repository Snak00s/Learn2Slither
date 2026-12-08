#include"Engine/Glyph.hpp"

Glyph::Glyph(SDL_Rect const pos, const int advance) : _advance(advance)
{
	this->_char_rect.x = pos.x;
	this->_char_rect.y = pos.y;
	this->_char_rect.w = pos.w;
	this->_char_rect.h = pos.h;
	return;
}

Glyph::~Glyph()
{
	return;
}

SDL_Rect const	&Glyph::getRect(void) const
{
	return this->_char_rect;
}
int		Glyph::getAdvance(void) const
{
	return this->_advance;
}