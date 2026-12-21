#include <exception>
#include <httplib.h>
#include <nathcat/notif/endpoints.hpp>
#include <nathcat/notif/notif.hpp>
#include <nathcat/notif/server.hpp>
#include <nathcat/util/abstract_container/httplib_request_param_container.hpp>
#include <nlohmann/json.hpp>

#define PARAMETER_CHANNEL "channel"

using namespace nathcat::notifications;

void nathcat::notifications::endpoints::push_notification(
    const httplib::Request &req, httplib::Response &res) {

  if (!util::HttplibRequestParamContainer(req).contains(PARAMETER_CHANNEL)) {
    res.status = httplib::StatusCode::BadRequest_400;
    res.set_content("Missing one or more required parameters.", "text/plain");
    return;
  }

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

  std::string target_channel = req.get_param_value(PARAMETER_CHANNEL);
  for (int i = 0; i < server::channels.size(); i++) {
    if (server::channels.at(i)->name() == target_channel) {
      server::channels.at(i)->push(n);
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
