// SPDX-License-Identifier: MIT
// SPDX-FileCopyrightText: 2024-2026 null8626 & Top.gg

#pragma once

#include <gtest/gtest.h>
#include <topgg/topgg.h>

#define TOPGG_FIXTURE(prefix, base_fixture_type, test_name)               \
  using prefix##_##test_name##_fixture = topgg::tests::base_fixture_type; \
                                                                          \
  TEST_F(prefix##_##test_name##_fixture, test_name)

namespace topgg::tests {
class base_fixture : public testing::Test {
  std::mutex m_mutex{};
  std::condition_variable m_condvar{};
  bool m_ready{};

 public:
  inline void done() {
    std::lock_guard<std::mutex> guard{m_mutex};

    m_ready = true;

    m_condvar.notify_one();
  }

  inline void wait() {
    std::unique_lock<std::mutex> guard{m_mutex};

    EXPECT_TRUE(m_condvar.wait_for(guard, std::chrono::milliseconds(1000),
                                   [this]() { return m_ready; }))
        << "Request timed out";
  }
};

struct base_paginated_fixture : public base_fixture {
  static inline std::string previous_cursor{};
};
};  // namespace topgg::tests