#pragma once

#include <fstream>
#include <iostream>
#include <string>
#include <chrono>
#include <ctime>
#include <sstream>
#include <mutex>
#include <filesystem>
#include <source_location>
#include <memory>
#include "iservice.h"

namespace rengage::services::logging
{
	/**
	 * @brief Represents the severity of a log message.
	 */
	enum class LogSeverity
	{
		INFO, ///< Informational message.
		WARNING, ///< Warning message.
		ERROR, ///< Error message.
		DEBUG ///< Diagnostic message intended for debugging.
	};

	/**
	 * @brief Converts a log severity value to its textual representation.
	 *
	 * @param severity Severity value to convert.
	 * @return The uppercase textual representation of @p severity.
	 */
	inline std::string log_severity_to_str(const LogSeverity severity)
	{
		switch (severity)
		{
		case LogSeverity::WARNING:
			return "WARNING";

		case LogSeverity::ERROR:
			return "ERROR";

		case LogSeverity::DEBUG:
			return "DEBUG";

		case LogSeverity::INFO:
		default:
			return "INFO";
		}
	}

	/**
	 * @brief Builds the prefix used for a formatted log message.
	 *
	 * The prefix includes the current date and time, milliseconds since the
	 * Unix epoch, source file name, source line number, function name, and
	 * message severity.
	 *
	 * @param severity Severity of the log message.
	 * @param location Source location associated with the log message.
	 * @return A formatted log message prefix.
	 */
	inline std::string get_log_prefix(
		const LogSeverity severity,
		const std::source_location& location)
	{
		auto sys_time_now = std::chrono::system_clock::now();
		auto time_now = std::chrono::system_clock::to_time_t(sys_time_now);
		auto ms_since_epoch = std::chrono::duration_cast<std::chrono::milliseconds>(
			sys_time_now.time_since_epoch());
		std::stringstream ss;
		char time_str[26];

		ctime_s(time_str, sizeof time_str, &time_now);

		for (int i = 0; i < sizeof(time_str); ++i) {
			if (time_str[i] == '\n')
			{
				time_str[i] = '\0';
				break;
			}
		}

		//TODO: Move this filename extraction logic to dedicated, stand-alone function.
		std::string file_path = location.file_name();
		std::string file_name_only;
		size_t name_start_index = -1;
		if (!file_path.empty())
		{
			for (size_t i = file_path.size(); i-- > 0; )
			{
				if (file_path[i] == '/' || file_path[i] == '\\')
				{
					name_start_index = i + 1;
					break;
				}
			}
		}

		if (name_start_index)
		{
			file_name_only = file_path.substr(name_start_index);
		}

		ss << "[ " << time_str << " | " << ms_since_epoch.count() << " (ms) | "
			<< file_name_only << '(' << location.line() << ") '" << location.function_name() << "' | "
			<< log_severity_to_str(severity) << " ] : ";

		return ss.str();
	}

	/**
	 * @brief Defines the interface for logging services.
	 *
	 * Implementations receive log messages together with their severity and
	 * source location.
	 */
	class ILogger : public IService
	{
	public:
		/**
		 * @brief Destroys the logger.
		 */
		virtual ~ILogger() = default;

		/**
		 * @brief Writes a message to the logging service.
		 *
		 * @param severity Severity of the message.
		 * @param msg Message to write.
		 * @param location Source location of the caller. Defaults to the
		 * current source location.
		 */
		virtual void log(
			LogSeverity severity,
			std::string msg,
			std::source_location location = std::source_location::current()) = 0;
	};
}