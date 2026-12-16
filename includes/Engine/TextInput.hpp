#include"header.hpp"
#include"DynText.hpp"

class TextInput
{
	private:
		DynText		_dynText;
		std::string	_placeholder;
	public:
		TextInput(std::string const placeholder, SDL_Point const pos, SDL_Color const color, std::unordered_map<uint8_t, Glyph> const &glyph_map, SDL_Texture *atlas_text, float scale);
		~TextInput();
		
};