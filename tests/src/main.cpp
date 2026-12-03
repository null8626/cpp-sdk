// SPDX-License-Identifier: MIT
// SPDX-FileCopyrightText: 2024-2026 null8626 & Top.gg

#include <topgg_tests/topgg_tests.h>

int main(int argc, char** argv) {
  testing::InitGoogleTest(&argc, argv);

  testing::AddGlobalTestEnvironment(topgg::tests::server::create());
  testing::AddGlobalTestEnvironment(
      new topgg::tests::simple_client_environment<topgg::project_client>);
  testing::AddGlobalTestEnvironment(
      new topgg::tests::simple_client_environment<topgg::application_client>);
  testing::AddGlobalTestEnvironment(
      new topgg::tests::oauth2_client_environment);

  return RUN_ALL_TESTS();
}