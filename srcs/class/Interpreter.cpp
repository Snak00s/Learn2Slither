#include"Interpreter.hpp"

// int Interpreter::interpretEventReward(GameEvent const event, bool size10)
// {
// 	switch (event)
// 	{
// 		case GameEvent::NOTHING:
// 			return (-1);
// 		case GameEvent::LOOSE:
// 			return (size10 == true ? -100 : -200);
// 		case GameEvent::DECREASE:
// 			return (-50);
// 		case GameEvent::ENLARGE:
// 			return (50);
		
// 		default:
// 			return(0);
// 	}
// }

int Interpreter::interpretEventReward(GameEvent const event, bool size10)
{
	switch (event)
	{
		case GameEvent::NOTHING:
			return (-1);
		case GameEvent::ENLARGE:
			return (150);
		case GameEvent::DECREASE:
			return (-80);
		case GameEvent::LOOSE:
			return (size10 ? -200 : -300);
		default:
			return (0);
	}
}
//Before
//North    South    East     West
//00000000 00000000 00000000 00000000
//S W G R  S W G R  S W G R  S W G R

//After
//North                 South                 East                  West
//0000000000000000      0000000000000000      0000000000000000      0000000000000000
//S    W    G    R      S    W    G    R      S    W    G    R      S    W    G    R
//0000 0010 0000 0000   0000 0010 0100 0101   0000 0010 0000 0000   0001 0000 0000 0000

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

int		Interpreter::range_value_long(const size_t idx, size_t const siz)
{
	if (idx == 0)
		return (0b0001);
	else if (idx == siz - 2)
		return (0b0111);
	else if (idx * 100 < (siz * 100) / 5)
		return (0b0010);
	else if (idx * 100 < 2 * (siz * 100) / 5)
		return (0b0011);
	else if (idx * 100 < 3 * (siz * 100) / 5)
		return (0b0100);
	else if (idx * 100 < 4 * (siz * 100) / 5)
		return (0b0101);
	else
		return (0b0110);
}

uint16_t	Interpreter::interpretRowStateLong(BOARD_ROW const &row)
{
	int s_range = 0;
	int w_range = 0;
	int g_range = 0;
	int r_range = 0;

	size_t idx = 0;
	size_t const siz = row.size();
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

// uint64_t	Interpreter::interpretViewDir(BOARD_ROW const &north, BOARD_ROW const &south, BOARD_ROW const &east, BOARD_ROW const &west, Compass const dir)
// {
// 	switch (dir)
// 	{
// 		case Compass::NORTH:
// 			return (static_cast<uint64_t>(interpretRowStateLong(west)) << 32
// 					| static_cast<uint64_t>(interpretRowStateLong(north)) << 16
// 					| static_cast<uint64_t>(interpretRowStateLong(east)));
// 		case Compass::EAST:
// 			return (static_cast<uint64_t>(interpretRowStateLong(north)) << 32
// 					| static_cast<uint64_t>(interpretRowStateLong(east)) << 16
// 					| static_cast<uint64_t>(interpretRowStateLong(south)));
// 		case Compass::SOUTH:
// 			return (static_cast<uint64_t>(interpretRowStateLong(east)) << 32
// 					| static_cast<uint64_t>(interpretRowStateLong(south)) << 16
// 					| static_cast<uint64_t>(interpretRowStateLong(west)));
// 		case Compass::WEST:
// 			return (static_cast<uint64_t>(interpretRowStateLong(south)) << 32
// 					| static_cast<uint64_t>(interpretRowStateLong(west)) << 16
// 					| static_cast<uint64_t>(interpretRowStateLong(north)));
// 	}
// 	return (0);
// }

uint64_t	Interpreter::interpretViewDir(BOARD_ROW const &north, BOARD_ROW const &south, BOARD_ROW const &east, BOARD_ROW const &west, Compass const dir)
{
	switch (dir)
	{
		case Compass::NORTH:
			return (static_cast<uint64_t>(interpretRowStateLong(north)) << 48
					| static_cast<uint64_t>(interpretRowStateLong(east)) << 32
					| static_cast<uint64_t>(interpretRowStateLong(south)) << 16
					| static_cast<uint64_t>(interpretRowStateLong(west)));
		case Compass::EAST:
			return (static_cast<uint64_t>(interpretRowStateLong(east)) << 48
					| static_cast<uint64_t>(interpretRowStateLong(south)) << 32
					| static_cast<uint64_t>(interpretRowStateLong(west)) << 16
					| static_cast<uint64_t>(interpretRowStateLong(north)));
		case Compass::SOUTH:
			return (static_cast<uint64_t>(interpretRowStateLong(south)) << 48
					| static_cast<uint64_t>(interpretRowStateLong(west)) << 32
					| static_cast<uint64_t>(interpretRowStateLong(north)) << 16
					| static_cast<uint64_t>(interpretRowStateLong(east)));
		case Compass::WEST:
			return (static_cast<uint64_t>(interpretRowStateLong(west)) << 48
					| static_cast<uint64_t>(interpretRowStateLong(north)) << 32
					| static_cast<uint64_t>(interpretRowStateLong(east)) << 16
					| static_cast<uint64_t>(interpretRowStateLong(south)));
	}
	return (0);
}

uint64_t	Interpreter::interpretViewLong(BOARD_ROW const &north, BOARD_ROW const &south, BOARD_ROW const &east, BOARD_ROW const &west)
{
	return (static_cast<uint64_t>(interpretRowStateLong(north)) << 48
			| static_cast<uint64_t>(interpretRowStateLong(south)) << 32
			| static_cast<uint64_t>(interpretRowStateLong(east)) << 16
			| static_cast<uint64_t>(interpretRowStateLong(west)));
}
