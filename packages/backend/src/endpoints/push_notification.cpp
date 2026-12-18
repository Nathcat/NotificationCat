#include "nathcat/notif/notif.hpp"
#include <exception>
#include <httplib.h>
#include <nathcat/notif/endpoints.hpp>
#include <nlohmann/json.hpp>
using namespace nathcat::notifications;

void nathcat::notifications::endpoints::push_notification(
    const httplib::Request &req, httplib::Response &res) {

  Notification n;
  try {
    n = nlohmann::json(req.body).get<Notification>();
  } catch (std::exception &e) {
    res.status = httplib::StatusCode::BadRequest_400;
    res.set_content(
        std::string("Error while parsing request: ").append(e.what()),
        "text/plain");
    return;
  }
}
