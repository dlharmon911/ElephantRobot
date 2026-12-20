export module elephant:input;

import :common;
import :constants;

namespace elephant
{
	export struct input_t
	{
		std::array<std::int32_t, ALLEGRO::KEY_MAX> m_key_states{ 0 };
		std::array<std::uint32_t, 8> m_mouse_states{ 0 };
		std::pair<float, float> m_mouse_position{ 0.0f, 0.0f };
		float m_mouse_wheel{ 0.0f };
	};
}
