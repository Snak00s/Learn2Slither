#include"Project.hpp"
#include"Parser.hpp"
#include"Engine/Engine.hpp"

static void	init_title_screen(Engine &engine, const int screen_width, const int screen_height)
{
	engine.addDisplay("Title_screen", GREEN_7_COLOR,
		[&engine, screen_width, screen_height](Display &dis)
		{
			const int button_width = 150;
			const int button_height = 50;
			dis.addText(1, engine.getRenderer(), "Learn", BLACK_COLOR, engine.getFont(), {450, screen_height / 2 - 100, 0, 0}, 3, TEXT_POS::CENTERED);
			dis.addText(2, engine.getRenderer(), "2", BLACK_COLOR, engine.getFont(), {450, screen_height / 2, 0, 0}, 3, TEXT_POS::CENTERED);
			dis.addText(3, engine.getRenderer(), "Slither", BLACK_COLOR, engine.getFont(), {450, screen_height / 2 + 100, 0, 0}, 3, TEXT_POS::CENTERED);

			dis.addButton("Enter", engine.getRenderer(),
				"Enter", BLACK_COLOR, engine.getFont(),
				{ screen_width / 2 + 200, screen_height / 2 - 75, button_width, button_height }, SOFT_WHITE, BLACK_COLOR)
				.setAction(
					[&engine](Button &but)
					{
						InputsState const &input_state = engine.getInputState();
						but.setActionDrawColor(GREEN_COLOR);
						if (input_state.left_click(false))
						{
							engine.prepareDisplayChange("Lobby");
							return ;
						}
					}
				);
			dis.addButton("Quit", engine.getRenderer(),
				"Quit", BLACK_COLOR, engine.getFont(),
				{ screen_width / 2 + 200, screen_height / 2 + 25, button_width, button_height }, SOFT_WHITE, BLACK_COLOR)
				.setAction(
					[&engine](Button &but)
					{
						InputsState const &input_state = engine.getInputState();
						but.setActionDrawColor(RED_COLOR);
						if (input_state.left_click(false))
						{
							engine.quit();
							return ;
						}
					}
				);
		}
	);
	return ;
}

void	init_lobby_screen(Engine &engine, const int screen_width, const int screen_height, t_game_param &game_param)
{
	engine.addDisplay("Lobby", GREEN_7_COLOR,
		[&engine, screen_width, screen_height, &game_param](Display &dis)
		{
			const int button_width = 150;
			const int button_height = 50;

			dis.addButton("Back", engine.getRenderer(),
				"Back", BLACK_COLOR, engine.getFont(),
				{ screen_width - 200, screen_height - 90, button_width, button_height },
				SOFT_WHITE, BLACK_COLOR)
				.setAction(
					[&engine](Button &but)
					{
						InputsState const &input_state = engine.getInputState();
						but.setActionDrawColor(BLUE_COLOR);

						if (input_state.left_click(false))
						{
							engine.prepareDisplayChange("Title_screen");
							return ;
						}
					}
				);
			dis.addHud("Model_list",
				{25, 100, 200, screen_height - 125}, GOLD_COLOR, GREEN_6_COLOR,
				[&engine](Hud &hud)
				{
					hud.setAction(
						[&engine](Hud &hud)
						{
							InputsState const &input_state = engine.getInputState();
							if (input_state.left_click(false))
							{
								Hud &mod_info = engine.getCurrentDisplay()->getHud("Model_info");

								mod_info.delText("File_size_val");
								mod_info.delText("State_ammount_val");
								mod_info.delText("Train_total_epoch_val");
								mod_info.delText("Learning_rate_val");
								mod_info.delText("Reward_factor_val");
								mod_info.delText("Greed_factor_val");
								mod_info.delText("Trained_on_val");
								mod_info.delText("Train_Best_Size_val");
								mod_info.delText("Train_Avg_Size_val");
								mod_info.delText("Play_Best_Size_val");
								mod_info.delText("Play_Avg_Size_val");
							}
							if (input_state.mouse_wheel_up())
								hud.moveButtonsY(true);
							if (input_state.mouse_wheel_down())
								hud.moveButtonsY(false);
						}
					);
					hud.setScrollDeltaY(10);

					SDL_Rect const &hud_rect = hud.getRectC();
					int y_delta = 0;
					for (auto const &model : std::filesystem::directory_iterator("models"))
					{
						if (model.path().extension() != ".txt")
							continue;
						std::string const model_name = model.path().filename();
						hud.addButton(model_name, engine.getRenderer(),
							model_name, BLACK_COLOR, engine.getFont(),
							{ hud_rect.x + 25 , hud_rect.y + 25 + 75 * y_delta, hud_rect.w - 50, 50 }, SOFT_WHITE, BLACK_COLOR)
							.setAction(
								[&engine, model](Button &but)
								{
									InputsState const &input_state = engine.getInputState();

									but.setActionDrawColor(BLUE_COLOR);
									if (input_state.left_click(false))
									{
										(void)but;
										Hud &mod_info = engine.getCurrentDisplay()->getHud("Model_info");

										mod_info.delText("File_size_val");
										mod_info.delText("State_ammount_val");
										mod_info.delText("Train_total_epoch_val");
										mod_info.delText("Learning_rate_val");
										mod_info.delText("Reward_factor_val");
										mod_info.delText("Greed_factor_val");
										mod_info.delText("Trained_on_val");
										mod_info.delText("Train_Best_Size_val");
										mod_info.delText("Train_Avg_Size_val");
										mod_info.delText("Play_Best_Size_val");
										mod_info.delText("Play_Avg_Size_val");

										SDL_Rect const &hud_rect = mod_info.getRectC();
										
										//file_size
										SDL_Rect const &fs_rect = mod_info.getTextByKey("File_size").getRectC();
										mod_info.addText("File_size_val", engine.getRenderer(), std::to_string(model.file_size()) + " b", BLACK_COLOR, engine.getFont(), {hud_rect.x + fs_rect.w + 10, fs_rect.y, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
										
										//state_ammount
										std::ifstream file(model.path());
										std::string line;
										size_t	state_ammount = 0;
										while (std::getline(file, line))
										{
											if (line.find('|') != line.npos)
												state_ammount++;
										}
										SDL_Rect const &sa_rect = mod_info.getTextByKey("State_ammount").getRectC();
										mod_info.addText("State_ammount_val", engine.getRenderer(), std::to_string(state_ammount), BLACK_COLOR, engine.getFont(), {hud_rect.x + sa_rect.w + 10, sa_rect.y , 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
										//epoch
										SDL_Rect const &ep_rect = mod_info.getTextByKey("Train_total_epoch").getRectC();
										mod_info.addText("Train_total_epoch_val", engine.getRenderer(), std::to_string(100000), BLACK_COLOR, engine.getFont(), {hud_rect.x + ep_rect.w + 10, ep_rect.y , 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
										
										//learning_rate
										SDL_Rect const &lr_rect = mod_info.getTextByKey("Learning_rate").getRectC();
										mod_info.addText("Learning_rate_val", engine.getRenderer(), std::to_string(0.1), BLACK_COLOR, engine.getFont(), {hud_rect.x + lr_rect.w + 10, lr_rect.y , 100, 100}, 0.5, TEXT_POS::TOP_LEFT);


										//factor
										SDL_Rect const &rf_rect = mod_info.getTextByKey("Reward_factor").getRectC();
										mod_info.addText("Reward_factor_val", engine.getRenderer(), std::to_string(0.98), BLACK_COLOR, engine.getFont(), {hud_rect.x + rf_rect.w + 10, rf_rect.y , 100, 100}, 0.5, TEXT_POS::TOP_LEFT);

										//greed
										SDL_Rect const &gf_rect = mod_info.getTextByKey("Greed_factor").getRectC();
										mod_info.addText("Greed_factor_val", engine.getRenderer(), std::to_string(0.2), BLACK_COLOR, engine.getFont(), {hud_rect.x + gf_rect.w + 10, gf_rect.y , 100, 100}, 0.5, TEXT_POS::TOP_LEFT);

										//trained on
										SDL_Rect const &to_rect = mod_info.getTextByKey("Trained_on").getRectC();
										mod_info.addText("Trained_on_val", engine.getRenderer(), "10x10", BLACK_COLOR, engine.getFont(), {hud_rect.x + to_rect.w + 10, to_rect.y , 100, 100}, 0.5, TEXT_POS::TOP_LEFT);

										//train best size
										SDL_Rect const &tb_rect = mod_info.getTextByKey("Train_Best_Size").getRectC();
										mod_info.addText("Train_Best_Size_val", engine.getRenderer(), std::to_string(30), BLACK_COLOR, engine.getFont(), {hud_rect.x + tb_rect.w + 10, tb_rect.y , 100, 100}, 0.5, TEXT_POS::TOP_LEFT);

										//train avg size
										SDL_Rect const &ta_rect = mod_info.getTextByKey("Train_Avg_Size").getRectC();
										mod_info.addText("Train_Avg_Size_val", engine.getRenderer(), std::to_string(13), BLACK_COLOR, engine.getFont(), {hud_rect.x + ta_rect.w + 10, ta_rect.y , 100, 100}, 0.5, TEXT_POS::TOP_LEFT);

										//play best size
										SDL_Rect const &pb_rect = mod_info.getTextByKey("Play_Best_Size").getRectC();
										mod_info.addText("Play_Best_Size_val", engine.getRenderer(), std::to_string(30), BLACK_COLOR, engine.getFont(), {hud_rect.x + pb_rect.w + 10, pb_rect.y , 100, 100}, 0.5, TEXT_POS::TOP_LEFT);

										//play avg size
										SDL_Rect const &pa_rect = mod_info.getTextByKey("Play_Avg_Size").getRectC();
										mod_info.addText("Play_Avg_Size_val", engine.getRenderer(), std::to_string(14), BLACK_COLOR, engine.getFont(), {hud_rect.x + pa_rect.w + 10, pa_rect.y , 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
									}
								}
							);
						y_delta++;
					};
				}
			);
			dis.addHud("Model_list_title",
				{25, 76, 100, 25}, GOLD_COLOR, GREEN_6_COLOR,
				[&engine](Hud &hud)
				{
					SDL_Rect const &hud_rect = hud.getRectC();
					hud.addText("Model_list", engine.getRenderer(), "Model_list", BLACK_COLOR, engine.getFont(), hud_rect, 0.5, TEXT_POS::CENTERED);
				}
			);
			dis.addHud("Model_info",
				{250, screen_height / 2 + 55, screen_width / 4, screen_height / 2 - 80}, GOLD_COLOR, GREEN_6_COLOR,
				[&engine](Hud &hud)
				{
					SDL_Rect const &hud_rect = hud.getRectC();
					hud.addText("File_size", engine.getRenderer(), "File_size :", BLACK_COLOR, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 5, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
					hud.addText("State_ammount", engine.getRenderer(), "State_ammount :", BLACK_COLOR, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 30, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
					hud.addText("Train_total_epoch", engine.getRenderer(), "Train_total_epoch :", BLACK_COLOR, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 55, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
					hud.addText("Learning_rate", engine.getRenderer(), "Learning_rate :", BLACK_COLOR, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 80, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
					hud.addText("Reward_factor", engine.getRenderer(), "Reward_factor :", BLACK_COLOR, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 105, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
					hud.addText("Greed_factor", engine.getRenderer(), "Greed_factor :", BLACK_COLOR, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 130, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
					hud.addText("Trained_on", engine.getRenderer(), "Trained_on :", BLACK_COLOR, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 155, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
					hud.addText("Train_Best_Size", engine.getRenderer(), "Train_Best_Size :", BLACK_COLOR, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 180, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
					hud.addText("Train_Avg_Size", engine.getRenderer(), "Train_Avg_Size :", BLACK_COLOR, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 205, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
					hud.addText("Play_Best_Size", engine.getRenderer(), "Play_Best_Size :", BLACK_COLOR, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 230, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
					hud.addText("Play_Avg_Size", engine.getRenderer(), "Play_Avg_Size :", BLACK_COLOR, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 255, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
				}
			);
			dis.addHud("Model_info_title",
				{ 250, screen_height / 2 + 55 - 24, 100, 25 }, GOLD_COLOR, GREEN_6_COLOR,
				[&engine](Hud &hud)
				{
					SDL_Rect const &hud_rect = hud.getRectC();
					hud.addText("Model_info", engine.getRenderer(), "Model_info", BLACK_COLOR, engine.getFont(), hud_rect, 0.5, TEXT_POS::CENTERED);
				}
			);
			
			dis.addHud("Training_configuration",
				{250, 100, screen_width - 275, 275}, GOLD_COLOR, GREEN_6_COLOR,
				[&engine, &button_width, &button_height, &game_param](Hud &hud)
				{
					SDL_Rect const &hud_rect = hud.getRectC();
					const int slid_but_width = 10;
					const int slid_but_height = 20;

					const int slid_width = 200;
					const int slid_height = 5;
					//X BOARD
					hud.addText("Board_Width", engine.getRenderer(), "Board_Width", BLACK_COLOR, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 5, 100, 100 }, 0.5, TEXT_POS::TOP_LEFT);
					DynText &x_dt = hud.addDynText("X_Line_val", engine.getRenderer(), "10", BLACK_COLOR, {hud_rect.x + 185, hud_rect.y + 5}, engine.getGlyphMap(), engine.getAtlasText(), 0.5);
					
					hud.addSlider("x_slider", BLACK_COLOR, GOLD_COLOR, {hud_rect.x + 5, hud_rect.y + 30, slid_width, slid_height}, "Test", slid_but_width, slid_but_height, DARK_GRAY_COLOR, BLACK_COLOR)
						.setEffect([&x_dt, &game_param](Slider &slid, Button &but)
							{
								(void)but;
								int x_val = static_cast<int>((40 * slid.getValue() / 100) + 10);
								game_param.board_size_x = x_val;
								x_dt.setText(std::to_string(x_val));
							}
						);
					//FIN X BOARD
					//Y BOARD
					hud.addText("Board_Height", engine.getRenderer(), "Board_Height", BLACK_COLOR, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 80, 100, 100 }, 0.5, TEXT_POS::TOP_LEFT);
					DynText &y_dt = hud.addDynText("Y_Line_val", engine.getRenderer(), "10", BLACK_COLOR, {hud_rect.x + 185, hud_rect.y + 80}, engine.getGlyphMap(), engine.getAtlasText(), 0.5);
					
					hud.addSlider("y_slider", BLACK_COLOR, GOLD_COLOR, {hud_rect.x + 5, hud_rect.y + 105, slid_width, slid_height}, "Test", 10, 20, DARK_GRAY_COLOR, BLACK_COLOR)
						.setEffect([&y_dt, &game_param](Slider &slid, Button &but)
							{
								(void)but;
								int y_val = static_cast<int>((40 * slid.getValue() / 100) + 10);
								game_param.board_size_y = y_val;
								y_dt.setText(std::to_string(y_val));
							}
						);
					//FIN YBOARD
					//LEARNING RATE
					hud.addText("Learning_Rate", engine.getRenderer(), "Learning_Rate", BLACK_COLOR, engine.getFont(), {hud_rect.x + hud_rect.w / 4, hud_rect.y + 5, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
					DynText &lr_dt = hud.addDynText("lr_line_val", engine.getRenderer(), "0.01", BLACK_COLOR, {hud_rect.x + hud_rect.w / 4 + 180, hud_rect.y + 5}, engine.getGlyphMap(), engine.getAtlasText(), 0.5);

					hud.addSlider("lr_slider", BLACK_COLOR, GOLD_COLOR, {hud_rect.x + hud_rect.w / 4, hud_rect.y + 30, slid_width, slid_height}, "Test", slid_but_width, slid_but_height, DARK_GRAY_COLOR, BLACK_COLOR)
						.setEffect([&lr_dt, &game_param](Slider &slid, Button &but)
							{
								(void)but;
								double lr_val = (0.99 * slid.getValue() / 100) + 0.01;
								game_param.learning_rate = lr_val;
								lr_dt.setText(std::to_string(lr_val));
							}
						);
					//FIN LEARNING RATE
					//REWARD FACTOR
					hud.addText("Reward_Factor", engine.getRenderer(), "Reward_Factor", BLACK_COLOR, engine.getFont(), {hud_rect.x + hud_rect.w / 4, hud_rect.y + 80, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
					DynText &rf_dt = hud.addDynText("rf_line_val", engine.getRenderer(), "0.01", BLACK_COLOR, {hud_rect.x + hud_rect.w / 4 + 180, hud_rect.y + 80}, engine.getGlyphMap(), engine.getAtlasText(), 0.5);
					
					hud.addSlider("rf_slider", BLACK_COLOR, GOLD_COLOR, {hud_rect.x + hud_rect.w / 4, hud_rect.y + 105, slid_width, slid_height}, "Test", slid_but_width, slid_but_height, DARK_GRAY_COLOR, BLACK_COLOR)
						.setEffect([&rf_dt, &game_param](Slider &slid, Button &but)
							{
								(void)but;
								double rf_val = (0.99 * slid.getValue() / 100) + 0.01;
								game_param.discount_factor = rf_val;
								rf_dt.setText(std::to_string(rf_val));
							}
						);
					//FIN REWARD FACTOR
					//EPSILON
					hud.addText("Greed_factor", engine.getRenderer(), "Greed_factor", BLACK_COLOR, engine.getFont(), {hud_rect.x + hud_rect.w / 4, hud_rect.y + 155, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
					DynText &ep_dt = hud.addDynText("ep_line_val", engine.getRenderer(), "0.01", BLACK_COLOR, {hud_rect.x + hud_rect.w / 4 + 180, hud_rect.y + 155}, engine.getGlyphMap(), engine.getAtlasText(), 0.5);
					
					hud.addSlider("ep_slider", BLACK_COLOR, GOLD_COLOR, {hud_rect.x + hud_rect.w / 4, hud_rect.y + 180, slid_width, slid_height}, "Test", slid_but_width, slid_but_height, DARK_GRAY_COLOR, BLACK_COLOR)
						.setEffect([&ep_dt, &game_param](Slider &slid, Button &but)
							{
								(void)but;
								const double ep_val = (0.99 * slid.getValue() / 100) + 0.01;
								game_param.greed_factor = ep_val;
								ep_dt.setText(std::to_string(ep_val));
							}
						);
					//FIN EPSILON

					hud.addButton("Load", engine.getRenderer(), "Load Param", BLACK_COLOR, engine.getFont(),
						{hud_rect.x + 30, hud_rect.y + hud_rect.h / 2 + 20, button_width, button_height}, SOFT_WHITE, BLACK_COLOR)
						.setAction(
							[&engine](Button &but)
							{
								(void)but;
								but.setActionDrawColor(GOLD_COLOR);
								InputsState const &input_state = engine.getInputState();
								if (input_state.left_click(false))
								{
									std::cout << "load" << std::endl;
								}
							}
						);
					hud.addButton("Separator",
						{hud_rect.x + hud_rect.w / 2, hud_rect.y + 5, 5, hud_rect.h - 10}, GOLD_COLOR, BLACK_COLOR);
				}
			);
			dis.addHud("Training_configuration_title",
				{ 250, 76, 200, 25 }, GOLD_COLOR, GREEN_6_COLOR,
				[&engine](Hud &hud)
				{
					SDL_Rect const &hud_rect = hud.getRectC();
					hud.addText("Training_configuration", engine.getRenderer(), "Training_configuration", BLACK_COLOR, engine.getFont(), hud_rect, 0.5, TEXT_POS::CENTERED);
				}
			);

			dis.addHud("Game_mode",
				{250 + screen_width / 4 + 25, screen_height / 2 + 55, screen_width / 4, screen_height / 2 - 80}, GOLD_COLOR, GREEN_6_COLOR,
				[&engine, &button_width, &button_height](Hud &hud)
				{
					SDL_Rect const &hud_rect = hud.getRectC();
					hud.addButton("Train", engine.getRenderer(),
						"Train", BLACK_COLOR, engine.getFont(),
						{hud_rect.x + hud_rect.w / 2 - 75, hud_rect.y + 25, button_width, button_height}, SOFT_WHITE, BLACK_COLOR)
						.setAction(
							[&engine](Button &but)
							{
								(void)but;
								but.setActionDrawColor(GREEN_COLOR);
								InputsState const &input_state = engine.getInputState();

								if (input_state.left_click(false))
								{
									std::cout << "Train" << std::endl;
									engine.prepareDisplayChange("Game");
								}
							}
						);
					hud.addButton("From", engine.getRenderer(),
						"Train from...", BLACK_COLOR, engine.getFont(),
						{hud_rect.x + hud_rect.w / 2 - 75, hud_rect.y + 105, button_width, button_height}, SOFT_WHITE, BLACK_COLOR)
						.setAction(
							[&engine](Button &but)
							{
								(void)but;
								but.setActionDrawColor(GREEN_COLOR);
								InputsState const &input_state = engine.getInputState();

								if (input_state.left_click(false))
								{
									std::cout << "From" << std::endl;
									engine.prepareDisplayChange("Game");
								}
							}
						);
					hud.addButton("Play", engine.getRenderer(),
						"Play", BLACK_COLOR, engine.getFont(),
						{hud_rect.x + hud_rect.w / 2 - 75, hud_rect.y + 185, button_width, button_height}, SOFT_WHITE, BLACK_COLOR)
						.setAction(
							[&engine](Button &but)
							{
								(void)but;
								but.setActionDrawColor(GREEN_COLOR);
								InputsState const &input_state = engine.getInputState();

								if (input_state.left_click(false))
								{
									std::cout << "Play" << std::endl;
									engine.prepareDisplayChange("Game");
								}
							}
						);
				}
			);
			dis.addHud("Game_mode_title",
				{250 + screen_width / 4 + 25, screen_height / 2 + 30, 110, 25 }, GOLD_COLOR, GREEN_6_COLOR,
				[&engine](Hud &hud)
				{
					SDL_Rect const &hud_rect = hud.getRectC();
					hud.addText("Game_mode", engine.getRenderer(), "Game_mode", BLACK_COLOR, engine.getFont(), hud_rect, 0.5, TEXT_POS::CENTERED);
				}
			);
		}
	);
	return ;
}

void	init_game_screen(Engine &engine, const int screen_width, const int screen_height, t_game_param &game_param)
{
	engine.addDisplay("Game", GREEN_7_COLOR,
		[&engine, screen_width, screen_height, &game_param](Display &dis)
		{
			std::cout << "Board : " << game_param.board_size_x << ' ' << game_param.board_size_y << std::endl;
			std::cout << "LR : " << game_param.learning_rate << std::endl;
			std::cout << "RF : " << game_param.discount_factor << std::endl;
			std::cout << "EP : " << game_param.greed_factor << std::endl;
			const int screen_width_66 = screen_width * 2.0 / 3;
			dis.addHud("Game", {5, 5, screen_width_66 - 10, screen_height - 10}, GOLD_COLOR, GREEN_6_COLOR,
				[](Hud &hud)
				{
					(void)hud;
				}
			);
		}
	);
	return ;
}

void	initEngine(Engine &engine, t_game_param &game_param)
{
	const int	screen_width = engine.getDisplayWidth();
	const int	screen_height = engine.getDisplayHeight();

	init_title_screen(engine, screen_width, screen_height);
	init_lobby_screen(engine, screen_width, screen_height, game_param);
	init_game_screen(engine, screen_width, screen_height, game_param);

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
		Engine			engine;
		t_game_param	game_param;

		initEngine(engine, game_param);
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