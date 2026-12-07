#pragma once
#include "../../interfaces/ilogger.h"

namespace rengage::services::logging
{
	const std::string LOG_FILE_DIRECTORY = "logs/"; ///< Default directory for log files.
	const std::string LOG_FILE_NAME_PREFIX = "RenGage.Log_"; ///< Prefix used for log file names.
	const std::string LOG_FILE_NAME_SUFFIX = ".log"; ///< File extension used for log files.

	class FileLogger final : public ILogger
	{
	public:
		/**
		 * @brief Constructs a file logger.
		 *
		 * @param log_directory Directory in which the log file is created.
		 */
		FileLogger(std::string log_directory = LOG_FILE_DIRECTORY);

		/**
		 * @brief Destroys the file logger and closes the log file.
		 */
		~FileLogger();

		/**
		 * @brief Writes a message to the log file.
		 *
		 * @param severity Severity of the message.
		 * @param msg Message to write.
		 * @param location Source location of the caller.
		 */
		void log(
			LogSeverity severity,
			std::string msg,
			std::source_location location = std::source_location::current()) override;

		/**
		 * @brief Determines whether the log file was initialized successfully.
		 *
		 * @return @c true if the log file was initialized; otherwise, @c false.
		 */
		bool is_initialized() const;

	private:
		/**
		 * @brief Initializes the log file once for this logger instance.
		 */
		void init_log_file();

		/**
		 * @brief Opens the specified log file.
		 *
		 * @param file_name Name of the file to open.
		 * @return @c true if the file was opened successfully; otherwise,
		 * @c false.
		 */
		bool open_log_file(const std::string file_name);

		std::ofstream m_log_file; ///< Output stream used to write log messages.
		std::string m_log_file_directory; ///< Directory containing the log file.
		std::once_flag m_file_init_flag; ///< Ensures that log-file initialization occurs only once.
		std::mutex m_log_file_mutex; ///< Synchronizes access to the log file.
		bool m_initialized = false; ///< Indicates whether the log file was initialized successfully.
	};
}
