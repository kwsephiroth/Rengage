#pragma once
#include "../../interfaces/ilogger.h"

namespace rengage::services::logging
{
	/**
	 * @brief Logger implementation that discards all messages.
	 *
	 * This logger can be used when logging is disabled or when a no-op logger
	 * is required.
	 */
	class NullLogger final : public ILogger
	{
		/**
		 * @brief Discards a log message.
		 *
		 * @param severity Severity of the message.
		 * @param msg Message to discard.
		 * @param location Source location of the caller.
		 */
		void log(
			LogSeverity severity,
			std::string msg,
			std::source_location location = std::source_location::current()) override
		{
		}
	};
}