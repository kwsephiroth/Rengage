#pragma once
#include <GL/glew.h>
#include <SOIL2/SOIL2.h>
#include <string>
#include "../services/logging/logger_macros.h"
#include "../services/service_locator.h"

namespace rengage::model {
	/**
	 * @brief Represents an OpenGL texture loaded from a file.
	 */
	class Texture
	{
	public:
		/**
		 * @brief Constructs a texture from the specified file.
		 *
		 * @param filename Path to the texture file.
		 */
		Texture(const std::filesystem::path& filename);

		/**
		 * @brief Gets the texture file path.
		 *
		 * @return The texture file path as a string.
		 */
		const std::string filename() const { return m_filepath.string(); } //TODO: Update this to return a reference rather than a copy.

		/**
		 * @brief Gets the OpenGL texture handle.
		 *
		 * @return The OpenGL texture handle.
		 */
		const GLuint handle() const { return m_handle; }

		/**
		 * @brief Determines whether the texture was loaded successfully.
		 *
		 * @return @c true if the texture is valid; otherwise, @c false.
		 */
		const bool valid() const { return m_valid; }

	private:
		/**
		 * @brief Loads the texture from the configured file path.
		 *
		 * @return @c true if the texture was loaded successfully; otherwise,
		 * @c false.
		 */
		bool load();

		std::filesystem::path m_filepath; ///< Path to the texture file.
		GLuint m_handle; ///< OpenGL texture handle.
		bool m_valid; ///< Indicates whether the texture was loaded successfully.
	};
}

