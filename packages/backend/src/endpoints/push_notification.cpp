#include "nathcat/data/app.hpp"
#include <exception>
#include <httplib.h>
#include <nathcat/notif/endpoints.hpp>
#include <nathcat/notif/notif.hpp>
#include <nathcat/notif/server.hpp>
#include <nathcat/util/abstract_container/httplib_request_header_container.hpp>
#include <nathcat/util/abstract_container/httplib_request_param_container.hpp>
#include <nlohmann/json.hpp>

#define PARAMETER_CHANNEL "channel"
#define DATACAT "https://data.nathcat.net"
#define DATACAT_APPS_AUTH "/api/apps/auth"

using namespace nathcat::notifications;

void nathcat::notifications::endpoints::push_notification(
    const httplib::Request &req, httplib::Response &res) {

  //
  // Check app Authorization
  //

  if (!util::HttplibRequestHeaderContainer(req).contains("Authorization")) {
    res.status = httplib::StatusCode::Unauthorized_401;
    res.set_header("WWW-Authenticate", "Basic");
    res.set_content("You must provide application authentication to proceed "
                    "with this request.",
                    "text/plain");
    return;
  }

  httplib::Client app_auth_cli(DATACAT);
  auto app_auth_res = app_auth_cli.Get(
      DATACAT_APPS_AUTH,
      httplib::Headers{
          {"Authorization", req.get_header_value("Authorization")}});

  struct data::app app;

  if (app_auth_res->status == httplib::StatusCode::Unauthorized_401) {
    res.status = httplib::StatusCode::Unauthorized_401;
    res.set_header("WWW-Authenticate", "Basic");
    res.set_content("App authentication failed", "text/plain");
    return;
  } else {
    app = nlohmann::json(res.body).get<struct data::app>();
  }

  //
  // Check that all required parameters are present.
  //

  if (!util::HttplibRequestParamContainer(req).contains(PARAMETER_CHANNEL)) {
    res.status = httplib::StatusCode::BadRequest_400;
    res.set_content("Missing one or more required parameters.", "text/plain");
    return;
  }

  //
  // Extract the notification from the request body
  //

  Notification n;
  try {
    n = nlohmann::json(req.body).get<Notification>();
  } catch (std::exception &e) {
    res.status = httplib::StatusCode::BadRequest_400;
    res.set_content(
        std::string("Error while parsing request body: ").append(e.what()),
        "text/plain");
    return;
  }

  //
  // Find the specified channel and push the notification
  //

  std::string target_channel = req.get_param_value(PARAMETER_CHANNEL);
  for (int i = 0; i < server::channels.size(); i++) {
    if (server::channels.at(i)->name() == target_channel) {
      server::channels.at(i)->push(app, n);
      res.status = httplib::StatusCode::OK_200;
      res.set_content("OK", "text/plain");
      return;
    }
  }

  res.status = httplib::StatusCode::NotFound_404;
  res.set_content(
      "The specified channel does not exist, or is not currently active!",
      "text/plain");
}
