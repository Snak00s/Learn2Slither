#include"Engine/TextInput.hpp"

TextInput::TextInput(std::string const placeholder, SDL_Point const pos, SDL_Color const color, std::unordered_map<uint8_t, Glyph> const &glyph_map, SDL_Texture *atlas_text, float scale)
: _dynText(placeholder, pos, color, glyph_map, atlas_text, scale), _placeholder(placeholder)
{
	return;
}

TextInput::~TextInput()
{
	return;
}