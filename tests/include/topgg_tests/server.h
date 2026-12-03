// SPDX-License-Identifier: MIT
// SPDX-FileCopyrightText: 2024-2026 null8626 & Top.gg

#pragma once

#ifndef CPPHTTPLIB_OPENSSL_SUPPORT
#define CPPHTTPLIB_OPENSSL_SUPPORT
#endif

#include <gtest/gtest.h>
#include <httplib.h>

namespace topgg::tests {
class server : private httplib::SSLServer, public testing::Environment {
  std::atomic<bool> m_cursor_variant{};
  std::thread m_thread{};

  inline server(const httplib::SSLServer::PemMemory& pem)
      : httplib::SSLServer(pem) {}

 public:
  static inline server* global{nullptr};

  static server* create();

  inline bool get_cursor_variant() { return m_cursor_variant.load(); }

  inline void set_cursor_variant(const bool switch_) {
    m_cursor_variant.store(switch_);
  }

  ~server();
};
};  // namespace topgg::tests