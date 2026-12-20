export module elephant:constants;

import :common;

namespace ELEPHANT
{
	export constexpr std::uint32_t APP_FLAG_RUNNING{ 1 << 0 };
	export constexpr std::uint32_t APP_FLAG_UPDATE{ 1 << 1 };
	export constexpr std::string_view APP_NAME{ "Elephant Robot" };
	export constexpr std::int32_t APP_DISPLAY_WIDTH{ 1200 };
	export constexpr std::int32_t APP_DISPLAY_HEIGHT{ 800 };
	export constexpr std::int32_t APP_DISPLAY_FLAGS
    { 
        ALLEGRO::DISPLAY_FLAG_WINDOWED | 
        ALLEGRO::DISPLAY_FLAG_RESIZABLE	| 
        ALLEGRO::DISPLAY_FLAG_OPENGL | 
        ALLEGRO::DISPLAY_FLAG_PROGRAMMABLE_PIPELINE
    };
	export constexpr double UPDATE_RATE{ 60.0 };

	export constexpr std::uint32_t BUTTON_DEFAULT{ 0 };
	export constexpr std::uint32_t BUTTON_CHANGED{ 1 << 0 };
	export constexpr std::uint32_t BUTTON_PRESSED{ 1 << 1 };

	namespace COLOR
	{
		export constexpr ALLEGRO::COLOR BLACK{ 0.0f, 0.0f, 0.0f, 1.0f };
		export constexpr ALLEGRO::COLOR WHITE{ 1.0f, 1.0f, 1.0f, 1.0f };
		export constexpr ALLEGRO::COLOR EIGENGRAU{ 0.0f, 0.0f, 0.0f, 1.0f };
	}
}
