#pragma once
#include "../../interfaces/ilogger.h"

namespace rengage::services::logging
{
	/**
	 * @brief Logger implementation that writes messages to the console.
	 */
	class ConsoleLogger final : public ILogger
	{
	public:
		/**
		 * @brief Constructs a console logger.
		 */
		ConsoleLogger() = default;

		/**
		 * @brief Writes a message to the console.
		 *
		 * @param severity Severity of the message.
		 * @param msg Message to write.
		 * @param location Source location of the caller.
		 */
		void log(
			LogSeverity severity,
			std::string msg,
			std::source_location location = std::source_location::current()) override;
	};
}