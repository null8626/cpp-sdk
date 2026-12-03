// SPDX-License-Identifier: MIT
// SPDX-FileCopyrightText: 2024-2026 null8626 & Top.gg

#include <topgg_tests/topgg_tests.h>

TEST(widgets_suite, generate) {
  EXPECT_EQ(topgg::widget::large(topgg::platform::p_discord,
                                 topgg::project_type::pt_bot, 12345),
            TOPGG_BASE_URL "/widgets/large/discord/bot/12345");
  EXPECT_EQ(topgg::widget::votes(topgg::platform::p_discord,
                                 topgg::project_type::pt_server, 12345, true),
            TOPGG_BASE_URL
            "/widgets/small/votes/discord/server/12345?hideAvatar=true");
  EXPECT_EQ(topgg::widget::owner(topgg::platform::p_roblox,
                                 topgg::project_type::pt_game, 12345),
            TOPGG_BASE_URL "/widgets/small/owner/roblox/game/12345");
  EXPECT_EQ(topgg::widget::social(topgg::platform::p_discord,
                                  topgg::project_type::pt_bot, 12345, true),
            TOPGG_BASE_URL
            "/widgets/small/social/discord/bot/12345?hideAvatar=true");
}