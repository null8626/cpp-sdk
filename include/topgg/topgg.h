// SPDX-License-Identifier: MIT
// SPDX-FileCopyrightText: 2024-2026 null8626 & Top.gg

#pragma once

/**
 * @brief The current version used by the SDK.
 *
 * @since 2.0.0
 */
#define TOPGG_VERSION 0x020000

/**
 * @brief The current version used by the SDK as a string.
 *
 * @since 2.0.0
 */
#define TOPGG_VERSION_STRING "2.0.0"

/**
 * @brief The current major version used by the SDK.
 *
 * @since 2.0.0
 */
#define TOPGG_VERSION_MAJOR ((TOPGG_VERSION & 0xff0000) >> 16)

/**
 * @brief The current minor version used by the SDK.
 *
 * @since 2.0.0
 */
#define TOPGG_VERSION_MINOR ((TOPGG_VERSION & 0xff00) >> 8)

/**
 * @brief The current patch version used by the SDK.
 *
 * @since 2.0.0
 */
#define TOPGG_VERSION_PATCH (TOPGG_VERSION & 0xff)

// clang-format off
#include <topgg/models.h>
#include <topgg/util.h>
#include <topgg/webhooks/models.h>
#include <topgg/webhooks/client.h>
#include <topgg/exception.h>
#include <topgg/result.h>
#include <topgg/client.h>
#include <topgg/widget.h>
// clang-format on
