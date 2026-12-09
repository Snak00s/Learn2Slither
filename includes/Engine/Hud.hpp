#ifndef HUD_HPP
# define HUD_HPP

#include "header.hpp"
#include "Slider.hpp"
#include "DynText.hpp"
#include "InputsState.hpp"

class Hud
{
	private:
		SDL_Rect	_rect;
		SDL_Color	_outline_hud_color;
		SDL_Color	_back_hud_color;

		// std::unordered_map<std::string, Button>	_button_vec;
		// std::vector<Button>						_button_vec;
		std::vector<std::unique_ptr<Button>>		_button_vec;
		std::unordered_map<int, Text>				_text_vec;
		std::unordered_map<std::string, DynText>	_dynText_vec;
		std::unordered_map<std::string, Slider>		_slider_map;
		
		std::function<void(Hud &)>	_hudCreation;

		std::function<void(Hud &)>	_onClick;
		std::function<void(Hud &)>	_onWheel;
		std::function<void(Hud &)>	_onMouseOver;

		uint32_t					_moveXDelta;
		uint32_t					_moveYDelta;

		int							_moveXCount;
		int							_moveYCount;

	public:
		Hud(SDL_Rect const rect, SDL_Color const outline_color, SDL_Color const back_color, std::function<void(Hud &)> clickFunc, std::function<void(Hud &)> wheelFunc, std::function<void(Hud &)> mouseover_func, std::function<void(Hud &)> hudCreationFunction);
		~Hud();

		void	loadHud(void);
		void	unloadHud(void);

		Button	&addButton(std::string const name, SDL_Renderer *renderer,
							std::string const button_text, SDL_Color const text_color, TTF_Font *text_font,
							SDL_Rect const button_shape, SDL_Color const background_color, SDL_Color const outline_color,
							std::function<void(Button &)> action);

		Button	&addButton(std::string const name,
							SDL_Rect const button_shape, SDL_Color const background_color, SDL_Color const outline_color,
							std::function<void(Button &)> action);
		void	delButton(std::string const name);
		Button	&getButtonByKey(std::string const text_key);

		Slider	&addSlider(std::string key, SDL_Color const outline_color, SDL_Color const back_color, SDL_Rect line_rect, std::string const but_name,
							int but_width, int but_height, SDL_Color const but_background_color, SDL_Color const but_outline_color,
							std::function<void(Slider &)> slider_action, std::function<void(Button &)> but_action);

		Text		&addText(const int text_key, SDL_Renderer *renderer, std::string const button_text, SDL_Color const text_color, TTF_Font *text_font, SDL_Rect text_rect, const float scale, TEXT_POS pos_in_rect);
		void		delText(const int text_key);
		Text const	&getTextByKey(const int text_key);

		DynText	&addDynText(std::string const key, SDL_Renderer *renderer, std::string const text, SDL_Color const text_color, SDL_Point const pos, std::unordered_map<uint8_t, Glyph> const &glyph_map, SDL_Texture *atlas_text, float scale);
		DynText	&getDynTextByKey(std::string const key);

		// Line	&addLine(std::string const name, SDL_Point const a, SDL_Point const b, SDL_Color const line_color);


		void	render(SDL_Renderer *renderer);
		void	generalAction(InputsState &input_state);

		void	moveButtonsX(bool dir);
		void	moveButtonsY(bool dir);

		void	click(void);
		void	wheel(void);
		void	mouseOver(void);

		SDL_Rect const	*getRectP(void) const;
		SDL_Rect const	&getRectC(void) const;

		void			setScrollDeltaY(uint32_t deltaY);
		void			setScrollDeltaX(uint32_t deltaX);

		class HudAccessorError : public std::exception
		{
		protected:
			std::string _error;
		public:
			HudAccessorError(std::string name) { this->_error = "Error : HudAccessorError \'" + name + "\'."; };
			~HudAccessorError() = default;
			virtual const char *what() const throw() { return (this->_error.c_str()); }
		};
};

#endif