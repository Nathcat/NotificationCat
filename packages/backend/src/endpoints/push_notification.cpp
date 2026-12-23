#include "nathcat/data/app.hpp"
#include <exception>
#include <httplib.h>
#include <nathcat/notif/endpoints.hpp>
#include <nathcat/notif/notif.hpp>
#include <nathcat/notif/server.hpp>
#include <nathcat/util/abstract_container/httplib_request_header_container.hpp>
#include <nathcat/util/abstract_container/httplib_request_param_container.hpp>
#include <nlohmann/json.hpp>
#include <thread>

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

  std::cout << std::this_thread::get_id()
            << " : Ready to make app auth request." << std::endl;

  httplib::Result app_auth_res;

  try {
    httplib::Client app_auth_cli(DATACAT);
    app_auth_res = app_auth_cli.Get(
        DATACAT_APPS_AUTH,
        httplib::Headers{
            {"Authorization", req.get_header_value("Authorization")}});
  } catch (std::exception &e) {
    std::cout << std::this_thread::get_id()
              << " : Exception in app auth request: " << e.what() << std::endl;
    res.status = httplib::StatusCode::InternalServerError_500;
    res.set_content("An error occurred while attempting to verify DataCat app "
                    "authentication.",
                    "text/plain");
    return;
  }
  struct data::app app;

  if (app_auth_res->status == httplib::StatusCode::Unauthorized_401) {
    res.status = httplib::StatusCode::Unauthorized_401;
    res.set_header("WWW-Authenticate", "Basic");
    res.set_content("App authentication failed", "text/plain");
    return;
  } else if (app_auth_res->status == httplib::StatusCode::OK_200) {
    try {
      app = nlohmann::json::parse(app_auth_res->body).get<struct data::app>();
    } catch (std::exception &e) {
      std::cout << std::this_thread::get_id()
                << " : Exception when parsing response from DataCat app auth : "
                << e.what() << std::endl
                << "\tResponse from DataCat was :" << std::endl
                << "\t" << app_auth_res->body << std::endl;
      res.status = httplib::StatusCode::InternalServerError_500;
      res.set_content("An error occurred while attempting to parse app "
                      "authentication response from DataCat.",
                      "text/plain");
      return;
    }
  } else {
    std::cout << std::this_thread::get_id()
              << " : DataCat replied to app auth with " << app_auth_res->status
              << std::endl;
    res.status = httplib::StatusCode::InternalServerError_500;
    res.set_content("Unexpected response from DataCat.", "text/plain");
    return;
  }

  std::cout << std::this_thread::get_id() << " : App auth completed."
            << std::endl;

  //
  // Check that all required parameters are present.
  //

  if (!util::HttplibRequestParamContainer(req).contains(PARAMETER_CHANNEL)) {
    res.status = httplib::StatusCode::BadRequest_400;
    res.set_content("Missing one or more required parameters.", "text/plain");
    return;
  }

  std::cout << std::this_thread::get_id() << " : All parameters are present."
            << std::endl;

  //
  // Extract the notification from the request body
  //

  Notification n;
  try {
    n = nlohmann::json::parse(req.body).get<Notification>();
  } catch (std::exception &e) {
    res.status = httplib::StatusCode::BadRequest_400;
    res.set_content(
        std::string("Error while parsing request body: ").append(e.what()),
        "text/plain");
    return;
  }

  std::cout << std::this_thread::get_id()
            << " : Notification extracted from body." << std::endl;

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

  std::cout << std::this_thread::get_id()
            << " : Notification pushed to channel." << std::endl;
}
