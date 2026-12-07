#pragma once
#include <any>
#include <glm/glm.hpp>

namespace rengage
{
	/**
	 * @brief Identifies the type of an observable event.
	 */
	enum class EventType
	{
		Undefined = 0, ///< Represents an undefined event.
		KeyPressed, ///< Indicates that a key was pressed.
		KeyReleased, ///< Indicates that a key was released.
		KeyRepeated, ///< Indicates that a key press was repeated.
		MouseMoved, ///< Indicates that the mouse position changed.
		MouseButtonPressed, ///< Indicates that a mouse button was pressed.
		MouseButtonReleased, ///< Indicates that a mouse button was released.
		MouseScrolled ///< Indicates that the mouse wheel was scrolled.
	};

	using EventArgs = std::any; ///< Stores event-specific arguments.
	using Key = int; ///< Represents a keyboard key.
	using Coordinate2D = glm::vec2; ///< Represents a two-dimensional coordinate.
	using Offsets2D = glm::vec2; ///< Represents two-dimensional offsets.

	/**
	 * @brief Defines the interface for objects that receive event notifications.
	 */
	class IObserver
	{
	public:
		/**
		 * @brief Destroys the observer.
		 */
		virtual ~IObserver() = default;

		/**
		 * @brief Notifies the observer of an event.
		 *
		 * @param event_type Type of the event.
		 * @param event_args Event-specific arguments.
		 */
		virtual void on_notify(EventType event_type, EventArgs event_args) = 0;
	};
}
