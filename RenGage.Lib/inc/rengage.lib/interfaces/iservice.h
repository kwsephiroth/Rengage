#pragma once

namespace rengage::services
{
	/**
	 * @brief Defines the base interface for services.
	 *
	 * Services derive from this class to provide a common service interface and
	 * lifecycle through a virtual destructor.
	 */
	class IService
	{
	protected:
		/**
		 * @brief Constructs a service.
		 */
		IService() = default;

	public:
		/**
		 * @brief Destroys the service.
		 */
		virtual ~IService() = default;
	};
}