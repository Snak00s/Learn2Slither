#include"Project.hpp"
#include"Parser.hpp"

std::string help()
{
	return "";
}

int main(int argc, char **argv)
{
	try
	{
		std::srand(time(0));

		Parser	parser;

		parser.setHelpMessage(help());

		parser.addArgToParse("-visual", "string");
		parser.addArgToParse("-sessions", "int");
		parser.addArgToParse("-save", "string");
		parser.addArgToParse("-dontlearn", "string");
		parser.addArgToParse("-load", "string");
		parser.addArgToParse("-board", "int");

		if (parser.parse(argv, argc) == ParseResult::HELP)
			return (0);
		auto args = parser.getParsedData();
		auto founded = parser.getDataFounded();

		const size_t		sessions = args["-sessions"].empty() ? 10000 : std::atoi(args["-sessions"][0].c_str());

		std::string const	load_filename = args["-load"].empty() ? "" : args["-load"][0];

		std::string const	save_filename = args["-save"].empty() ? "" : args["-save"][0];

		int			board_x = 10;
		int			board_y = 10;

		if (founded["-board"])
		{
			if (args["-board"].size() != 2)
				throw std::runtime_error("Invalid Board Argument : 2 int Needed");
			board_x = std::atoi(args["-board"][0].c_str());
			board_y = std::atoi(args["-board"][1].c_str());
			if (board_x < 5 || board_y < 5)
				throw std::runtime_error("Invalid Board Argument : incorrect x value or y value");
		}

		Project	project(board_x, board_y, load_filename);

		project.launchProject(sessions, save_filename, !founded.at("-dontlearn"), founded.at("-visual"));

		return(0);
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}
}

//state actuel : state debut de loop
//state next : state fin de loop

//donc pour update la q-table il faut garder en memoir le state actuel et futur


// 01010100	00000000 00010101 00000000
// 00000000 00010101 00000000 00000000

// 			S	W	R	G

// north	0	0	0	0

// south	1	1	1	0

// east		0	1	1	1

// west		0	0	0	0

// valeur = ordre apparition (0=premier, 1, 2, 3=dernier);
// si valeur (S ou R ou G) == valeur W -> y'a pas

// 000S00G0W

//	North			South		East			West
// 00 00 00 00 - 01 01 01 00 - 00 01 01 01 - 00 00 00 00
// S  W  R  G  - S  W  R  G  - S  W  R  G  - S  W  R  G