#include"Engine/InputsState.hpp"

InputsState::InputsState(void) : _left_click(false), _left_click_hold(false),
_right_click(false), _right_click_hold(false),
_middle_click(false), _middle_click_hold(false),
_wheel_up(false), _wheel_down(false),
_esc_key(false), _esc_key_hold(false)
{
	return ;
}

InputsState::~InputsState()
{
	return ;
}

void	InputsState::mouseInputsDown(const Uint8 mouse_input)
{
	switch (mouse_input)
	{
		case 1:
			this->_left_click = true;
			this->_left_click_hold = true;
			break;
		case 2:
			this->_middle_click = true;
			this->_middle_click_hold = true;
			break;
		case 3:
			this->_right_click = true;
			this->_right_click_hold = true;
			break;
		
		default:
			break;
	}
}

void	InputsState::mouseInputsUp(const Uint8 mouse_input)
{
	switch (mouse_input)
	{
		case 1:
			this->_left_click = false;
			this->_left_click_hold = false;
			break;
		case 2:
			this->_middle_click = false;
			this->_middle_click_hold = false;
			break;
		case 3:
			this->_right_click = false;
			this->_right_click_hold = false;
			break;
		
		default:
			break;
	}
}

void	InputsState::updateMousePos(void)
{
	SDL_GetMouseState(&this->_mouse_state.x, &this->_mouse_state.y);
}

void	InputsState::resetInputs(bool reset_holded)
{
	this->_left_click = false;
	this->_right_click = false;
	this->_middle_click = false;

	this->_esc_key = false;

	this->_wheel_up = false;
	this->_wheel_down = false;

	if (reset_holded)
	{
		this->_left_click_hold = false;
		this->_right_click_hold = false;
		this->_middle_click_hold = false;

		this->_esc_key_hold = false;
	}
}

void	InputsState::mouseWheelInputs(const Sint32 wheel_input)
{
	switch (wheel_input)
	{
		case -1:
			this->_wheel_down = true;
			break;

		case 1:
			this->_wheel_up = true;
			break;
	}
}

void	InputsState::keyInputsDown(const SDL_Keycode key_input)
{
	switch (key_input)
	{
		case SDLK_ESCAPE:
			this->_esc_key = true;
			break;
		
		default:
			break;
	}
}

void	InputsState::keyInputsUp(const SDL_Keycode key_input)
{
	switch (key_input)
	{
		case SDLK_ESCAPE:
			this->_esc_key = false;
			break;
		
		default:
			break;
	}
}

bool			InputsState::left_click(bool key_holded) const
{
	if (key_holded)
		return this->_left_click_hold;
	return this->_left_click;
}

bool			InputsState::right_click(bool key_holded) const
{
	if (key_holded)
		return this->_right_click_hold;
	return this->_right_click;
}

bool			InputsState::middle_click(bool key_holded) const
{
	if (key_holded)
		return this->_middle_click_hold;
	return this->_middle_click;
}

// bool			InputsState::mouse_wheel(void) const
// {
// 	return (this->_wheel_up || this->_wheel_down);
// }

bool			InputsState::mouse_wheel_up(void) const
{
	return (this->_wheel_up);
}

bool			InputsState::mouse_wheel_down(void) const
{
	return (this->_wheel_down);
}

bool			InputsState::esc_key(bool key_holded) const
{
	if (key_holded)
		return this->_esc_key_hold;
	return this->_esc_key;
}

SDL_Point const	InputsState::mouse_pos(void) const
{
	return this->_mouse_state;
}
