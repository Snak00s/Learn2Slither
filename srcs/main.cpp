#include"Project.hpp"
#include"Parser.hpp"
#include"Engine/Engine.hpp"

void	initEngine(Engine &engine)
{
	const int	screen_width = engine.getDisplayWidth();
	const int	screen_height = engine.getDisplayHeight();

	engine.addDisplay("Title_screen", GAME_MAIN_COLOR,
		[&engine, screen_width, screen_height](Display &dis){
			dis.addText(1, engine.getRenderer(), "Learn", BLACK_COLOR, engine.getFont(), {450, screen_height / 2 - 100, 0, 0}, 3);
			dis.addText(2, engine.getRenderer(), "2", BLACK_COLOR, engine.getFont(), {450, screen_height / 2, 0, 0}, 3);
			dis.addText(3, engine.getRenderer(), "Slither", BLACK_COLOR, engine.getFont(), {450, screen_height / 2 + 100, 0, 0}, 3);

			dis.addButton("Enter", engine.getRenderer(),
				"Enter", BLACK_COLOR, engine.getFont(),
				{ screen_width / 2 + 200, screen_height / 2 - 75, 150, 50 }, { 221, 236, 240, 0 },
				//click action
				[&engine](Button &but)
				{
					(void)but;
					engine.setCurrentDisplay("Lobby");
				},
				//mouseover action
				[](Button &but){
					(void)but;
					but.setActionDrawColor(GREEN_COLOR);
				});

			dis.addButton("Quit", engine.getRenderer(),
				"Quit", BLACK_COLOR, engine.getFont(),
				{ screen_width / 2 + 200, screen_height / 2 + 25, 150, 50 }, { 221, 236, 240, 0 },
				//cick action
				[&engine](Button &but)
				{
					(void)but;
					engine.quit();
				},
				//mouseover action
				[&engine](Button &but)
				{
					(void)but;
					but.setActionDrawColor(RED_COLOR);
				});
	});

	engine.addDisplay("Lobby", GAME_MAIN_COLOR,
		[&engine, screen_width, screen_height](Display &dis){
			dis.addButton("Back", engine.getRenderer(),
				"Back", BLACK_COLOR, engine.getFont(),
				{ screen_width - 200, screen_height - 90, 150, 50 },
				WHITE_COLOR,
				//click action
				[&engine](Button &but)
				{
					(void)but;
					engine.setCurrentDisplay("Title_screen");
				},
				//mouseover action
				[](Button &but)
				{
					(void)but;
					but.setActionDrawColor(BLUE_COLOR);
				});
			dis.addHud("Model_list", engine.getRenderer(),
				{25, 75, 200, screen_height - 100}, GOLD_COLOR,
				//click action
				[](Hud &hud)
				{
					(void)hud;
					std::cout << "click" << std::endl;
				},
				//wheelmove action
				[&engine](Hud &hud)
				{
					(void)hud;
					if (engine.getInputState().mouse_wheel_up())
						hud.moveButtons(0, -10);
					if (engine.getInputState().mouse_wheel_down())
						hud.moveButtons(0, 10);
				},
				//mouseover action
				[](Hud &hud)
				{
					(void)hud;
					// std::cout << "over" << std::endl;
				},
				[&engine](Hud &hud)
				{
					int y_delta = 0;
					for (auto const &model : std::filesystem::directory_iterator("models"))
					{
						std::string const model_name = model.path().filename();
						hud.addButton(model_name, engine.getRenderer(),
							model_name, BLACK_COLOR, engine.getFont(),
							{ 50 , 100 + y_delta, 150, 50 }, WHITE_COLOR,
							//click action
							[&engine, model](Button &but)
							{
								(void)but;
								std::cout << model.file_size() << std::endl;
							},
							//mouseover action
							[](Button &but)
							{
								(void)but;
								but.setActionDrawColor(BLUE_COLOR);
							});
						y_delta += 75;
					};
				});
	});

	engine.setCurrentDisplay("Title_screen");
}

int main(int argc, char **argv)
{
	(void)argc, (void)argv;
	try
	{
		// std::srand(time(0));

		// Parser	parser;

		// // parser.addArgToParse("-visual", "string");
		// parser.addArgToParse("-sessions", "int");
		// parser.addArgToParse("-save", "string");
		// // parser.addArgToParse("-learning", "string");
		// parser.addArgToParse("-load", "string");

		// auto args = parser.parse(argv, argc);

		// const size_t		sessions = args["-sessions"].empty() ? 10000 : std::atoi(args["-sessions"][0].c_str());

		// std::string const	load_filename = args["-load"].empty() ? "" : args["-load"][0];

		// std::string const	save_filename = args["-save"].empty() ? "" : args["-save"][0];

		// Project	project(10, 10, load_filename);

		// project.launchProject(sessions, save_filename, false, true);
		Engine	engine;

		initEngine(engine);
		engine.start();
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