#define CPPHTTPLIB_OPENSSL_SUPPORT
#include <api/api.hpp>
#include <nathcat/notif/channels/discord.hpp>
#include <nathcat/notif/endpoints.hpp>
#include <nathcat/notif/notif.hpp>
#include <nathcat/notif/server.hpp>

int main() {
  nathcat::notifications::server::channels.push_back(
      std::unique_ptr<nathcat::notifications::IChannel>(
          (new nathcat::notifications::channels::Discord())));

  nathcat::api::Server server;
  server.registerEndpoint(
      {"/api/push",
       {nullptr, nathcat::notifications::endpoints::push_notification}});

  std::cout << "Starting channels." << std::endl;

  for (int i = 0; i < nathcat::notifications::server::channels.size(); i++) {
    nathcat::notifications::server::channels.at(i)->start();
  }

  server.listen("0.0.0.0", 8080);

  return 0;
}
