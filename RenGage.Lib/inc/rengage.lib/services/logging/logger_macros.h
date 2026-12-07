#pragma once
#include "../../interfaces/ilogger.h"
#include "../service_locator.h"

/**
 * @brief Retrieves the registered logger service.
 *
 * Creates a local logger service pointer for use by the logging macros.
 */
#define FETCH_LOGGER_SERVICE() auto logger_service_ptr = rengage::services::ServiceLocator::get_service<rengage::services::logging::ILogger>();																											\

/**
 * @brief Logs an informational message.
 *
 * @param msg Message to log.
 */
#define LOG_INFO(msg)																\
{																					\
	FETCH_LOGGER_SERVICE()															\
	logger_service_ptr->log(rengage::services::logging::LogSeverity::INFO, msg);	\
}

/**
 * @brief Logs a warning message.
 *
 * @param msg Message to log.
 */
#define LOG_WARNING(msg)															\
{																					\
	FETCH_LOGGER_SERVICE()															\
	logger_service_ptr->log(rengage::services::logging::LogSeverity::WARNING, msg);	\
}

/**
 * @brief Logs an error message.
 *
 * @param msg Message to log.
 */
#define LOG_ERROR(msg)																\
{																					\
	FETCH_LOGGER_SERVICE()															\
	logger_service_ptr->log(rengage::services::logging::LogSeverity::ERROR, msg);	\
}

/**
 * @brief Logs a debug message.
 *
 * @param msg Message to log.
 */
#define LOG_DEBUG(msg)																\
{																					\
	FETCH_LOGGER_SERVICE()															\
	logger_service_ptr->log(rengage::services::logging::LogSeverity::DEBUG, msg);	\
}

