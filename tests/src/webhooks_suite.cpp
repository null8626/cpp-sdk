// SPDX-License-Identifier: MIT
// SPDX-FileCopyrightText: 2024-2026 null8626 & Top.gg

#include <topgg_tests/topgg_tests.h>

#define TOPGG_WEBHOOKS_SUITE(test_name) TEST(webhooks_suite, test_name)

TOPGG_WEBHOOKS_SUITE(verify) {
  constexpr const char secret[]{"abcdefghijklmnopqrstuvwxyz"};
  constexpr const char body[]{
      "{\"type\":\"webhook.test\",\"data\":{\"user\":{\"id\":"
      "\"8226924471638491136\",\"platform_id\":\"661200758510977084\",\"name\":"
      "\"null8626\",\"avatar_url\":\"https://cdn.discordapp.com/avatars/"
      "661200758510977084/"
      "4354318859c319c7ca39753260fdd350.png\"},\"project\":{\"id\":"
      "\"364806029876555776\",\"type\":\"bot\",\"platform\":\"discord\","
      "\"platform_id\":\"1026525568344264724\"}}}"};

  constexpr time_t timestamp{1796226012};
  constexpr const char expected_signature[]{
      "f6374b8d66436391995d21ebf8a9c0b2c332c8db678b5e689270a89f41dc444f"};

  topgg::webhooks::verifier verifier{};

  EXPECT_FALSE(verifier.verify(secret, "", body));
  EXPECT_FALSE(verifier.verify(secret,
                               std::string{"t="} +
                                   std::to_string(timestamp - 400) +
                                   ",v1=" + expected_signature,
                               body));
  EXPECT_FALSE(verifier.verify(
      secret,
      std::string{"t="} + std::to_string(timestamp) + ",v1=" +
          std::string{expected_signature, sizeof(expected_signature) - 11},
      body));
  EXPECT_FALSE(verifier.verify(
      secret, std::string{"t=,v1="} + expected_signature, body));

  EXPECT_TRUE(verifier.verify(secret,
                              std::string{"t="} + std::to_string(timestamp) +
                                  ",v1=" + expected_signature,
                              body));
}

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4834)
#endif

TOPGG_WEBHOOKS_SUITE(parse_vote_create) {
  EXPECT_NO_THROW({
    std::get<topgg::webhooks::vote_create>(
        topgg::webhooks::parse(topgg::tests::MOCK_VOTE_CREATE_PAYLOAD));
  });
}

TOPGG_WEBHOOKS_SUITE(parse_test) {
  EXPECT_NO_THROW({
    std::get<topgg::webhooks::test>(
        topgg::webhooks::parse(topgg::tests::MOCK_TEST_PAYLOAD));
  });
}

TOPGG_WEBHOOKS_SUITE(parse_integration_create) {
  EXPECT_NO_THROW({
    std::get<topgg::webhooks::integration_create>(
        topgg::webhooks::parse(topgg::tests::MOCK_INTEGRATION_CREATE_PAYLOAD));
  });
}

TOPGG_WEBHOOKS_SUITE(parse_integration_delete) {
  EXPECT_NO_THROW({
    std::get<topgg::webhooks::integration_delete>(
        topgg::webhooks::parse(topgg::tests::MOCK_INTEGRATION_DELETE_PAYLOAD));
  });
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif