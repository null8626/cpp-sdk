// SPDX-License-Identifier: MIT
// SPDX-FileCopyrightText: 2024-2026 null8626 & Top.gg

#include <topgg_tests/topgg_tests.h>

#ifndef TOPGG_BASE_URL_SUFFIX
#define TOPGG_BASE_URL_SUFFIX "/api/v1"
#endif

#define _TOPGG_MOCK_GET(endpoint, mock)                                        \
  Get(TOPGG_BASE_URL_SUFFIX endpoint,                                          \
      []([[maybe_unused]] const httplib::Request& _, httplib::Response& res) { \
        res.set_content(topgg::tests::mock, sizeof(topgg::tests::mock) - 1,    \
                        "application/json");                                   \
        res.status = 200;                                                      \
      })

#define _TOPGG_MOCK_PAGINATED_GET(server, endpoint, mock)                     \
  Get(TOPGG_BASE_URL_SUFFIX endpoint,                                         \
      [server]([[maybe_unused]] const httplib::Request& _,                    \
               httplib::Response& res) {                                      \
        if (server->get_cursor_variant()) {                                   \
          res.set_content(topgg::tests::mock##_CURSOR,                        \
                          sizeof(topgg::tests::mock##_CURSOR) - 1,            \
                          "application/json");                                \
        } else {                                                              \
          res.set_content(topgg::tests::mock, sizeof(topgg::tests::mock) - 1, \
                          "application/json");                                \
        }                                                                     \
                                                                              \
        res.status = 200;                                                     \
      })

#define _TOPGG_MOCK_POST(endpoint, mock)                                       \
  Post(                                                                        \
      TOPGG_BASE_URL_SUFFIX endpoint,                                          \
      []([[maybe_unused]] const httplib::Request& _, httplib::Response& res) { \
        res.set_content(topgg::tests::mock, sizeof(topgg::tests::mock) - 1,    \
                        "application/json");                                   \
        res.status = 200;                                                      \
      })

#define _TOPGG_MOCK_ENDPOINT(method, endpoint)          \
  method(TOPGG_BASE_URL_SUFFIX endpoint,                \
         []([[maybe_unused]] const httplib::Request& _, \
            httplib::Response& res) { res.status = 204; })

using topgg::tests::server;

server* server::create() {
  httplib::SSLServer::PemMemory pem{};

  pem.cert_pem = topgg::tests::CERT_PEM;
  pem.cert_pem_len = sizeof(topgg::tests::CERT_PEM) - 1;

  pem.key_pem = topgg::tests::KEY_PEM;
  pem.key_pem_len = sizeof(topgg::tests::KEY_PEM) - 1;

  auto s{new server{pem}};

  s->_TOPGG_MOCK_PAGINATED_GET(s, "/projects", MOCK_GET_PROJECTS);
  s->_TOPGG_MOCK_GET("/projects/@me", MOCK_GET_PROJECTS_ID);
  s->_TOPGG_MOCK_ENDPOINT(Patch, "/projects/@me");
  s->_TOPGG_MOCK_ENDPOINT(Post, "/projects/@me/announcements");
  s->_TOPGG_MOCK_ENDPOINT(Put, "/projects/@me/commands");
  s->_TOPGG_MOCK_ENDPOINT(Put, "/projects/@me/commands");
  s->_TOPGG_MOCK_ENDPOINT(Patch, "/projects/@me/metrics");
  s->_TOPGG_MOCK_ENDPOINT(Post, "/projects/@me/metrics/batch");
  s->_TOPGG_MOCK_PAGINATED_GET(s, "/projects/@me/votes",
                               MOCK_GET_PROJECTS_ID_VOTES);
  s->_TOPGG_MOCK_GET("/projects/@me/votes/661200758510977084",
                     MOCK_GET_PROJECTS_ID_VOTES_ID);
  s->_TOPGG_MOCK_GET("/projects/364806029876555776", MOCK_GET_PROJECTS_ID);
  s->_TOPGG_MOCK_ENDPOINT(Patch, "/projects/364806029876555776");
  s->_TOPGG_MOCK_ENDPOINT(Post, "/projects/364806029876555776/announcements");
  s->_TOPGG_MOCK_ENDPOINT(Put, "/projects/364806029876555776/commands");
  s->_TOPGG_MOCK_ENDPOINT(Put, "/projects/364806029876555776/commands");
  s->_TOPGG_MOCK_ENDPOINT(Patch, "/projects/364806029876555776/metrics");
  s->_TOPGG_MOCK_ENDPOINT(Post, "/projects/364806029876555776/metrics/batch");
  s->_TOPGG_MOCK_PAGINATED_GET(s, "/projects/364806029876555776/votes",
                               MOCK_GET_PROJECTS_ID_VOTES);
  s->_TOPGG_MOCK_GET("/projects/364806029876555776/votes/661200758510977084",
                     MOCK_GET_PROJECTS_ID_VOTES_ID);
  s->_TOPGG_MOCK_GET("/projects/364806029876555776/integrations",
                     MOCK_GET_PROJECTS_ID_INTEGRATIONS);
  s->_TOPGG_MOCK_ENDPOINT(
      Put, "/projects/364806029876555776/integrations/364806029876555776");
  s->_TOPGG_MOCK_ENDPOINT(
      Delete, "/projects/364806029876555776/integrations/364806029876555776");
  s->_TOPGG_MOCK_GET("/projects/364806029876555776/webhooks",
                     MOCK_GET_PROJECTS_ID_WEBHOOKS);
  s->_TOPGG_MOCK_POST("/projects/364806029876555776/webhooks",
                      MOCK_POST_PROJECTS_ID_WEBHOOKS);
  s->_TOPGG_MOCK_ENDPOINT(
      Delete, "/projects/364806029876555776/webhooks/364806029876555776");
  s->_TOPGG_MOCK_POST(
      "/projects/364806029876555776/webhooks/364806029876555776/rotate",
      MOCK_POST_PROJECTS_ID_WEBHOOKS_ID_ROTATE);
  s->_TOPGG_MOCK_ENDPOINT(
      Post, "/projects/364806029876555776/webhooks/364806029876555776/test");
  s->_TOPGG_MOCK_POST("/oauth2/token", MOCK_POST_OAUTH2_TOKEN);
  s->_TOPGG_MOCK_GET("/users/@me/projects", MOCK_GET_USERS_ME_PROJECTS);
  s->_TOPGG_MOCK_GET("/users/@me", MOCK_GET_USERS_ME);
  s->_TOPGG_MOCK_ENDPOINT(Post, "/users/@me/projects");
  s->_TOPGG_MOCK_ENDPOINT(Post, "/oauth2/revoke");

  if (s->bind_to_port("127.0.0.1", 3000)) {
    s->m_thread = std::thread{[s]() { s->listen_after_bind(); }};
  }

  global = s;

  return s;
}

server::~server() {
  if (m_thread.joinable()) {
    stop();

    m_thread.join();
  }
}