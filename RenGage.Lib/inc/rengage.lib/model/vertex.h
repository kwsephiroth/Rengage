#pragma once
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <unordered_map>
#include <iostream>

namespace rengage::model {

	/**
	 * @brief Identifies the type of a vertex attribute.
	 */
	enum class VertexAttribType
	{
		POSITION, ///< Position attribute.
		NORMAL, ///< Normal vector attribute.
		TEXCOORD ///< Texture coordinate attribute.
	};

	using VertexAttributeIndex = unsigned int; ///< Identifies a vertex attribute index.
	using VertexAttribMap = std::unordered_map<VertexAttribType, VertexAttributeIndex>; ///< Maps vertex attribute types to their indices.

	/**
	 * @brief Represents the attributes of a vertex.
	 */
	struct Vertex
	{
		glm::vec3 m_position; ///< Three-dimensional vertex position.
		glm::vec3 m_normal; ///< Three-dimensional vertex normal.
		glm::vec2 m_uv = { 0,0 }; ///< Two-dimensional texture coordinate.

		/**
		 * @brief Compares two vertices for equality.
		 *
		 * Vertices are equal when their positions, normals, and texture
		 * coordinates match.
		 *
		 * @param rhs Vertex to compare with this vertex.
		 * @return @c true if all vertex attributes match; otherwise, @c false.
		 */
		bool operator == (const Vertex& rhs) {
			if (m_position == rhs.m_position &&
				m_normal == rhs.m_normal &&
				m_uv == rhs.m_uv) {
				return true;
			}
			return false;
		}
	};

	/**
	 * @brief Writes a vertex to an output stream.
	 *
	 * @param os Output stream to which the vertex is written.
	 * @param vertex Vertex to write.
	 * @return Reference to @p os.
	 */
	std::ostream& operator<<(std::ostream& os, const Vertex& vertex);
}