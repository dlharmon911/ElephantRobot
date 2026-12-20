export module elephant:shader;

import :common;
import :constants;

namespace elephant
{
	export using shader_t = ALLEGRO::SHADER;

	namespace shader
	{
		export auto build(shader_t& shader, const std::string& vertex_shader, const std::string& fragment_shader) -> bool
		{
			shader = al::create_shader(ALLEGRO::SHADER_GLSL);

			if (!shader)
			{
				wind::lout << "Failed to create shader." << wind::endl;
				return false;
			}

			if (!al::attach_shader_source(shader, ALLEGRO::VERTEX_SHADER, vertex_shader.data()))
			{
				wind::lout << "Failed to attach vertex shader source" << wind::endl;
				return false;
			}

			if (!al::attach_shader_source(shader, ALLEGRO::PIXEL_SHADER, fragment_shader.data()))
			{
				wind::lout << "Failed to attach fragment shader source" << wind::endl;
				return false;
			}

			if (!al::build_shader(shader))
			{
				wind::lout << "Failed to build shader." << wind::endl;
				return false;
			}

			return true;
		}

		export auto load(shader_t& shader, const std::string& vertex_filename, const std::string& fragment_filename) -> bool
		{
			shader = al::create_shader(ALLEGRO::SHADER_GLSL);
			
			if (!shader)
			{
				wind::lout << "Failed to create shader." << wind::endl;
				return false;
			}
			
			if (!al::attach_shader_source_file(shader, ALLEGRO::VERTEX_SHADER, vertex_filename.data()))
			{
				wind::lout << "Failed to attach vertex shader source file: " << vertex_filename << wind::endl;
				return false;
			}

			if (!al::attach_shader_source_file(shader, ALLEGRO::PIXEL_SHADER, fragment_filename.data()))
			{
				wind::lout << "Failed to attach fragment shader source file: " << fragment_filename << wind::endl;
				return false;
			}
			
			if (!al::build_shader(shader))
			{
				wind::lout << "Failed to build shader." << wind::endl;
				return false;
			}

			return true;
		}
	}
}
