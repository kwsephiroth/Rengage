#pragma once
#include <unordered_map>
#include <variant>
#include <format>
#include <iostream>
#include <memory>
#include <assert.h>
#include "../interfaces/iservice.h"

namespace rengage::services
{
	template<typename T>
	concept ServiceType = std::derived_from<T, IService>;

	using TypeHashCode = size_t;

	/**
	 * @brief Provides global access to registered services.
	 *
	 * Services are registered by type and can later be retrieved through the
	 * same type.
	 */
	class ServiceLocator
	{
	public:
		/**
		 * @brief Registers a service instance.
		 *
		 * Ownership of the service is transferred to the service locator. If a
		 * service of the same type is already registered, it is replaced.
		 *
		 * @tparam T Service type derived from IService.
		 * @param service Service instance to register.
		 */
		template<ServiceType T>
		static void provide_service(std::unique_ptr<T> service)
		{
			auto& type_id = typeid(T);
			if (!service)
			{
				auto type_name = type_id.name();
				auto error_msg = std::format("Null service '{}' provided.", type_name);
				std::cout << error_msg << std::endl;
				assert(true);
			}
			m_services_map[type_id.hash_code()] = std::move(service);
		}

		/**
		 * @brief Retrieves a registered service.
		 *
		 * The returned pointer shares ownership of the service registered in the
		 * service locator.
		 *
		 * @tparam T Service type derived from IService.
		 * @return Shared pointer to the registered service instance.
		 */
		template<ServiceType T>
		static std::shared_ptr<T> get_service()
		{
			auto& type_id = typeid(T);
			auto it = m_services_map.find(type_id.hash_code());

			// Check if service has not been provided yet.
			if (it == m_services_map.end())
			{
				auto type_name = type_id.name();
				auto error_msg = std::format("Requested service '{}' has not yet been provided.", type_name);
				std::cout << error_msg << std::endl;
				assert(true);
			}

			auto service_ptr = std::dynamic_pointer_cast<T>(it->second);
			assert(service_ptr != nullptr);

			return service_ptr;
		}

	private:
		static inline std::unordered_map<TypeHashCode, std::shared_ptr<IService>> m_services_map; ///< Stores registered service instances by type hash.
	};
}