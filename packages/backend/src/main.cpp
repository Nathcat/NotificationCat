#include "nathcat/notif/endpoints.hpp"
#include <api/api.hpp>

int main() {
  nathcat::api::Server server;
  server.registerEndpoint(
      {"/api/push",
       {nullptr, nathcat::notifications::endpoints::push_notification}});
  server.listen("0.0.0.0", 8080);

  return 0;
}
