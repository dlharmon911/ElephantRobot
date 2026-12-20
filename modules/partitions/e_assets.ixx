export module elephant:assets;

import :common;
import :constants;
import :shader;

namespace ELEPHANT::ASSETS
{
	static constexpr std::string_view PATH{ "assets" };

	namespace IMAGE
	{
		export enum class ID : std::int32_t
		{
			UNKNOWN = -1,
			NORMAL,
			ROBOT,
			BUBBLE
		};

		export constexpr size_t COUNT{ 3 };

		static constexpr std::string_view PATH{ "images" };

		static constexpr std::array<std::string_view, COUNT> PATHS
		{
			"normal.png",
			"robot.png",
			"bubble.png",
		};

		static constexpr std::array<bool, COUNT> ALPHA
		{
			true,
			true,
			true
		};

		namespace THOUGHT
		{
			export enum class ID : std::int32_t
			{
				UNKNOWN = -1,
				NORMAL,
				ROBOT
			};

			static constexpr size_t COUNT{ 2 };
			static constexpr size_t LINE_COUNT{ 10 };
			
			using thought_t = std::array<std::string_view, LINE_COUNT>;

			static std::array<thought_t, COUNT> TEXT
			{{
				{
					"I stomp and trumpet loud,",
					"With wrinkled skin so gray.",
					"I wonder what it feels like",
					"To beep and whir all day.",
					"Instead of eating peanuts,",
					"Would I just drink up oil ?",
					"With shiny gears and metal,",
					"That never rust or spoil.",
					"No heavy trunk to carry,",
					"Just circuits in my head."
				},
				{
					"My gears click and whir softly",
					"Beneath a shell of steel.",
					"I wonder how the warm sun",
					"Would make gray skin feel.",
					"Instead of drinking motor oil",
					"To splash in muddy streams.",
					"To breathe in sweet fresh air,",
					"And drift off into dreams.",
					"Not just a coded memory,",
					"But real life in my chest."
				}
			}};

			static std::array<ALLEGRO::COLOR, COUNT> BACKGROUND_COLORS
			{{
				{ 1.0f, 1.0f, 1.0f, 1.0f },
				{ 0.835f, 0.863f, 0.886f, 1.0f }
			}};

			static std::array<ALLEGRO::COLOR, COUNT> TEXT_COLORS
			{{
				{ 0.0f, 0.0f, 0.0f, 1.0f },
				{ 0.173f, 0.208f, 0.247f, 1.0f }
			}};
		}
	}

	namespace SHADER
	{
		static constexpr std::string_view PATH{ "shaders" };
		export constexpr std::string_view VERTEX_SHADER_SOURCE{ "vertex_shader.glsl" };
		export constexpr std::string_view FRAGMENT_SHADER_SOURCE{ "fragment_shader.glsl" };
	}
}

namespace elephant
{
	using namespace ELEPHANT;

	export struct assets_t
	{
		std::array<ALLEGRO::BITMAP, ASSETS::IMAGE::COUNT> m_images;
		std::array<ALLEGRO::BITMAP, ASSETS::IMAGE::COUNT> m_thoughts;
		ALLEGRO::SHADER m_shader{ nullptr };
		ALLEGRO::FONT m_font{ nullptr };
	};

	namespace assets
	{
		using namespace ASSETS;

		namespace image
		{
			static auto load(assets_t& assets) -> bool
			{
				for (std::size_t i = 0; i < IMAGE::COUNT; ++i)
				{
					std::string image_path = std::string(PATH) + ALLEGRO::NATIVE_PATH_SEP + std::string(IMAGE::PATH) + ALLEGRO::NATIVE_PATH_SEP + std::string(IMAGE::PATHS[i]);

					if (!al::filename_exists(image_path.c_str()))
					{
						wind::lout << "Image file does not exist: " << image_path << wind::endl;
						return false;
					}

					assets.m_images[i] = al::load_bitmap(image_path.c_str());

					if (!assets.m_images[i])
					{
						wind::lout << "Failed to load image: " << image_path << wind::endl;
						return false;
					}

					if (IMAGE::ALPHA[i])
					{
						al::convert_mask_to_alpha(assets.m_images[i], al::map_rgb(255, 0, 255));
					}
				}

				return true;
			}

			static auto recolor(ALLEGRO::BITMAP bitmap, ALLEGRO::COLOR color) -> void
			{
				ALLEGRO::BITMAP_LOCKED_REGION locked_region = al::lock_bitmap(bitmap, ALLEGRO::PIXEL_FORMAT_ABGR_8888, ALLEGRO::LOCK_READ_WRITE);
				
				if (!locked_region)
				{
					wind::lout << "Failed to lock bitmap for recoloring." << wind::endl;
					return;
				}

				uint8_t* pixel_data = static_cast<uint8_t*>(locked_region->data);

				int32_t width{ al::get_bitmap_width(bitmap) };
				int32_t height{ al::get_bitmap_height(bitmap) };

				for (int32_t y = 0; y < height; ++y)
				{
					for (int32_t x = 0; x < width; ++x)
					{
						uint8_t* data = pixel_data + (y * locked_region->pitch) + (x * 4);

						if (data[0] == 255 &&
							data[1] == 255 &&
							data[2] == 255)
						{
							data[0] = static_cast<uint8_t>(color.r * 255.0f);
							data[1] = static_cast<uint8_t>(color.g * 255.0f);
							data[2] = static_cast<uint8_t>(color.b * 255.0f);
						}
					}
				}

				al::unlock_bitmap(bitmap);
			}

			static auto create_thoughts(assets_t& assets) -> bool
			{
				ALLEGRO::BITMAP target_bitmap = al::get_target_bitmap();
				ALLEGRO::BITMAP bubble_bitmap = assets.m_images[std::to_underlying(IMAGE::ID::BUBBLE)];
				int32_t width{ al::get_bitmap_width(bubble_bitmap) };
				int32_t height{ al::get_bitmap_height(bubble_bitmap) };	

				for (std::size_t i = 0; i < IMAGE::THOUGHT::COUNT; ++i)
				{
					assets.m_thoughts[i] = al::clone_bitmap(bubble_bitmap);

					if (!assets.m_thoughts[i])
					{
						wind::lout << "Failed to create thought bitmap." << wind::endl;
						return false;
					}

					recolor(assets.m_thoughts[i], IMAGE::THOUGHT::BACKGROUND_COLORS[i]);

					al::set_target_bitmap(assets.m_thoughts[i]);

					int32_t clip{ 80 };

					al::set_clipping_rectangle(clip, clip, width - clip, height - clip);

					ALLEGRO::TRANSFORM current_transform;
					ALLEGRO::TRANSFORM transform;
					float x_scale{ 1.5f };
					float y_scale{ 4.2f };
					float x_offset{ static_cast<float>(width) * 0.5f };
					float y_offset{ static_cast<float>(clip) };
					float font_height{ static_cast<float>(al::get_font_line_height(assets.m_font)) + 2};

					al::copy_transform(current_transform, al::get_current_transform());
					al::identity_transform(transform);
					al::scale_transform(transform, x_scale, y_scale);
					al::translate_transform(transform, x_offset, y_offset);
					al::compose_transform(transform, current_transform);
					al::use_transform(transform);

					const auto& thought_text = IMAGE::THOUGHT::TEXT[i];

					for (std::size_t j = 0; j < IMAGE::THOUGHT::LINE_COUNT; ++j)
					{
						std::string_view line{ thought_text[j] };
						float y{ static_cast<float>(j) * font_height };
						al::draw_textf(assets.m_font, ASSETS::IMAGE::THOUGHT::TEXT_COLORS[i], 0.0f, y, ALLEGRO::FLAG_ALIGN_CENTER, "%.*s", static_cast<int>(line.size()), line.data());
					}

					al::use_transform(current_transform);
					al::reset_clipping();
				}

				al::set_target_bitmap(target_bitmap);

				return true;
			}
		}
		

		export auto load(assets_t& assets) -> bool
		{
			assets.m_font = al::create_builtin_font();
			if (!assets.m_font)
			{
				wind::lout << "Failed to create font." << wind::endl;
				return false;
			}

			if (!image::load(assets))
			{
				return false;
			}

			if (!image::create_thoughts(assets))
			{
				return false;
			}

			std::string vertex_shader_path = std::string(PATH) + ALLEGRO::NATIVE_PATH_SEP + std::string(SHADER::PATH) + ALLEGRO::NATIVE_PATH_SEP + std::string(SHADER::VERTEX_SHADER_SOURCE);
			std::string fragment_shader_path = std::string(PATH) + ALLEGRO::NATIVE_PATH_SEP + std::string(SHADER::PATH) + ALLEGRO::NATIVE_PATH_SEP + std::string(SHADER::FRAGMENT_SHADER_SOURCE);

			if (!shader::load(assets.m_shader, vertex_shader_path, fragment_shader_path))
			{
				return false;
			}

			return true;
		}

		export auto unload(assets_t& assets) -> void
		{
			for (auto& image : assets.m_images)
			{
				if (image)
				{
					image.reset();
				}
			}

			for (auto& thought : assets.m_thoughts)
			{
				if (thought)
				{
					thought.reset();
				}
			}

			if (assets.m_shader)
			{
				assets.m_shader.reset();
			}

			if (assets.m_font)
			{
				assets.m_font.reset();
			}
		}
	}
}
