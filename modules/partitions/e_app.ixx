export module elephant:app;

import :common;
import :constants;
import :input;
import :shader;
import :assets;

namespace elephant
{
	struct appdata_t
	{
		ALLEGRO::DISPLAY m_display{ nullptr };
		ALLEGRO::EVENT_QUEUE m_event_queue{ nullptr };
		ALLEGRO::TIMER m_timer{ nullptr };
		std::uint32_t m_flags{ ELEPHANT::APP_FLAG_RUNNING };
		input_t m_input;
		assets_t m_assets;
		float m_zoom{ 1.0f };
	};

	export auto shutdown(appdata_t& appdata) -> void
	{
		wind::lout << "Shutting down" << wind::endl;

		assets::unload(appdata.m_assets);

		if (appdata.m_timer)
		{
			appdata.m_timer.reset();
		}

		if (appdata.m_event_queue)
		{
			appdata.m_event_queue.reset();
		}

		if (appdata.m_display)
		{
			appdata.m_display.reset();
		}

		if (al::ttf_addon::is_initialized())
		{
			al::ttf_addon::shutdown();
		}

		if (al::primitives_addon::is_initialized())
		{
			al::primitives_addon::shutdown();
		}

		if (al::image_addon::is_initialized())
		{
			al::image_addon::shutdown();
		}

		if (al::font_addon::is_initialized())
		{
			al::font_addon::shutdown();
		}

		if (al::audio_addon::is_installed())
		{
			al::audio_addon::shutdown();
		}

		if (al::is_mouse_installed())
		{
			al::uninstall_mouse();
		}

		if (al::is_keyboard_installed())
		{
			al::uninstall_keyboard();
		}

		if (wind::lout.is_open())
		{
			wind::lout.close();
		}

		wind::lout << "Shutting down Done" << wind::endl;

		if (al::is_system_installed())
		{
			al::uninstall_system();
		}
	}

	export auto init(appdata_t& appdata) -> bool
	{
		if (!al::init())
		{
			return false;
		}

		wind::lout.open("elephant_log.txt");

		wind::lout << "Initializing Start" << wind::endl;

		if (!al::install_keyboard())
		{
			wind::lout << "Failed to install keyboard." << wind::endl;
			return false;
		}

		if (!al::install_mouse())
		{
			wind::lout << "Failed to install mouse." << wind::endl;
			return false;
		}

		if (!al::audio_addon::install())
		{
			wind::lout << "Failed to install audio addon." << wind::endl;
			return false;
		}

		if (!al::acodec_addon::init())
		{
			wind::lout << "Failed to initialize audio codec addon." << wind::endl;
			return false;
		}

		if (!al::image_addon::init())
		{
			wind::lout << "Failed to initialize image addon." << wind::endl;
			return false;
		}

		if (!al::primitives_addon::init())
		{
			wind::lout << "Failed to initialize primitives addon." << wind::endl;
			return false;
		}

		if (!al::font_addon::init())
		{
			wind::lout << "Failed to initialize font addon." << wind::endl;
			return false;
		}

		if (!al::ttf_addon::init())
		{
			wind::lout << "Failed to initialize ttf addon." << wind::endl;
			return false;
		}

		al::set_new_bitmap_flags(ALLEGRO::BITMAP_FLAG_MIN_LINEAR | ALLEGRO::BITMAP_FLAG_MAG_LINEAR | ALLEGRO::BITMAP_FLAG_MIPMAP);
		al::set_new_display_option(ALLEGRO::DISPLAY_OPTION_SAMPLE_BUFFERS, 1, ALLEGRO::DISPLAY_OPTION_IMPORTANCE_SUGGEST);
		al::set_new_display_option(ALLEGRO::DISPLAY_OPTION_SAMPLES, 4, ALLEGRO::DISPLAY_OPTION_IMPORTANCE_SUGGEST);
		al::set_new_display_option(ALLEGRO::DISPLAY_OPTION_DEPTH_SIZE, 16, ALLEGRO::DISPLAY_OPTION_IMPORTANCE_SUGGEST);
		al::set_new_display_flags(ELEPHANT::APP_DISPLAY_FLAGS);
		al::set_new_window_title(ELEPHANT::APP_NAME.data());
		appdata.m_display = al::create_display(ELEPHANT::APP_DISPLAY_WIDTH, ELEPHANT::APP_DISPLAY_HEIGHT);
		if (!appdata.m_display)
		{
			wind::lout << "Failed to create display." << wind::endl;
			return false;
		}

		appdata.m_event_queue = al::create_event_queue();
		if (!appdata.m_event_queue)
		{
			wind::lout << "Failed to create event queue." << wind::endl;
			return false;
		}

		appdata.m_timer = al::create_timer(1.0 / ELEPHANT::UPDATE_RATE);
		if (!appdata.m_timer)
		{
			wind::lout << "Failed to create timer." << wind::endl;
			return false;
		}

		al::register_event_source(appdata.m_event_queue, al::get_display_event_source(appdata.m_display));
		al::register_event_source(appdata.m_event_queue, al::get_timer_event_source(appdata.m_timer));
		al::register_event_source(appdata.m_event_queue, al::get_keyboard_event_source());
		al::register_event_source(appdata.m_event_queue, al::get_mouse_event_source());



		appdata.m_input.m_key_states.fill(ELEPHANT::BUTTON_DEFAULT);
		appdata.m_input.m_mouse_states.fill(ELEPHANT::BUTTON_DEFAULT);

		if (!assets::load(appdata.m_assets))
		{
			wind::lout << "Failed to load assets." << wind::endl;
			return false;
		}

		wind::lout << "Initializing Done" << wind::endl;

		return true;
	}

	static auto input(appdata_t& appdata) -> void
	{
		ALLEGRO::EVENT event;

		while (!al::is_event_queue_empty(appdata.m_event_queue))
		{
			al::get_next_event(appdata.m_event_queue, event);

			switch (event.type)
			{
			case ALLEGRO::EVENT_TYPE_DISPLAY_CLOSE:
			{
				appdata.m_flags &= ~ELEPHANT::APP_FLAG_RUNNING;
			} break;
			case ALLEGRO::EVENT_TYPE_DISPLAY_RESIZE:
			{
				al::acknowledge_resize(appdata.m_display);
			} break;
			case ALLEGRO::EVENT_TYPE_TIMER:
			{
				appdata.m_flags |= ELEPHANT::APP_FLAG_UPDATE;
			} break;
			case ALLEGRO::EVENT_TYPE_MOUSE_BUTTON_DOWN:
			{
				std::uint32_t button_index = event.mouse.button;

				appdata.m_input.m_mouse_states[button_index] |= ELEPHANT::BUTTON_PRESSED | ELEPHANT::BUTTON_CHANGED;
			} break;
			case ALLEGRO::EVENT_TYPE_MOUSE_BUTTON_UP:
			{
				std::uint32_t button_index = event.mouse.button;

				appdata.m_input.m_mouse_states[button_index] &= ~ELEPHANT::BUTTON_PRESSED;
				appdata.m_input.m_mouse_states[button_index] |= ELEPHANT::BUTTON_CHANGED;
			} break;
			case ALLEGRO::EVENT_TYPE_MOUSE_AXES:
			{
				appdata.m_input.m_mouse_position.first = static_cast<float>(event.mouse.x);
				appdata.m_input.m_mouse_position.second = static_cast<float>(event.mouse.y);
				appdata.m_input.m_mouse_wheel = static_cast<float>(event.mouse.dz);
			} break;
			case ALLEGRO::EVENT_TYPE_KEY_DOWN:
			{
				appdata.m_input.m_key_states[event.keyboard.keycode] |= ELEPHANT::BUTTON_PRESSED | ELEPHANT::BUTTON_CHANGED;
			} break;
			case ALLEGRO::EVENT_TYPE_KEY_UP:
			{
				appdata.m_input.m_key_states[event.keyboard.keycode] &= ~ELEPHANT::BUTTON_PRESSED;
				appdata.m_input.m_key_states[event.keyboard.keycode] |= ELEPHANT::BUTTON_CHANGED;
			} break;
			default:
				break;
			}
		}
	}

	static auto update(appdata_t& appdata) -> void
	{
		if (appdata.m_input.m_key_states[ALLEGRO::KEY_ESCAPE] & ELEPHANT::BUTTON_PRESSED)
		{
			appdata.m_flags &= ~ELEPHANT::APP_FLAG_RUNNING;
			return;
		}

		if (appdata.m_input.m_mouse_wheel != 0.0f)
		{
			appdata.m_zoom += appdata.m_input.m_mouse_wheel * 0.1f;
			appdata.m_zoom = std::max(0.1f, std::min(appdata.m_zoom, 10.0f));
			appdata.m_input.m_mouse_wheel = 0.0f;
		}

		for (auto& key_state : appdata.m_input.m_key_states)
		{
			key_state &= ~ELEPHANT::BUTTON_CHANGED;
		}

		for (auto& mouse_state : appdata.m_input.m_mouse_states)
		{
			mouse_state &= ~ELEPHANT::BUTTON_CHANGED;
		}
	}

	static auto render(appdata_t& appdata) -> void
	{
		ALLEGRO::TRANSFORM current_transform;
		ALLEGRO::TRANSFORM transform;
		ALLEGRO::BITMAP target_bitmap = al::get_target_bitmap();
		ALLEGRO::BITMAP normal_bitmap = appdata.m_assets.m_images[std::to_underlying(ELEPHANT::ASSETS::IMAGE::ID::NORMAL)];
		ALLEGRO::BITMAP robot_bitmap = appdata.m_assets.m_images[std::to_underlying(ELEPHANT::ASSETS::IMAGE::ID::ROBOT)];
		ALLEGRO::BITMAP normal_bubble = appdata.m_assets.m_thoughts[std::to_underlying(ELEPHANT::ASSETS::IMAGE::THOUGHT::ID::NORMAL)];
		ALLEGRO::BITMAP robot_bubble = appdata.m_assets.m_thoughts[std::to_underlying(ELEPHANT::ASSETS::IMAGE::THOUGHT::ID::ROBOT)];

		ALLEGRO::SHADER shader = appdata.m_assets.m_shader;
		vec2f_t target_size
		{
			static_cast<float>(al::get_bitmap_width(target_bitmap)),
			static_cast<float>(al::get_bitmap_height(target_bitmap))
		};
		vec2f_t bitmap_size
		{
			static_cast<float>(al::get_bitmap_width(normal_bitmap)),
			static_cast<float>(al::get_bitmap_height(normal_bitmap))
		};
		vec2f_t center_offset
		{
			target_size.first * 0.5f,
			target_size.second * 0.5f
		};
		vec2f_t bitmap_offset
		{
			-bitmap_size.first,
			-bitmap_size.second * 0.5f
		};
		vec2f_t bubble_offset
		{
			0.0f,
			-bitmap_size.second * 0.5f
		};

		al::copy_transform(current_transform, al::get_current_transform());
		al::identity_transform(transform);
		al::scale_transform(transform, appdata.m_zoom, appdata.m_zoom);
		al::translate_transform(transform, center_offset.first, center_offset.second);
		al::compose_transform(transform, current_transform);
		al::use_transform(transform);

		al::use_shader(shader);
		al::set_shader_float_vector("uResolution", 2, &target_size.first, 1);
		al::set_shader_float_vector("uMouse", 2, &appdata.m_input.m_mouse_position.first, 1);
		al::set_shader_float("uScale", bitmap_size.second * appdata.m_zoom);
		al::set_shader_float("uRadius", 0.25f);
		al::set_shader_float("uFade", 0.1f);
		al::set_shader_sampler("uTexture", robot_bitmap, 1);

		al::clear_to_color(al::map_rgb(0x71, 0xc9, 0xff));

		al::draw_bitmap(normal_bitmap, bitmap_offset.first, bitmap_offset.second, 0);


		al::set_shader_sampler("uTexture", robot_bubble, 1);
		al::draw_bitmap(normal_bubble, bubble_offset.first, bubble_offset.second, 0);

		al::use_shader();
		al::use_transform(current_transform);


		al::flip_display();
	}

	static auto loop(appdata_t& appdata) -> void
	{
		al::start_timer(appdata.m_timer);

		while (appdata.m_flags & ELEPHANT::APP_FLAG_RUNNING)
		{
			input(appdata);

			if (appdata.m_flags & ELEPHANT::APP_FLAG_UPDATE)
			{
				update(appdata);
				appdata.m_flags &= ~ELEPHANT::APP_FLAG_UPDATE;
			}

			render(appdata);
			al::rest(0.01);
		}

		al::stop_timer(appdata.m_timer);
	}

	export auto run(const std::span<std::string_view> args) -> std::int32_t
	{
		appdata_t appdata;
		
		if (init(appdata))
		{
			loop(appdata);
		}
	
		shutdown(appdata);
		
		return 0;
	}
}
