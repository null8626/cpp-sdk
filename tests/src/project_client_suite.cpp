// SPDX-License-Identifier: MIT
// SPDX-FileCopyrightText: 2024-2026 null8626 & Top.gg

#include <topgg_tests/topgg_tests.h>

using env = topgg::tests::simple_client_environment<topgg::project_client>;

TOPGG_FIXTURE(project, base_fixture, get_project) {
  env::client->get_project([this](const topgg::result<topgg::project>& result) {
    EXPECT_NO_THROW(result.get());
    done();
  });

  wait();
}

TOPGG_FIXTURE(project, base_fixture, edit_project) {
  topgg::locale_map headline{};

  headline.set(topgg::locale::l_english, "hello this is a headline");
  headline.set(topgg::locale::l_german, "hallo das ist eine Überschrift");

  topgg::locale_map page_content{};

  page_content.set(topgg::locale::l_english, TOPGG_TEST_LOREM_IPSUM);
  page_content.set(topgg::locale::l_german, TOPGG_TEST_LOREM_IPSUM);

  env::client->edit_project(headline, page_content,
                            [this](const topgg::empty_result& result) {
                              EXPECT_NO_THROW(result.check());
                              done();
                            });

  wait();
}

TOPGG_FIXTURE(project, base_fixture, post_announcement) {
  env::client->post_announcement("My project announcement",
                                 TOPGG_TEST_LOREM_IPSUM,
                                 topgg::announcement_category::ac_announcement,
                                 [this](const topgg::empty_result& result) {
                                   EXPECT_NO_THROW(result.check());
                                   done();
                                 });

  wait();
}

TOPGG_FIXTURE(project, base_fixture, post_commands) {
  env::client->post_commands(
      "[{\"id\":\"1\",\"type\":1,\"application_id\":\"1\",\"name\":"
      "\"test\","
      "\"description\":\"command "
      "description\",\"default_member_permissions\":\"\",\"version\":\"1\"}"
      "]",
      [this](const topgg::empty_result& result) {
        EXPECT_NO_THROW(result.check());
        done();
      });

  wait();
}

TOPGG_FIXTURE(project, base_fixture, post_discord_bot_metrics) {
  env::client->post_metrics(topgg::discord_bot_metrics::server_count(15),
                            [this](const topgg::empty_result& result) {
                              EXPECT_NO_THROW(result.check());
                              done();
                            });

  wait();
}

TOPGG_FIXTURE(project, base_fixture, post_discord_server_metrics) {
  env::client->post_metrics(topgg::discord_server_metrics::member_count(15),
                            [this](const topgg::empty_result& result) {
                              EXPECT_NO_THROW(result.check());
                              done();
                            });

  wait();
}

TOPGG_FIXTURE(project, base_fixture, post_roblox_game_metrics) {
  env::client->post_metrics(topgg::roblox_game_metrics{15},
                            [this](const topgg::empty_result& result) {
                              EXPECT_NO_THROW(result.check());
                              done();
                            });

  wait();
}

TOPGG_FIXTURE(project, base_fixture, post_timestamped_metrics) {
  topgg::timestamped_metrics<topgg::discord_server_metrics>
      timestamped_metrics{};

  const auto now{time(nullptr)};

  timestamped_metrics.add(now - 3600,
                          topgg::discord_server_metrics::member_count(10));
  timestamped_metrics.add(now - 7200,
                          topgg::discord_server_metrics::member_count(11));
  timestamped_metrics.add(now - 10800,
                          topgg::discord_server_metrics::member_count(12));
  timestamped_metrics.add(now - 14400,
                          topgg::discord_server_metrics::member_count(13));

  env::client->post_metrics(timestamped_metrics,
                            [this](const topgg::empty_result& result) {
                              EXPECT_NO_THROW(result.check());
                              done();
                            });

  wait();
}

TOPGG_FIXTURE(project, base_paginated_fixture, get_votes_cursor) {
  topgg::tests::server::global->set_cursor_variant(true);

  env::client->get_votes(
      time(nullptr) - 3600,
      [this](const topgg::paginated_result<topgg::vote>& result) {
        EXPECT_FALSE(result.is_last())
            << "get_votes_cursor test mustn't be considered as the last page";

        EXPECT_NO_THROW({
          const auto& output = result.get();

          previous_cursor = output.second;
        });

        done();
      });

  wait();
}

TOPGG_FIXTURE(project, base_paginated_fixture, get_votes) {
  ASSERT_FALSE(previous_cursor.empty()) << "get_votes_cursor test must succeed";

  topgg::tests::server::global->set_cursor_variant(false);

  env::client->get_votes(
      previous_cursor,
      [this](const topgg::paginated_result<topgg::vote>& result) {
        EXPECT_TRUE(result.is_last())
            << "get_votes test must be considered as the last page";

        EXPECT_NO_THROW({
          const auto& output = result.get();

          previous_cursor = output.second;
        });

        done();
      });

  wait();
}

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4834)
#endif

TOPGG_FIXTURE(project, base_fixture, get_vote) {
  env::client->get_vote(
      "661200758510977084", topgg::user_source::us_discord,
      [this](const topgg::result<std::optional<topgg::partial_vote>>& result) {
        EXPECT_NO_THROW(result.get().value());
        done();
      });

  wait();
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif