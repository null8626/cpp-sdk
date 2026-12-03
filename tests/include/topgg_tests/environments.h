// SPDX-License-Identifier: MIT
// SPDX-FileCopyrightText: 2024-2026 null8626 & Top.gg

#pragma once

#include <gtest/gtest.h>

namespace topgg::tests {
template <class C>
struct simple_client_environment : public testing::Environment {
  static inline C* client{nullptr};

  inline void SetUp() { client = new C{""}; }

  inline void TearDown() {
    if (client != nullptr) {
      delete client;

      client = nullptr;
    }
  }
};

struct oauth2_client_environment : public testing::Environment {
  static inline oauth2* manager{nullptr};
  static inline std::shared_ptr<oauth2_url> url{};
  static inline std::shared_ptr<oauth2_client> client{};

  inline void SetUp() {
    manager =
        new oauth2{364806029876555776,
                   "",
                   "http://localhost:3000/topgg/oauth2",
                   {"user.identify", "user.projects.read",
                    "user.projects.write", "project.information.read",
                    "project.information.write", "project.votes.read",
                    "project.metrics.write", "project.announcements.write",
                    "project.webhooks.read", "project.webhooks.write",
                    "project.integrations.read", "project.integrations.write"}};
    url = manager->new_url();
  }

  inline void TearDown() {
    if (client) {
      client.reset();
    }

    if (url) {
      url.reset();
    }

    if (manager != nullptr) {
      delete manager;

      manager = nullptr;
    }
  }
};
};  // namespace topgg::tests