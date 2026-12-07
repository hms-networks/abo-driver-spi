/*
 * SPDX-License-Identifier: LicenseRef-HMS-INT-4-Clause-1.0
 * Copyright (c) 2026 HMS Industrial Networks AB
 *
 * This file is part of the HMS Anybus ONE SDK and must only be used with
 * HMS products. See the LICENSE file in the root of the SDK for full
 * license terms.
 *
 * File:        abo_spi_platform.h
 * Description: Memory functions of the driver: the project's, from the header
 *              ABO_SPI_SETTINGS_FILE names, else the C library's
 */

#ifndef ABO_SPI_PLATFORM_H
#define ABO_SPI_PLATFORM_H

#ifdef ABO_SPI_SETTINGS_FILE
#include ABO_SPI_SETTINGS_FILE
#endif

/** @brief Copy memory, as memcpy(). */
#ifndef ABO_PORT_COPY_MEMORY
#include <string.h>
#define ABO_PORT_COPY_MEMORY(destination, source, length) memcpy((destination), (source), (length))
#endif

/** @brief Set memory, as memset(). */
#ifndef ABO_PORT_SET_MEMORY
#include <string.h>
#define ABO_PORT_SET_MEMORY(destination, value, length) memset((destination), (value), (length))
#endif

#endif /* ABO_SPI_PLATFORM_H */
