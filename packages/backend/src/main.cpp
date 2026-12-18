#include <api/api.hpp>

void test(const httplib::Request &req, httplib::Response &res) {
  res.set_content("Hello world!", "text/plain");
}

int main() {
  nathcat::api::Server server;
  server.registerEndpoint({"/", {test, nullptr}});
  server.listen("0.0.0.0", 8080);

  return 0;
}
