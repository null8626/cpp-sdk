// SPDX-License-Identifier: MIT
// SPDX-FileCopyrightText: 2024-2026 null8626 & Top.gg

#include <topgg_tests/topgg_tests.h>

using env = topgg::tests::oauth2_client_environment;

TOPGG_FIXTURE(oauth2, base_fixture, exchange_url) {
  ASSERT_FALSE(env::url && env::url->url.empty())
      << "oauth2_url must be generated";

  env::url->exchange(
      "code", [this](const topgg::result<topgg::oauth2_session>& result) {
        EXPECT_NO_THROW({
          const auto& session{result.get()};

          env::client = env::manager->new_client(session);
        });

        done();
      });

  wait();
}

TOPGG_FIXTURE(oauth2, base_paginated_fixture, get_projects_cursor) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  topgg::tests::server::global->set_cursor_variant(true);

  env::client->get_projects(
      [this](const topgg::paginated_result<topgg::partial_project>& result) {
        EXPECT_FALSE(result.is_last())
            << "get_projects_cursor test mustn't be considered as the "
               "last page";

        EXPECT_NO_THROW({
          const auto& output = result.get();

          previous_cursor = output.second;
        });

        done();
      });

  wait();
}

TOPGG_FIXTURE(oauth2, base_paginated_fixture, get_projects) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";
  ASSERT_FALSE(previous_cursor.empty())
      << "get_projects_cursor test must succeed";

  topgg::tests::server::global->set_cursor_variant(false);

  env::client->get_projects(
      previous_cursor,
      [this](const topgg::paginated_result<topgg::partial_project>& result) {
        EXPECT_TRUE(result.is_last())
            << "get_projects test must be considered as the last page";

        EXPECT_NO_THROW({
          const auto& output = result.get();

          previous_cursor = output.second;
        });

        done();
      });

  wait();
}

TOPGG_FIXTURE(oauth2, base_fixture, get_project) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  env::client->get_project(364806029876555776,
                           [this](const topgg::result<topgg::project>& result) {
                             EXPECT_NO_THROW(result.get());
                             done();
                           });

  wait();
}

TOPGG_FIXTURE(oauth2, base_fixture, edit_project) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  topgg::locale_map headline{};

  headline.set(topgg::locale::l_english, "hello this is a headline");
  headline.set(topgg::locale::l_german, "hallo das ist eine Überschrift");

  topgg::locale_map page_content{};

  page_content.set(topgg::locale::l_english, TOPGG_TEST_LOREM_IPSUM);
  page_content.set(topgg::locale::l_german, TOPGG_TEST_LOREM_IPSUM);

  env::client->edit_project(364806029876555776, headline, page_content,
                            [this](const topgg::empty_result& result) {
                              EXPECT_NO_THROW(result.check());
                              done();
                            });

  wait();
}

TOPGG_FIXTURE(oauth2, base_fixture, post_announcement) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  env::client->post_announcement(364806029876555776, "My project announcement",
                                 TOPGG_TEST_LOREM_IPSUM,
                                 topgg::announcement_category::ac_announcement,
                                 [this](const topgg::empty_result& result) {
                                   EXPECT_NO_THROW(result.check());
                                   done();
                                 });

  wait();
}

TOPGG_FIXTURE(oauth2, base_fixture, post_commands) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  env::client->post_commands(
      364806029876555776,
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

TOPGG_FIXTURE(oauth2, base_fixture, post_discord_bot_metrics) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  env::client->post_metrics(364806029876555776,
                            topgg::discord_bot_metrics::server_count(15),
                            [this](const topgg::empty_result& result) {
                              EXPECT_NO_THROW(result.check());
                              done();
                            });

  wait();
}

TOPGG_FIXTURE(oauth2, base_fixture, post_discord_server_metrics) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  env::client->post_metrics(364806029876555776,
                            topgg::discord_server_metrics::member_count(15),
                            [this](const topgg::empty_result& result) {
                              EXPECT_NO_THROW(result.check());
                              done();
                            });

  wait();
}

TOPGG_FIXTURE(oauth2, base_fixture, post_roblox_game_metrics) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  env::client->post_metrics(364806029876555776, topgg::roblox_game_metrics{15},
                            [this](const topgg::empty_result& result) {
                              EXPECT_NO_THROW(result.check());
                              done();
                            });

  wait();
}

TOPGG_FIXTURE(oauth2, base_fixture, post_timestamped_metrics) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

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

  env::client->post_metrics(364806029876555776, timestamped_metrics,
                            [this](const topgg::empty_result& result) {
                              EXPECT_NO_THROW(result.check());
                              done();
                            });

  wait();
}

TOPGG_FIXTURE(oauth2, base_paginated_fixture, get_votes_cursor) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  topgg::tests::server::global->set_cursor_variant(true);

  env::client->get_votes(
      364806029876555776, time(nullptr) - 3600,
      [this](const topgg::paginated_result<topgg::vote>& result) {
        EXPECT_FALSE(result.is_last())
            << "get_votes_cursor test mustn't be considered as the "
               "last page";

        EXPECT_NO_THROW({
          const auto& output = result.get();

          previous_cursor = output.second;
        });

        done();
      });

  wait();
}

TOPGG_FIXTURE(oauth2, base_paginated_fixture, get_votes) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";
  ASSERT_FALSE(previous_cursor.empty()) << "get_votes_cursor test must succeed";

  topgg::tests::server::global->set_cursor_variant(false);

  env::client->get_votes(
      364806029876555776, previous_cursor,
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

TOPGG_FIXTURE(oauth2, base_fixture, get_vote) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  env::client->get_vote(
      364806029876555776, "661200758510977084", topgg::user_source::us_discord,
      [this](const topgg::result<std::optional<topgg::partial_vote>>& result) {
        EXPECT_NO_THROW(result.get().value());
        done();
      });

  wait();
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif

TOPGG_FIXTURE(oauth2, base_fixture, get_integrations) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  env::client->get_integrations(
      364806029876555776,
      [this](const topgg::result<std::vector<topgg::integration>>& result) {
        EXPECT_NO_THROW(result.get());
        done();
      });

  wait();
}

TOPGG_FIXTURE(oauth2, base_fixture, connect_integration) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  env::client->connect_integration(364806029876555776, 364806029876555776,
                                   [this](const topgg::empty_result& result) {
                                     EXPECT_NO_THROW(result.check());
                                     done();
                                   });

  wait();
}

TOPGG_FIXTURE(oauth2, base_fixture, disconnect_integration) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  env::client->disconnect_integration(
      364806029876555776, 364806029876555776,
      [this](const topgg::empty_result& result) {
        EXPECT_NO_THROW(result.check());
        done();
      });

  wait();
}

TOPGG_FIXTURE(oauth2, base_fixture, get_webhooks) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  env::client->get_webhooks(
      364806029876555776,
      [this](const topgg::result<std::vector<topgg::webhook>>& result) {
        EXPECT_NO_THROW(result.get());
        done();
      });

  wait();
}

TOPGG_FIXTURE(oauth2, base_fixture, create_webhook) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  topgg::base_webhook webhook{"test webhook", "http://localhost:3000/webhooks"};

  env::client->create_webhook(
      364806029876555776, webhook,
      [this](const topgg::result<topgg::webhook>& result) {
        EXPECT_NO_THROW(result.get());
        done();
      });

  wait();
}

TOPGG_FIXTURE(oauth2, base_fixture, delete_webhook) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  env::client->delete_webhook(364806029876555776, 364806029876555776,
                              [this](const topgg::empty_result& result) {
                                EXPECT_NO_THROW(result.check());
                                done();
                              });

  wait();
}

TOPGG_FIXTURE(oauth2, base_fixture, rotate_webhook_secret) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  env::client->rotate_webhook_secret(
      364806029876555776, 364806029876555776,
      [this](const topgg::result<std::string>& result) {
        EXPECT_NO_THROW(result.get());
        done();
      });

  wait();
}

TOPGG_FIXTURE(oauth2, base_fixture, test_webhook) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  env::client->test_webhook(364806029876555776, 364806029876555776,
                            [this](const topgg::empty_result& result) {
                              EXPECT_NO_THROW(result.check());
                              done();
                            });

  wait();
}

TOPGG_FIXTURE(oauth2, base_fixture, get_authorized_user) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  env::client->get_authorized_user(
      [this](const topgg::result<topgg::user>& result) {
        EXPECT_NO_THROW(result.get());
        done();
      });

  wait();
}

TOPGG_FIXTURE(oauth2, base_fixture, get_authorized_user_projects) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  env::client->get_authorized_user_projects(
      [this](const topgg::result<std::vector<topgg::user_project>>& result) {
        EXPECT_NO_THROW(result.get());
        done();
      });

  wait();
}

TOPGG_FIXTURE(oauth2, base_fixture, submit_project) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  topgg::project_submission submission{
      topgg::platform::p_discord, topgg::project_type::pt_bot, "12345",
      "hello this is a headline", TOPGG_TEST_LOREM_IPSUM};

  env::client->submit_project(submission,
                              [this](const topgg::empty_result& result) {
                                EXPECT_NO_THROW(result.check());
                                done();
                              });

  wait();
}

TOPGG_FIXTURE(oauth2, base_fixture, revoke_token) {
  ASSERT_TRUE(env::client) << "exchange_url test must succeed";

  env::client->revoke_token([this](const topgg::empty_result& result) {
    EXPECT_NO_THROW(result.check());
    done();
  });

  wait();
}
