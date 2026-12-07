#pragma once
#include "iobserver.h"

namespace rengage
{
	/**
	 * @brief Defines the interface for objects that notify observers of events.
	 */
	class IObservable
	{
	public:
		/**
		 * @brief Destroys the observable.
		 */
		virtual ~IObservable() = default;

		/**
		 * @brief Registers an observer.
		 *
		 * @param observer Observer to register.
		 */
		virtual void add_observer(IObserver* observer) = 0;

		/**
		 * @brief Unregisters an observer.
		 *
		 * @param observer Observer to unregister.
		 */
		virtual void remove_observer(IObserver* observer) = 0;
	};
}
