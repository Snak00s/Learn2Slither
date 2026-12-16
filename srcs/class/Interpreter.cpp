#include"Interpreter.hpp"

uint32_t Interpreter::board_x;
std::vector<uint32_t>	Interpreter::quintile_x;
// uint32_t	quintile_x[4];
uint32_t Interpreter::board_y;
std::vector<uint32_t>	Interpreter::quintile_y;
// uint32_t	quintile_y[4];

int Interpreter::interpretEventReward(GameEvent const event)
{
	switch (event)
	{
		case GameEvent::NOTHING:
			return (-1);
		case GameEvent::LOOSE:
			return (-100);
		case GameEvent::DECREASE:
			return (-50);
		case GameEvent::ENLARGE:
			return (50);
		
		default:
			return(0);
	}
}

// uint8_t	Interpreter::interpretRowState(BOARD_ROW const &row)
// {
// 	int o_order = -1;
// 	int death_order = -1;
// 	// int w_order = -1;
// 	// int s_order = -1;
// 	int g_order = -1;
// 	int r_order = -1;

// 	int placement = 0;
// 	for (auto c : row)
// 	{
// 		switch (c)
// 		{
// 			// case 'S':
// 			// 	if (s_order == -1)
// 			// 		s_order = placement++;
// 			// 	break;
// 			// case 'W':
// 			// 	if (w_order == -1)
// 			// 		w_order = placement++;
// 			// 	break;
// 			case '0':
// 				if (o_order == -1)
// 					o_order = placement++;
// 				break;
// 			case 'S': case 'W':
// 				if (death_order == -1)
// 					death_order = placement++;
// 				break;
// 			case 'G':
// 				if (g_order == -1)
// 					g_order = placement++;
// 				break;
// 			case 'R':
// 				if (r_order == -1)
// 					r_order = placement++;
// 				break;
			
// 			default:
// 				break;
// 		}
// 	}
// 	// if (w_order == 0 && row[0] != 'W')
// 	// 	w_order = 1;

// 	// if (s_order == 0 && row[0] != 'S')
// 	// 	s_order = 1;

// 	// if (s_order == -1)
// 	// 	s_order = w_order;

// 	// if (w_order == -1)
// 	// 	w_order = w_order;

// 	if (g_order == -1)
// 		g_order = death_order;

// 	if (r_order == -1)
// 		r_order = death_order;
	
// 	if (o_order == -1)
// 		o_order = death_order;

// 	unsigned char c = (o_order << 6 | death_order << 4 | r_order << 2 | g_order);
// 	return (c);
// }


// 00 = none
// 01 = next to
// 10 = not far
// 11 = far
int		range_value(int idx)
{
	if (idx == 0)
		return (0b01);
	else if (idx < 3)
		return (0b10);
	else
		return (0b11);
}

uint8_t	Interpreter::interpretRowState(BOARD_ROW const &row)
{
	uint8_t s_range = 0;
	uint8_t w_range = 0;
	uint8_t g_range = 0;
	uint8_t r_range = 0;

	size_t idx = 0;
	for (auto c : row)
	{
		switch (c)
		{
			case 'S':
				if (s_range == 0)
					s_range = range_value(idx);
				break;
			case 'W':
				if (w_range == 0)
					w_range = range_value(idx);
				break;
			case 'G':
				if (g_range == 0)
					g_range = range_value(idx);
				break;
			case 'R':
				if (r_range == 0)
					r_range = range_value(idx);
				break;
			
			default:
				break;
		}
		idx++;
		if (s_range || w_range)
			break;
	}

	uint8_t c = (s_range << 6 | w_range << 4 | g_range << 2 | r_range);
	return (c);
}

uint32_t	Interpreter::interpretView(BOARD_ROW const &north, BOARD_ROW const &south, BOARD_ROW const &east, BOARD_ROW const &west)
{
	return (static_cast<uint32_t>(interpretRowState(north) << 24
									| interpretRowState(south) << 16
									| interpretRowState(east) << 8
									| interpretRowState(west)));
}
//Before
//North    South    East     West
//00000000 00000000 00000000 00000000
//S W G R  S W G R  S W G R  S W G R

//North             South             East              West
//00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000
//S   W    G   R    S   W    G   R    S   W    G   R    S   W    G   R

//After
//North            South            East             West
//0000000000000000 0000000000000000 0000000000000000 0000000000000000
//S   W   G   R    S   W   G   R    S   W   G   R    S   W   G   R


// With 10 x 10 board, max range is 9

// S : 4byte
//possibility :
// 0000 : 0 -> Not founded		| Rien
// 0001 : 1 -> Next to			| 1 tile
// 0010 : 2 -> Close range		| 2 tiles
// 0011 : 3 -> Close Mid range	| 3 or 4 tiles
// 0100 : 4 -> Mid range		| 5 tiles
// 0101 : 5 -> Mid Far range	| 6 or 7 tiles
// 0110 : 6 -> Far range		| 8 or more
// 0111 : 7
// 1000 : 8
// 1001 : 9
// 1010 : 10
// 1011 : 11
// 1100 : 12
// 1101 : 13
// 1110 : 14
// 1111 : 15

// S : 4byte
//possibility :
// 0000 : 0 -> Not founded		| Rien
// 0001 : 1 -> Next to			| 1 tile
// 0010 : 2 -> Close			| 2 or 3 tiles
// 0011 : 3 -> Mid range		| 4 to 6 tiles
// 0100 : 4 -> Far range		| 7 or more 
// 0101 : 5
// 0110 : 6
// 0111 : 7
// 1000 : 8
// 1001 : 9
// 1010 : 10
// 1011 : 11
// 1100 : 12
// 1101 : 13
// 1110 : 14
// 1111 : 15

// S : 4byte
//possibility :
// 0000 : 0 -> Not founded		| Rien
// 0001 : 1 -> Next to			| 1 tile
// 0010 : 2 -> Close range		| board size * 1/5
// 0011 : 3 -> Close Mid range	| board size * 2/5
// 0100 : 4 -> Mid range		| board size * 3/5 
// 0101 : 5 -> Mid Far range	| board size * 4/5
// 0110 : 6 -> Far range		| board size
// 0111 : 7
// 1000 : 8
// 1001 : 9
// 1010 : 10
// 1011 : 11
// 1100 : 12
// 1101 : 13
// 1110 : 14
// 1111 : 15
// int		Interpreter::range_value_long(const uint32_t idx, const bool dirIsVertical)
// {
// 	if (dirIsVertical)
// 	{
// 		if (idx == 0)
// 			return (0b0001);
// 		return (0b0010) + std::upper_bound(quintile_y.begin(), quintile_y.end(), idx) - quintile_y.begin();
// 	}
// 	else
// 	{
// 		if (idx == 0)
// 			return (0b0001);
// 		return (0b0010) + std::upper_bound(quintile_x.begin(), quintile_x.end(), idx) - quintile_x.begin();

// 	}
// }

int		Interpreter::range_value_long(const uint32_t idx, uint32_t const siz)
{
	uint32_t dif = siz - 1 - idx;
	if (idx == 0)
		return (0b0001);
	else if (dif == 1)
		return (0b0111);
	else if (dif < siz / 5)
		return (0b0010);
	else if (dif < 2 * siz / 5)
		return (0b0011);
	else if (dif < 3 * siz / 5)
		return (0b0100);
	else if (dif < 4 * siz / 5)
		return (0b0101);
	else
		return (0b0110);
		// return (0b0010) + std::upper_bound(quintile_y.begin(), quintile_y.end(), idx) - quintile_y.begin();
}

uint16_t	Interpreter::interpretRowStateLong(BOARD_ROW const &row, const bool dirIsVertical)
{
	(void)dirIsVertical;
	uint8_t s_range = 0;
	uint8_t w_range = 0;
	uint8_t g_range = 0;
	uint8_t r_range = 0;

	uint32_t idx = 0;
	uint32_t siz = row.size();
	for (auto c : row)
	{
		switch (c)
		{
			case 'S':
				if (s_range == 0)
					s_range = range_value_long(idx, siz);
				break;
			case 'W':
				if (w_range == 0)
					w_range = range_value_long(idx, siz);
				break;
			case 'G':
				if (g_range == 0)
					g_range = range_value_long(idx, siz);
				break;
			case 'R':
				if (r_range == 0)
					r_range = range_value_long(idx, siz);
				break;
			
			default:
				break;
		}
		idx++;
		if (s_range || w_range)
			break;
	}

	uint16_t c = (s_range << 12 | w_range << 8 | g_range << 4 | r_range);
	return (c);
}

uint64_t	Interpreter::interpretViewLong(BOARD_ROW const &north, BOARD_ROW const &south, BOARD_ROW const &east, BOARD_ROW const &west)
{
	return (static_cast<uint64_t>(interpretRowStateLong(north, true)) << 48
			| static_cast<uint64_t>(interpretRowStateLong(south, true)) << 32
			| static_cast<uint64_t>(interpretRowStateLong(east, false)) << 16
			| static_cast<uint64_t>(interpretRowStateLong(west, false)));
}

void		Interpreter::setBoardX(uint32_t x_size)
{
	Interpreter::board_x = x_size;
	quintile_x.assign({x_size / 5,
						(2 * x_size) / 5,
						(3 * x_size) / 5,
						(4 * x_size) / 5});
}

void		Interpreter::setBoardY(uint32_t y_size)
{
	Interpreter::board_y = y_size;
	quintile_y.assign({y_size / 5,
						(2 * y_size) / 5,
						(3 * y_size) / 5,
						(4 * y_size) / 5});
}